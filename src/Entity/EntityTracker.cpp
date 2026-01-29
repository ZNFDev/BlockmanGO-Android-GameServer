#include "EntityTracker.h"
#include "Entity.h"
#include "EntityPlayerMP.h"
#include "Log/Logger.h"

#include <cmath>

EntityTracker::EntityTracker()
{
}

EntityTracker::~EntityTracker()
{
}

void EntityTracker::trackEntity(Entity* entity, int range, int interval)
{
    Entry e;
    e.entity = entity;
    e.trackingRange = range;
    e.updateInterval = interval;

    m_entries[entity->entityId] = e;

    LogInfo("EntityTracker: tracking entity id=%d", entity->entityId);
}

void EntityTracker::untrackEntity(Entity* entity)
{
    auto it = m_entries.find(entity->entityId);
    if (it == m_entries.end())
        return;

    m_entries.erase(it);

    LogInfo("EntityTracker: untracked entity id=%d", entity->entityId);
}

void EntityTracker::tick(const std::vector<EntityPlayerMP*>& players)
{
    for (EntityPlayerMP* player : players)
    {
        updatePlayer(player);
    }
}

void EntityTracker::updatePlayer(EntityPlayerMP* player)
{
    ui64 rakId = player->getRaknetID();

    for (auto& pair : m_entries)
    {
        Entry& entry = pair.second;
        Entity* entity = entry.entity;

        if (entity == player)
            continue;

        double distSq = player->distanceSqTo(entity);
        double maxDist = (double)entry.trackingRange;
        maxDist *= maxDist;

        bool inRange = distSq <= maxDist;
        bool seen = entry.seenBy.count(rakId) != 0;

        if (inRange && !seen)
        {
            //entity->writeSpawnPacket(player);
            entry.seenBy.insert(rakId);

            LogDebug("Tracker: spawn entity=%d -> player=%llu",
                     entity->entityId,
                     (unsigned long long)rakId);
        }

        if (inRange && seen)
        {
            //entity->writeMovePacket(player);
        }

        /* ===== Despawn ===== */
        if (!inRange && seen)
        {
            entry.seenBy.erase(rakId);

            LogDebug("Tracker: despawn entity=%d -> player=%llu",
                     entity->entityId,
                     (unsigned long long)rakId);
        }
    }
}

std::vector<EntityPlayerMP*> EntityTracker::getEntityPlayers() const
{
    std::vector<EntityPlayerMP*> result;
    result.reserve(m_entries.size());

    for (const auto& pair : m_entries)
    {
        Entity* e = pair.second.entity;

        EntityPlayerMP* mp =
            dynamic_cast<EntityPlayerMP*>(e);

        if (mp)
            result.push_back(mp);
    }

    return result;
}