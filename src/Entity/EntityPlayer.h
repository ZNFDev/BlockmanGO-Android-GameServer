#ifndef __ENTITY_PLAYER_H__
#define __ENTITY_PLAYER_H__

#include "EntityLivingBase.h"
#include "TypeDef.h"
#include <string>
#include <cstdint>
#include <unordered_set>

/*
    Minecraft 1.6.2 style EntityPlayer (server-side)
*/

class EntityPlayer : public EntityLivingBase
{
public:

    String name;
    String showName;
    ui64 platformUserId;

    bool invisible;
    bool namePerspective;
    
    int sex;
    int teamId;
    String teamName;
    int defaultIdle;

    bool spYaw;
    float spYawRadian;

    float inputStrafe;
    float inputForward;
    bool inputJump;

    bool firstSpawn;

private:
    std::unordered_set<uint64_t> m_loadedChunks;

public:
    explicit EntityPlayer(const String& playerName, ui64 platformId);
    virtual ~EntityPlayer();

    virtual void tick() override;

    void setInput(float strafe, float forward, bool jump);

    bool hasChunkLoaded(uint64_t key) const;
    void markChunkLoaded(uint64_t key);
    void clearLoadedChunks();

    const String& getCommandSenderName() const;
    const String& getShowName() const;
    bool isInvisible() const;
    int getTeamId() const;
    const String& getTeamName() const;
    ui64 getPlatformUserId() const;
};

#endif