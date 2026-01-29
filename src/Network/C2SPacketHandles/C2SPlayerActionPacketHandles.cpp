#include "C2SPlayerActionPacketHandles.h"
#include "Entity/EntityPlayerMP.h"
#include "Network/protocol/C2SPackets.h"
#include "Network/protocol/S2CPackets.h"
#include "Network/ClientPeer.h"
#include "Network/ServerNetwork.h"
#include "Core.h"
#include "Chat/ChatComponent.h"
#include "Server.h"
#include <chrono>
#include "Api/PluginManager.h"
#include "Api/ChestGUI/ChestGUI.h"
#include "Enums/ItemID.h"
#include "Api/Command/GameCommandManager.h"


void C2SPlayerActionPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer,
	std::shared_ptr<C2SPacketAnimate> & packet)
{
	assert(clientPeer != NULL);

	/*LordLogInfo("handlePacket_AnimatePacket from %s, type=%d, value=%d",
	clientPeer->getName().c_str(), (int32_t)packet->m_animateType, packet->m_value);*/
	auto player = clientPeer->getEntityPlayer();
	if (player == NULL)
		return;
	
	NETWORK_DEFINE::PacketAnimateType animateType = packet->m_animateType;
	if (animateType == NETWORK_DEFINE::PacketAnimateType::ANIMATE_TYPE_BASE_ACTION)
	{
		//player->setBaseAction((ActionState)packet->m_value);
	}
	else
	{
		//player->setUpperAction((ActionState)packet->m_value);
	}

	auto sender = Server::Instance()->getNetwork()->getSender();
	sender->sendEntityAnimateToTackingPlayers(animateType, clientPeer->getEntityPlayer()->entityId, packet->m_value);
}

void C2SPlayerActionPacketHandles::handlePacket(
    std::shared_ptr<ClientPeer>& clientPeer,
    std::shared_ptr<C2SPacketAttack>& packet)
{
    assert(clientPeer != nullptr);

    auto player = clientPeer->getEntityPlayer();
    if (!player || !player->isAlive())
        return;

    if (player->hurtTime > 0)
        return;

    const float damage = 1.0f;

    bool damaged = player->attackEntityFrom(damage);
    if (!damaged)
        return;

    auto sender = Server::Instance()->getNetwork()->getSender();

    sender->syncEntityHealth(clientPeer->getRakssid(), packet->m_targetEntityRuntimeId,player->health,player->maxHealth);
    sender->syncEntityHurtTime(clientPeer->getRakssid(),packet->m_targetEntityRuntimeId,player->hurtTime);
}

void C2SPlayerActionPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer,
	std::shared_ptr<C2SPacketPlayerMovement> & packet)
{
	assert(clientPeer != NULL);

	/* for debug, added by wanglei
	if (packet->m_moving) {
	LordLogDebug("recv C2SPacketPlayerMovement from %d, recv position is (%f, %f, %f)",
	clientPeer->getEntityRuntimeID(), packet->m_x, packet->m_y, packet->m_z);
	}*/

	
	/*clientPeer->movePlayer(packet->m_x, packet->m_y, packet->m_z,
		packet->m_yaw, packet->m_pitch, packet->m_onGround, packet->m_moving, packet->m_rotating);*/
	
	auto player = clientPeer->getEntityPlayer();
	//player->position.set(packet->m_x, packet->m_y, packet->m_z);
	double dx = packet->m_x - player->position.x;
    double dy = packet->m_y - player->position.y;
    double dz = packet->m_z - player->position.z;
    
    //player->moveEntity(dx, dy, dz);
    player->prevPosition.set(player->position.x,player->position.y,player->position.z);
    player->setPosition(packet->m_x, packet->m_y, packet->m_z);
    player->prevYaw = player->yaw;
	player->prevPitch = player->pitch;
    player->yaw   = packet->m_yaw;
    player->pitch = packet->m_pitch;
    
    /*player->posDirty = true;
    player->rotDirty = true;
	player->prevYaw = player->yaw;
	player->prevPitch = player->pitch;
	player->yaw = packet->m_yaw;
	player->pitch = packet->m_pitch;
	player->rotDirty = true;*/
    player->onGround = packet->m_onGround;
	Server::Instance()->getNetwork()->getSender()->sendEntityMovementToTrackingPlayers(clientPeer->getRakssid(),player);
	/*clientPeer->movePlayer(packet->m_x, packet->m_y, packet->m_z,
		packet->m_yaw, packet->m_pitch, packet->m_onGround, packet->m_moving, packet->m_rotating);*/
	

	/* for debug, added by wanglei
	if (packet->m_moving) {
	LordLogDebug("recv C2SPacketPlayerMovement %d, after moved, now player position is (%f, %f, %f)",
	clientPeer->getEntityRuntimeID(), clientPeer->getEntityPlayer()->position.x,
	clientPeer->getEntityPlayer()->position.y, clientPeer->getEntityPlayer()->position.z);
	}*/
}

void C2SPlayerActionPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketPing> &packet)
{
    /*auto ping = std::make_shared<S2CPacketPing>();
    //ping->m_sendTime = getTimestampMs();
    ping->m_sendTime = packet->m_sendTime;
	ServerNetwork::Instance()->sendPacket(ping, clientPeer->getRakssid(), true);*/
	Server::Instance()->getNetwork()->getSender()->sendPing(clientPeer->getRakssid(), packet->m_sendTime);
}

void C2SPlayerActionPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketChatString> &packet)
{
	ChatComponentString* s = packet->m_chatComponent.get();
	if (s->msg.length() > 100) {
		LogError("recv chat msg length > 100 from %s", clientPeer->getName().c_str());
		return;
	}
	
	if (s->msg[0] == '/') {
        GameCommandManager::Instance()->executeCommand(clientPeer, s->msg);
        return;
    }

	/*if (GameCmdMgr::consumeCmd(clientPeer, s->msg)) {
		return;
	}*/
	auto sender = Server::Instance()->getNetwork()->getSender();
	sender->sendChat(std::make_shared<ChatComponentString>(s->sendId, s->msg, clientPeer->getName()));
	/*auto p = std::make_shared<S2CPacketChatString>();
	p->m_chatType = 1;
	p->m_chatComponent = std::make_shared<ChatComponentString>(s->sendId, s->msg, clientPeer->getName());
	ServerNetwork::Instance()->broadcastPacket(p);*/
}

void C2SPlayerActionPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketLogout> &packet)
{
	LogInfo("C2SPacketLogout %s logout", clientPeer->getName().c_str());
	ServerNetwork::Instance()->closeSession(clientPeer);
}

void C2SPlayerActionPacketHandles::handlePacket(
    std::shared_ptr<ClientPeer>& clientPeer,
    std::shared_ptr<C2SPacketActivateBlock>& packet)
{
    int x = packet->blockPosX;
    int y = packet->blockPosY;
    int z = packet->blockPosZ;
    
    auto chestGUI = PluginManager::Instance()->getPlugin<ChestGUI>("ChestGUI");
    if (chestGUI) {
        if (chestGUI->onOpenContainer(clientPeer, x, y, z, packet->face, 0.f)) {
            return;
        }
    }
}

void C2SPlayerActionPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketExchangeItemStack> &packet)
{
	int x = packet->blockPosX;
    int y = packet->blockPosY;
    int z = packet->blockPosZ;
    
    auto chestGUI = PluginManager::Instance()->getPlugin<ChestGUI>("ChestGUI");
    if (chestGUI) {
        if (chestGUI->onExchangeItem(clientPeer, x, y, z, 
                                     packet->index, packet->isPlayerInventoryToChest)) {
            return; 
        }
    }
}
