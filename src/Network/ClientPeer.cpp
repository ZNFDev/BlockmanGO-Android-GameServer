#include "ClientPeer.h"
#include "ServerNetwork.h"
#include "Server.h"

#define I64FMT "%lld"
#define U64FMT "%llu"

ClientPeer::ClientPeer(ui64 rakssid)
	: m_rakSsid(rakssid)
	, m_logon(false)
{
//	respawnPos = Server::Instance()->getInitPos();
}

ClientPeer::~ClientPeer()
{

}

void ClientPeer::login() {
    m_logon = true;
    sendLoginResult(true, 0, "", ServerNetwork::Instance()->getPlayerNumber(), 16);
}

void ClientPeer::sendLoginResult(bool suc, int teamId, String teamName, int curPlayer, int maxPlayer)
{
	if (suc)
	{
		LogInfo("ClientPeer::sendLoginResult succ and sendUserIn to room, name[%s] platform uid[" U64FMT "] entityID[%d] rankID[" U64FMT "] teamId[%d] teamName[%s]",
			m_name.c_str(), m_platformUserId, 1/*m_entityPlayer->entityId*/, getRakssid(), teamId, teamName.c_str());
		//setTeamInfo(teamId, teamName);
		ServerNetwork::Instance()->getSender()->sendLoginResult(getRakssid(), 0);
		/*if (Server::Instance()->getEnableRoom())
		{
			Server::Instance()->getRoomManager()->getRoomClient()->sendUserIn(this->m_platformUserId, this->m_teamId);
		}*/
		ServerNetwork::Instance()->getSender()->sendUserIn(0, getPlatformUserId(), getName(), teamId, teamName, curPlayer, maxPlayer);
		for (auto player : ServerNetwork::Instance()->getPlayers())
		{
			if (player.second->getRakssid() != this->getRakssid() && player.second->m_logon)
			{
			    LogDebug("sending to " U64FMT "", player.second->getRakssid());
				ServerNetwork::Instance()->getSender()->sendUserIn(getRakssid(), player.second->getPlatformUserId(), 
					player.second->getName(), 0/*player.second->getTeamId()*/, ""/*player.second->getTeamName()*/, curPlayer, maxPlayer);
				std::shared_ptr<DataPacket> packet = std::make_shared<S2CPacketSpawnPlayer>(player.second->getEntityPlayer());
		        Server::Instance()->getNetwork()->sendPacket(packet, getRakssid());
		        std::shared_ptr<DataPacket> a = std::make_shared<S2CPacketSpawnPlayer>(getEntityPlayer());
		        Server::Instance()->getNetwork()->sendPacket(a, player.second->getRakssid());
			}
		}
		
	}
	else
	{
		LogError("ClientPeer::sendLoginResult fail and do not sendUserIn to room, name[%s] platform uid[" U64FMT "] entityID[%d] rankID[" U64FMT "] teamId[%d] teamName[%s]",
			m_name.c_str(), m_platformUserId, 1/*m_entityPlayer->entityId*/, getRakssid(), teamId, teamName.c_str());
		ServerNetwork::Instance()->getSender()->sendLoginResult(getRakssid(), 1);
	}
}

void ClientPeer::movePlayer(float toX, float toY, float toZ, float toYaw, float toPitch, 
                           bool onGround, bool toMoving, bool rotating, bool fromServer)
{
    currentTicks++;
    
    // Early exits
    if (!m_entityPlayer)
        return;
    
    // Movement validation
    Vec3 targetPos(toX, toY, toZ);
    Vec3 delta = targetPos - lastPos;
    double moveDistSq = delta.lengthSq();
    
    // Initialize movement tracking
    if (!hasMoved)
    {
        if (moveDistSq > 0.1 || m_entityPlayer->onGround != onGround)
        {
            hasMoved = true;
        }
        else
        {
            // Sync position periodically
            if (currentTicks % 20 == 0)
            {
                sendPositionSync(lastPos, m_entityPlayer->yaw, m_entityPlayer->pitch);
            }
            return;
        }
    }
    
    // Validate bounds
    if (std::abs(toX) > 3.2E7 || std::abs(toZ) > 3.2E7)
    {
        LogError("Player %d illegal position", m_entityPlayer->entityId);
        return;
    }
    
    // Update position
    lastPos = m_entityPlayer->position;
    
    Vec3 newPos = toMoving && toY != -999.0 ? targetPos : m_entityPlayer->position;
    float newYaw = rotating ? toYaw : m_entityPlayer->yaw;
    float newPitch = rotating ? toPitch : m_entityPlayer->pitch;
    
    // Calculate movement
    m_entityPlayer->setPosition(lastPos.x, lastPos.y, lastPos.z);
    m_entityPlayer->yaw = newYaw;
    m_entityPlayer->pitch = newPitch;
    
    Vec3 moveVec = newPos - m_entityPlayer->position;
    
    // Anti-cheat: Check movement speed
    double horizontalDistSq = moveVec.x * moveVec.x + moveVec.z * moveVec.z;
    double maxSpeed = 3.0; // Normal max speed
    
    // Allow faster movement in special cases
    if (m_entityPlayer->hurtTime > 0 || !m_entityPlayer->onGround || !onGround)
    {
        maxSpeed = 50.0; // Knockback, jumping, falling
    }
    
    if (!fromServer && horizontalDistSq > maxSpeed * maxSpeed)
    {
        LogError("Player %d moving too fast: %.2f > %.2f", 
                m_entityPlayer->entityId, std::sqrt(horizontalDistSq), maxSpeed);
        teleportPlayer(m_entityPlayer->entityId, lastPos);
        return;
    }
    
    // Handle jumping
    if (m_entityPlayer->onGround && !onGround && moveVec.y > 0.0)
    {
        m_entityPlayer->jump();
        moveVec.y = 0.0;
    }
    
    // Don't apply vertical movement if in air (gravity handles it)
    if (!m_entityPlayer->onGround)
    {
        moveVec.y = 0.0;
    }
    
    // Apply movement
    m_entityPlayer->onGround = onGround;
    m_entityPlayer->moveEntity(moveVec.x, moveVec.y, moveVec.z);
    
    // Final position sync
    m_entityPlayer->setPosition(newPos.x, newPos.y, newPos.z);
    m_entityPlayer->yaw = newYaw;
    m_entityPlayer->pitch = newPitch;
    Server::Instance()->getNetwork()->getSender()->sendEntityMovementToTrackingPlayers(getRakssid(),m_entityPlayer);
    
    if (fromServer)
        lastPos = newPos;
    
    // Anti-fly check
    checkAntiFloat((float)moveVec.y);
}

void ClientPeer::checkAntiFloat(float deltaY)
{
    // Simple anti-fly: if player not falling and not on ground, increment counter
    if (!m_entityPlayer->onGround && deltaY >= -0.03125f)
    {
        ticksForFloatKick++;
        
        if (ticksForFloatKick > 80) // 4 seconds
        {
            /*LogWarning("Player %s floating too long", 
                      m_entityPlayer->getShowName().c_str());*/
            // TODO: Kick player or teleport them down
            ticksForFloatKick = 0;
        }
    }
    else
    {
        ticksForFloatKick = 0;
    }
}

void ClientPeer::teleportPlayer(int32_t entityId, const Vec3& pos)
{
    m_entityPlayer->setPosition(pos.x, pos.y, pos.z);
    
    auto packet = std::make_shared<S2CPacketEntityMovement>(m_entityPlayer);
    Server::Instance()->getNetwork()->sendPacket(packet, getRakssid(), true);
    
    //EntityTracker::Instance()->forceTeleport(entityId);
}

void ClientPeer::sendPositionSync(const Vec3& pos, float yaw, float pitch)
{
    auto packet = std::make_shared<S2CPacketEntityMovement>(m_entityPlayer);
    Server::Instance()->getNetwork()->sendPacket(packet, getRakssid(), true);
}