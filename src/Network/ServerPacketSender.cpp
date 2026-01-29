#include "ServerPacketSender.h"
#include "Network/ServerNetwork.h"
#include "Server.h"
#include <list>
std::vector<String> ServerPacketSender::splitLines(const String& message) {
    std::vector<String> lines;
    std::istringstream stream(message);
    String line;
    
    while (std::getline(stream, line, '\n')) {
        // Remove carriage return if present (for \r\n line endings)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }
    
    // If message doesn't end with newline, the last line might be missed
    if (!message.empty() && message.back() != '\n' && lines.empty()) {
        lines.push_back(message);
    }
    
    return lines;
}

ServerPacketSender::ServerPacketSender()
{

}

ServerPacketSender::~ServerPacketSender()
{

}

void ServerPacketSender::sendPacketToTrackingPlayers(int trackedEntityId, std::shared_ptr<DataPacket> packet, bool includeSelf/* = false*/)
{
    /*auto network = Server::Instance()->getNetwork();
	if (includeSelf) {
		EntityPlayerMP* self = dynamic_cast<EntityPlayerMP*>(Server::Instance()->getWorld()->getPlayerEntity(trackedEntityId));
		if (self) {
			network->sendPacket(packet, self->getRaknetID(), true);
		}
	}

	const auto& targetPlayers = EntityTracker::Instance()->getTrackingPlayersOf(trackedEntityId);
	for (const auto& pair : targetPlayers)
	{
		network->sendPacket(packet, dynamic_cast<EntityPlayerMP*>(pair.second)->getRaknetID(), true);
	}*/
}

void ServerPacketSender::sendGameInfo(ui64 rakssid, int runtimeID, const Vector3i& spawnPos, 
	/*const vector<String>& recipes, */bool isTimeStopped, int32_t sex, String gameType, int32_t defaultIdle)
{
	auto packet = std::make_shared<S2CPacketGameInfo>();
	packet->m_playerRuntimeId = runtimeID;
	//packet->spawnPos = spawnPos;
	packet->spawnPos = {
        spawnPos.x,
        spawnPos.y,
        spawnPos.z
    };
	//packet->recipes = recipes;
	packet->recipes.clear();
	packet->isTimeStopped = isTimeStopped;
	packet->sex = sex;
	packet->m_gameType = gameType;
	packet->m_defaultIdle = defaultIdle;
	packet->m_coinMapping.clear();
	/*std::map<int, int> coinMapping = CoinManager::Instance()->m_coinMapping;
	for (std::map<int, int>::iterator it = coinMapping.begin(); it != coinMapping.end(); ++it)
	{
		packet->m_coinMapping.push_back({ it->first, it->second });
	}*/

	ServerNetwork::Instance()->sendPacket(packet, rakssid, true);
}

void ServerPacketSender::sendSystemsChat(String key, String playerName, int chatType)
{
	/*auto packet = std::make_shared<S2CPacketChatTranslation>();
	auto chatComponentTranslation = std::make_shared<ChatComponentTranslation>();
	FormatArgs args = FormatArgs(playerName);
	chatComponentTranslation->key = key;
	chatComponentTranslation->formatArgs.push_back(args);
	packet->m_chatType = chatType;
	packet->m_chatComponent = chatComponentTranslation;
	Server::Instance()->getNetwork()->broadCastEntityPacket(packet);*/
}

void ServerPacketSender::sendPlaySoundByType(ui64 rakssId, uint soundType)
{
	auto packet = std::make_shared<S2CPacketPlaySound>();
	packet->m_soundType = soundType;
	packet->m_entityId = 0;
	Server::Instance()->getNetwork()->sendPacket(packet, rakssId, true);
}

void ServerPacketSender::sendChat(std::shared_ptr<ChatComponentString> chatString)
{
	auto packet = std::make_shared<S2CPacketChatString>();
	packet->m_chatType = 1;
	packet->m_chatComponent = chatString;
	Server::Instance()->getNetwork()->broadCastEntityPacket(packet);
}

void ServerPacketSender::sendUserIn(ui64 rakssId, ui64 platformUserId, String nickName, int teamId, String teamName, int curPlayer, int maxPlayer)
{
	auto packet = std::make_shared<S2CPacketUserIn>();
	packet->m_nickName = nickName;
	packet->m_platformUserId = platformUserId;
	packet->m_teamId = teamId;
	packet->m_teamName = teamName;
	packet->m_curPlayer = curPlayer;
	packet->m_maxPlayer = maxPlayer;

	if (rakssId == 0)
	{
		Server::Instance()->getNetwork()->broadCastEntityPacket(packet);
	}
	else
	{
		Server::Instance()->getNetwork()->sendPacket(packet, rakssId, true);
	}

}

void ServerPacketSender::sendUserOut(ui64 platformUserId)
{
	auto packet = std::make_shared<S2CPacketUserOut>();
	packet->m_platformUserId = platformUserId;
	Server::Instance()->getNetwork()->broadCastEntityPacket(packet);
}

void ServerPacketSender::sendLoginResult(ui64 rakssId, int32_t resultCode)
{
	auto packet = std::make_shared<S2CPacketLoginResult>();
	packet->m_resultCode = resultCode;
	Server::Instance()->getNetwork()->sendPacket(packet, rakssId, true);
}

void ServerPacketSender::sendPing(ui64 rakssId, ui32 sendTime)
{
	auto packet = std::make_shared<S2CPacketPing>();
	packet->m_sendTime = sendTime;
	Server::Instance()->getNetwork()->sendPacket(packet, rakssId, true);
}

void ServerPacketSender::sendEntityMovementToTrackingPlayers(ui64 rakssId, EntityPlayerMP*player, bool immediate) {
    auto packet = std::make_shared<S2CPacketEntityMovement>(player);
	for (auto it : Server::Instance()->getEntityTracker()->getEntityPlayers())
	{
		EntityPlayerMP* pPlayer = (EntityPlayerMP*)(it);
		if (pPlayer->getRaknetID() == rakssId) continue;
		Server::Instance()->getNetwork()->sendPacket(packet, pPlayer->getRaknetID(), immediate);
	}
}

void ServerPacketSender::sendEntityAnimateToTackingPlayers(NETWORK_DEFINE::PacketAnimateType animateType, int entityId, int32_t value/* = 0*/)
{
	auto animatePacket = std::make_shared<S2CPacketAnimate>();
	animatePacket->m_animateType = animateType;
	animatePacket->m_entityRuntimeId = entityId;
	animatePacket->m_value = value;
	for (auto it : Server::Instance()->getEntityTracker()->getEntityPlayers())
	{
		EntityPlayerMP* pPlayer = (EntityPlayerMP*)(it);
		if (pPlayer->entityId == entityId) continue;
		Server::Instance()->getNetwork()->sendPacket(animatePacket, pPlayer->getRaknetID(), true);
	}
}

void ServerPacketSender::sendNotificationInternal(ui64 rakssid, std::shared_ptr<ChatComponentNotification> chatNotification) {
    auto packet = std::make_shared<S2CPacketChatNotification>();
    packet->m_chatType = 0;
    packet->m_chatComponent = chatNotification;
    Server::Instance()->getNetwork()->sendPacket(packet, rakssid, true);
}

void ServerPacketSender::sendNotificationToAllInternal(std::shared_ptr<ChatComponentNotification> chatNotification) {
    auto packet = std::make_shared<S2CPacketChatNotification>();
    packet->m_chatType = 0;
    packet->m_chatComponent = chatNotification;
    
    for (auto it : Server::Instance()->getEntityTracker()->getEntityPlayers()) {
        EntityPlayerMP* pPlayer = (EntityPlayerMP*)(it);
        Server::Instance()->getNetwork()->sendPacket(packet, pPlayer->getRaknetID(), true);
    }
}

void ServerPacketSender::sendNotification(ui64 rakssid, std::shared_ptr<ChatComponentNotification> chatNotification) {
    if (!chatNotification) {
        return;
    }
    
    std::vector<String> lines = splitLines(chatNotification->msgContext);
    
    if (lines.size() <= 1) {
        sendNotificationInternal(rakssid, chatNotification);
    } else {
        for (const String& line : lines) {
            auto lineNotification = std::make_shared<ChatComponentNotification>();
            lineNotification->msgContext = line;
            sendNotificationInternal(rakssid, lineNotification);
        }
    }
}

void ServerPacketSender::sendNotification(std::shared_ptr<ChatComponentNotification> chatNotification) {
    if (!chatNotification) {
        return;
    }
    
    std::vector<String> lines = splitLines(chatNotification->msgContext);
    
    if (lines.size() <= 1) {
        sendNotificationToAllInternal(chatNotification);
    } else {
        for (const String& line : lines) {
            auto lineNotification = std::make_shared<ChatComponentNotification>();
            lineNotification->msgContext = line;
            sendNotificationToAllInternal(lineNotification);
        }
    }
}

void ServerPacketSender::sendMessage(ui64 rakssid, const String& message) {
    auto chatNotification = std::make_shared<ChatComponentNotification>();
    chatNotification->msgContext = message;
    sendNotification(rakssid, chatNotification);
}

void ServerPacketSender::sendMessageToAll(const String& message) {
    auto chatNotification = std::make_shared<ChatComponentNotification>();
    chatNotification->msgContext = message;
    sendNotification(chatNotification);
}

void ServerPacketSender::syncEntityHurtTime(ui64 rakssId, int entityId, float time)
{
	auto packet = std::make_shared<S2CPacketEntityHurtTime>();
	packet->entityId = entityId;
	packet->time = time;
	if (rakssId == 0) {
		for (auto it : Server::Instance()->getEntityTracker()->getEntityPlayers())
	{
		EntityPlayerMP* pPlayer = (EntityPlayerMP*)(it);
		Server::Instance()->getNetwork()->sendPacket(packet, pPlayer->getRaknetID(), true);
	}
	} else {
		Server::Instance()->getNetwork()->sendPacket(packet, rakssId, true);
		}
}

void ServerPacketSender::syncEntityHealth(ui64 rakssId, i32 entityId, float health, float maxHealth)
{
	auto packet = std::make_shared<S2CPacketSyncEntityHealth>();
	packet->entityId = entityId;
	packet->health = health;
	packet->maxHealth = maxHealth;

	if (rakssId != 0)
	{
		Server::Instance()->getNetwork()->sendPacket(packet, rakssId, true);
	}
	else
	{
		for (auto it : Server::Instance()->getEntityTracker()->getEntityPlayers())
	{
		EntityPlayerMP* pPlayer = (EntityPlayerMP*)(it);
		Server::Instance()->getNetwork()->sendPacket(packet, pPlayer->getRaknetID(), true);
	}
	}
}