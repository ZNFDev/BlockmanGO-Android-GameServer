#pragma once
#include <unordered_map>
#include <vector>
#include <memory>
#include "Chunk.h"
#include "Seed.h"
#include "Dimension.h"
#include "Overworld.h"
#include "Network/ServerPacketSender.h"

class Entity;
class EntityPlayerMP;

class World {
public:
    explicit World(int64_t seedValue);
    explicit World(const Seed& seed);

    void tick();
    void addEntity(Entity* e);
    void removeEntity(Entity* e);

    /* ===== Chunks ===== */
    Chunk* getChunk(int cx, int cz);
    void sendChunkToPlayer(EntityPlayer* player, int cx, int cz);
    void sendVisibleBlocksToPlayer(EntityPlayer* player);
    void sendChunkSlice(EntityPlayer* player, int cx, int cz, int yStart, int yEnd);

    static int worldToChunk(int x) { return x >> 4; }
    void setBlock(const Vector3i& pos, int blockId, int blockMeta = 0);
    void setBlocks(const std::vector<NETWORK_DEFINE::S2CPacketUpdateBlockInfo>& updates);
    void updatePlayerChunks(EntityPlayer* player);

    const Seed& getSeed() const { return m_seed; }

private:
    uint64_t makeChunkKey(int cx, int cz) const;
    void generateChunk(Chunk* chunk);

    Seed m_seed;
    Dimension<Overworld> m_overworld;
    
    std::unordered_map<uint64_t, std::shared_ptr<Chunk>> m_chunks;
    std::vector<Entity*> m_entities;

    int m_renderDistance = 6;
};