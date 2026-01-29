#include "World.h"
#include "Entity/Entity.h"
#include "Entity/EntityPlayerMP.h"
#include "Network/ServerNetwork.h"
#include "Server.h"

static inline int distSq(const Vec3& a, const Vector3i& b) {
    int dx = (int)a.x - b.x;
    int dz = (int)a.z - b.z;
    return dx * dx + dz * dz;
}

World::World(int64_t seedValue)
    : m_seed(seedValue)
    , m_overworld(this) {
}

World::World(const Seed& seed)
    : m_seed(seed)
    , m_overworld(this) {
}

uint64_t World::makeChunkKey(int cx, int cz) const {
    return (uint64_t)(uint32_t)cx << 32 | (uint32_t)cz;
}

void World::generateChunk(Chunk* chunk) {
    Chunk generated = m_overworld.generateChunk(chunk->cx, chunk->cz);
    
    for (int x = 0; x < Chunk::SIZE; x++) {
        for (int y = 0; y < Chunk::HEIGHT; y++) {
            for (int z = 0; z < Chunk::SIZE; z++) {
                uint8_t block = generated.getBlock(x, y, z);
                if (block != 0) {
                    chunk->setBlock(x, y, z, block);
                }
            }
        }
    }
}

Chunk* World::getChunk(int cx, int cz) {
    uint64_t key = makeChunkKey(cx, cz);

    auto it = m_chunks.find(key);
    if (it != m_chunks.end())
        return it->second.get();
    
    auto chunk = std::make_shared<Chunk>(cx, cz);
    generateChunk(chunk.get());
    
    Chunk* ptr = chunk.get();
    m_chunks[key] = std::move(chunk);
    return ptr;
}

void World::addEntity(Entity* e) {
    e->world = this;
    m_entities.push_back(e);
}

void World::removeEntity(Entity* e) {
    m_entities.erase(
        std::remove(m_entities.begin(), m_entities.end(), e),
        m_entities.end()
    );
}

void World::tick() {
    for (Entity* e : m_entities)
        e->tick();
}

void World::setBlock(const Vector3i& pos, int blockId, int blockMeta) {
    int cx = pos.x >> 4;
    int cz = pos.z >> 4;

    Chunk* chunk = getChunk(cx, cz);
    if (!chunk)
        return;

    int lx = pos.x & 15;
    int lz = pos.z & 15;

    chunk->setBlock(lx, pos.y, lz, blockId);

    auto packet = std::make_shared<S2CPacketUpdateBlocks>();
    packet->updates.emplace_back(pos, blockId, blockMeta);

    Server::Instance()->getNetwork()->broadCastEntityPacket(packet);
}

void World::setBlocks(const std::vector<NETWORK_DEFINE::S2CPacketUpdateBlockInfo>& updates) {
    for (const auto& u : updates) {
        int cx = u.x >> 4;
        int cz = u.z >> 4;

        Chunk* chunk = getChunk(cx, cz);
        if (!chunk)
            continue;

        chunk->setBlock(u.x & 15, u.y, u.z & 15, u.getBlockId());
    }

    auto packet = std::make_shared<S2CPacketUpdateBlocks>();
    packet->updates = updates;

    Server::Instance()->getNetwork()->broadCastEntityPacket(packet);
}

void World::sendChunkToPlayer(EntityPlayer* player, int cx, int cz) {
    Chunk* chunk = getChunk(cx, cz);
    if (!chunk) return;

    const int BATCH_SIZE = 512; 

    auto pkt = std::make_shared<S2CPacketUpdateBlocks>();
    pkt->updates.reserve(BATCH_SIZE);

    for (int y = 0; y < Chunk::HEIGHT; y++) {
        for (int z = 0; z < Chunk::SIZE; z++) {
            for (int x = 0; x < Chunk::SIZE; x++) {
                uint8_t blockId = chunk->getBlock(x, y, z);
                if (blockId == 0) continue;

                Vector3i worldPos = { cx * 16 + x, y, cz * 16 + z };
                
                pkt->updates.emplace_back(worldPos, blockId, 0);

                if (pkt->updates.size() >= BATCH_SIZE) {
                    //Server::Instance()->getNetwork()->sendPacket(pkt, ((EntityPlayerMP*)player)->getRaknetID());
                    
                    pkt = std::make_shared<S2CPacketUpdateBlocks>();
                    pkt->updates.reserve(BATCH_SIZE);
                }
            }
        }
    }

    if (!pkt->updates.empty()) {
        //Server::Instance()->getNetwork()->sendPacket(pkt, ((EntityPlayerMP*)player)->getRaknetID());
    }
}
void World::sendVisibleBlocksToPlayer(EntityPlayer* player) {
    Vector3i ppos = {
        (int)player->position.x,
        (int)player->position.y,
        (int)player->position.z
    };

    const int VIEW_RADIUS = 32; // 5x5
    const int VERTICAL_RANGE = 8;
    const int BATCH_SIZE = 256;

    auto pkt = std::make_shared<S2CPacketUpdateBlocks>();
    pkt->updates.reserve(BATCH_SIZE);

    for (int dx = -VIEW_RADIUS; dx <= VIEW_RADIUS; dx++) {
        for (int dz = -VIEW_RADIUS; dz <= VIEW_RADIUS; dz++) {

            int wx = ppos.x + dx;
            int wz = ppos.z + dz;

            int cx = wx >> 4;
            int cz = wz >> 4;

            Chunk* chunk = getChunk(cx, cz);
            if (!chunk) continue;

            int lx = wx & 15;
            int lz = wz & 15;

            int minY = std::max(0, ppos.y - VERTICAL_RANGE);
            int maxY = std::min(Chunk::HEIGHT - 1, ppos.y + VERTICAL_RANGE);

            for (int y = minY; y <= maxY; y++) {
                uint8_t id = chunk->getBlock(lx, y, lz);
                if (id == 0) continue;

                pkt->updates.emplace_back(
                    Vector3i{wx, y, wz},
                    id,
                    0
                );

                if (pkt->updates.size() >= BATCH_SIZE) {
                    /*Server::Instance()->getNetwork()->sendPacket(
                        pkt,
                        ((EntityPlayerMP*)player)->getRaknetID()
                    );*/
                    pkt = std::make_shared<S2CPacketUpdateBlocks>();
                    pkt->updates.reserve(BATCH_SIZE);
                }
            }
        }
    }

    if (!pkt->updates.empty()) {
        /*Server::Instance()->getNetwork()->sendPacket(
            pkt,
            ((EntityPlayerMP*)player)->getRaknetID()
        );*/
    }
}

void World::sendChunkSlice(
    EntityPlayer* player,
    int cx, int cz,
    int yStart, int yEnd
) {
    Chunk* chunk = getChunk(cx, cz);
    if (!chunk) return;
    
    yStart = std::max(0, yStart);
    yEnd  = std::min(Chunk::HEIGHT - 1, yEnd);

    const int BATCH = 256;
    auto pkt = std::make_shared<S2CPacketUpdateBlocks>();

    for (int y = yStart; y <= yEnd; y++) {
        for (int z = 0; z < 16; z++) {
            for (int x = 0; x < 16; x++) {

                uint8_t id = chunk->getBlock(x, y, z);
                if (id == 0) continue;

                pkt->updates.emplace_back(
                    Vector3i{cx * 16 + x, y, cz * 16 + z},
                    id,
                    0
                );

                if (pkt->updates.size() >= BATCH) {
                    /*Server::Instance()->getNetwork()->sendPacket(
                        pkt,
                        ((EntityPlayerMP*)player)->getRaknetID()
                    );*/
                    pkt = std::make_shared<S2CPacketUpdateBlocks>();
                }
            }
        }
    }

    if (!pkt->updates.empty()) {
        Server::Instance()->getNetwork()->sendPacket(
            pkt,
            ((EntityPlayerMP*)player)->getRaknetID()
        );
    }
}

/*void World::updatePlayerChunks(EntityPlayer* player) {
    Vector3i pos = {
        (int)player->position.x,
        (int)player->position.y,
        (int)player->position.z
    };

    int pcx = pos.x >> 4;
    int pcz = pos.z >> 4;

    for (int dx = -m_renderDistance; dx <= m_renderDistance; dx++) {
        for (int dz = -m_renderDistance; dz <= m_renderDistance; dz++) {
            int cx = pcx + dx;
            int cz = pcz + dz;

            uint64_t key = makeChunkKey(cx, cz);

            if (player->hasChunkLoaded(key))
                continue;

            //sendChunkToPlayer(player, cx, cz);
            sendVisibleBlocksToPlayer(player);
            player->markChunkLoaded(key);
        }
    }
}*/
void World::updatePlayerChunks(EntityPlayer* player) {
    /*int pcx = ((int)player->position.x) >> 4;
    int pcz = ((int)player->position.z) >> 4;
    int playerY = (int)player->position.y;

    const int INITIAL_SLICE = 5;
    const int EXPAND_SLICE = 5;

    for (int dx = -m_renderDistance; dx <= m_renderDistance; dx++) {
        for (int dz = -m_renderDistance; dz <= m_renderDistance; dz++) {

            int cx = pcx + dx;
            int cz = pcz + dz;
            uint64_t key = makeChunkKey(cx, cz);

            // 🔹 FIRST TIME chunk is seen
            if (!((EntityPlayerMP*)player)->sentChunks.count(key)) {

                int minY = playerY - (INITIAL_SLICE / 2);
                int maxY = minY + INITIAL_SLICE - 1;

                sendChunkSlice(player, cx, cz, minY, maxY);

                ((EntityPlayerMP*)player)->sentChunks[key] = { minY, maxY };
                continue;
            }

            // 🔹 EXPAND VERTICALLY (THIS IS WHAT YOU ASKED)
            auto& state = ((EntityPlayerMP*)player)->sentChunks[key];

            // send BELOW
            if (playerY - 3 < state.minYSent) {
                int newMin = state.minYSent - EXPAND_SLICE;
                sendChunkSlice(
                    player,
                    cx,
                    cz,
                    newMin,
                    state.minYSent - 1
                );
                state.minYSent = newMin;
            }

            // send ABOVE
            if (playerY + 3 > state.maxYSent) {
                int newMax = state.maxYSent + EXPAND_SLICE;
                sendChunkSlice(
                    player,
                    cx,
                    cz,
                    state.maxYSent + 1,
                    newMax
                );
                state.maxYSent = newMax;
            }
        }
    }*/
}