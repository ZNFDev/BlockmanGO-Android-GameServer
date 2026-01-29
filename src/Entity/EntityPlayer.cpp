#include "EntityPlayer.h"
#include "Log/Logger.h"
#include "World/World.h"

EntityPlayer::EntityPlayer(const String& playerName, ui64 platformId)
    : EntityLivingBase()
{
    name = playerName;
    showName = playerName;
    platformUserId = platformId;

    invisible = false;
    namePerspective = false;

    sex = 0;
    teamId = 0;
    teamName = "";
    defaultIdle = 0;

    spYaw = false;
    spYawRadian = 0.0f;

    inputStrafe = 0.0f;
    inputForward = 0.0f;
    inputJump = false;

    firstSpawn = true;

    setSize(0.6f, 1.8f);

    LogInfo("EntityPlayer created id=%d name=%s platform=%llu",
            entityId, name.c_str(), (unsigned long long)platformUserId);
}

EntityPlayer::~EntityPlayer()
{
}

bool EntityPlayer::hasChunkLoaded(uint64_t key) const
{
    return m_loadedChunks.find(key) != m_loadedChunks.end();
}

void EntityPlayer::markChunkLoaded(uint64_t key)
{
    m_loadedChunks.insert(key);
}

void EntityPlayer::clearLoadedChunks()
{
    m_loadedChunks.clear();
}

void EntityPlayer::tick()
{
    moveStrafing = inputStrafe;
    moveForward  = inputForward;
    isJumping    = inputJump;

    EntityLivingBase::tick();
    
    if (!world)
        return;

    static const int R = 6;

    int cx = (int)position.x >> 4;
    int cz = (int)position.z >> 4;

    int currY = (int)position.y;

}

void EntityPlayer::setInput(float strafe, float forward, bool jump)
{
    inputStrafe  = strafe;
    inputForward = forward;
    inputJump    = jump;
}

const String& EntityPlayer::getCommandSenderName() const
{
    return name;
}

const String& EntityPlayer::getShowName() const
{
    return showName;
}

bool EntityPlayer::isInvisible() const
{
    return invisible;
}

int EntityPlayer::getTeamId() const
{
    return teamId;
}

const String& EntityPlayer::getTeamName() const
{
    return teamName;
}

ui64 EntityPlayer::getPlatformUserId() const
{
    return platformUserId;
}