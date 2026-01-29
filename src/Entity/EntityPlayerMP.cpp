#include "EntityPlayerMP.h"
#include "Log/Logger.h"
#include <cmath>

EntityPlayerMP::EntityPlayerMP(const String& playerName,
                               ui64 platformUserId,
                               ui64 raknetSessionId)
    : EntityPlayer(playerName, platformUserId),
      m_rakssid(raknetSessionId)
{
    lastSentPosX = lastSentPosY = lastSentPosZ = 0;
    lastSentYaw = lastSentPitch = 0;
    ticksSinceLastPacket = 0;

    LogInfo("EntityPlayerMP created name=%s raknet=%llu",
            name.c_str(),
            (unsigned long long)m_rakssid);
}

EntityPlayerMP::~EntityPlayerMP()
{
}

void EntityPlayerMP::tick()
{
    EntityPlayer::tick();

    ticksSinceLastPacket++;

    sendMovementIfNeeded();
}

void EntityPlayerMP::onInitialSpawn()
{
    posDirty = rotDirty = velDirty = false;

    lastSentPosX = (int)(position.x * 32.0);
    lastSentPosY = (int)(position.y * 32.0);
    lastSentPosZ = (int)(position.z * 32.0);

    lastSentYaw   = (int)(yaw * 256.0f / 360.0f);
    lastSentPitch = (int)(pitch * 256.0f / 360.0f);

    ticksSinceLastPacket = 0;
}

void EntityPlayerMP::sendMovementIfNeeded()
{
    int curX = (int)(position.x * 32.0);
    int curY = (int)(position.y * 32.0);
    int curZ = (int)(position.z * 32.0);

    int curYaw   = (int)(yaw * 256.0f / 360.0f);
    int curPitch = (int)(pitch * 256.0f / 360.0f);

    bool moved =
        curX != lastSentPosX ||
        curY != lastSentPosY ||
        curZ != lastSentPosZ;

    bool rotated =
        curYaw != lastSentYaw ||
        curPitch != lastSentPitch;

    if (!moved && !rotated)
        return;


    lastSentPosX = curX;
    lastSentPosY = curY;
    lastSentPosZ = curZ;

    lastSentYaw   = curYaw;
    lastSentPitch = curPitch;

    ticksSinceLastPacket = 0;
}