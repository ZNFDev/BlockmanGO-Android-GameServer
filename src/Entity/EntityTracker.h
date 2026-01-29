#ifndef __ENTITY_TRACKER_H__
#define __ENTITY_TRACKER_H__

#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <cstdint>
#include "TypeDef.h"

class Entity;
class EntityPlayerMP;

class EntityTracker
{
public:
    struct Entry
    {
        Entity* entity;
        int trackingRange;
        int updateInterval;

        std::unordered_set<ui64> seenBy;
    };

private:
    std::unordered_map<i32, Entry> m_entries;

public:
    EntityTracker();
    ~EntityTracker();

    void trackEntity(Entity* entity, int range = 64, int interval = 1);
    void untrackEntity(Entity* entity);

    void updatePlayer(EntityPlayerMP* player);

    void tick(const std::vector<EntityPlayerMP*>& players);
    
    std::vector<EntityPlayerMP*> getEntityPlayers() const;
};

#endif