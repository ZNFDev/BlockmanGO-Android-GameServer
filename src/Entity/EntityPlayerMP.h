#ifndef __ENTITY_PLAYER_MP_H__
#define __ENTITY_PLAYER_MP_H__

#include "EntityPlayer.h"
#include "TypeDef.h"
#include <cstdint>
#include <unordered_set>

/*
    Minecraft 1.6.2 style EntityPlayerMP
    Server-side multiplayer player
*/

struct PlayerChunkState {
    int minYSent;
    int maxYSent;
};

class EntityPlayerMP : public EntityPlayer
{
private:
    ui64 m_rakssid;

    int lastSentPosX;
    int lastSentPosY;
    int lastSentPosZ;

    int lastSentYaw;
    int lastSentPitch;

    int ticksSinceLastPacket;

public:
    EntityPlayerMP(const String& name,
                   ui64 platformUserId,
                   ui64 raknetSessionId);

    virtual ~EntityPlayerMP();

    inline ui64 getRaknetID() const { return m_rakssid; }
    inline void setRaknetID(ui64 id) { m_rakssid = id; }

    virtual void tick() override;

    void onInitialSpawn();
    void sendMovementIfNeeded();
    std::unordered_map<uint64_t, PlayerChunkState> sentChunks;
};

#endif