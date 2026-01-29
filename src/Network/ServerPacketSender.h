#ifndef __PACKETSENDER_H__
#define __PACKETSENDER_H__
#include "TypeDef.h"
#include "Core.h"
//#include "Network/CommonPacketSender.h"
#include "Chat/ChatComponent.h"
#include "Network/protocol/S2CPackets.h"
#include "Network/NetworkDefine.h"

struct Vector3i;
class ServerPacketSender
{
public:
	ServerPacketSender();
	~ServerPacketSender();

	void sendPacketToTrackingPlayers(int trackedEntityId, std::shared_ptr<DataPacket> packet, bool includeSelf = false);

	//void sendPlayerActionToTrackingPlayers(NETWORK_DEFINE::PacketPlayerActionType action, int entityId, bool includeSelf = false);
	//virtual void sendEntityAnimateToTackingPlayers(NETWORK_DEFINE::PacketAnimateType animateType, int entityId, int32_t value = 0);
	/*void broadCastUpdateBlock(int x, int y, int z, int entityId = -1)
	{
		broadCastUpdateBlock(Vector3i(x, y, z), entityId);
	}*/
	//void broadCastUpdateBlock(Vector3i position, int entityId = -1);
	// runtimeID 
	void sendGameInfo(ui64 rakssid, int runtimeID, const Vector3i& spawnPos,/* const vector<String>& recipes, */bool isTimeStopped, int32_t sex, String gameType, int32_t defaultIdle);
	//void sendUserAttr(ui64 rakssid, int runtimeID, const UserAttrInfo& attr);
	//void sendUserAttrToTrackingPlayers(int entityId, const UserAttrInfo& attr);
	void sendSystemsChat(String key, String playerName, int chatType = 0);
	void sendPlaySoundByType(ui64 rakssId, uint soundType);
	void sendChat(std::shared_ptr<ChatComponentString> chatString);
	void sendChat(ui64 targetPlayerId, std::shared_ptr<ChatComponentString> chatString);
	void sendNotification(std::shared_ptr<ChatComponentNotification> notification);
	void sendNotification(ui64 rakssid, std::shared_ptr<ChatComponentNotification> notification);
	void sendUserIn(ui64 rakssId, ui64 platformUserId, String nickName, int teamId, String teamName, int curPlayer, int maxPlayer);
	void sendUserOut(ui64 platformUserId);
	void sendLoginResult(ui64 rakssId, int32_t resultCode);
	void sendPing(ui64 rakssId, ui32 sendTime);
	void sendEntityMovementToTrackingPlayers(ui64 rakssId, EntityPlayerMP*player, bool immediate = true);
	void sendEntityAnimateToTackingPlayers(NETWORK_DEFINE::PacketAnimateType animateType, int entityId, int32_t value/* = 0*/);
	void sendMessage(ui64 rakssid, const String& message);
    void sendMessageToAll(const String& message);
    void syncEntityHurtTime(ui64 rakssId, int entityId, float time);
    void syncEntityHealth(ui64 rakssId, i32 entityId, float health, float maxHealth);
private:
    std::vector<String> splitLines(const String& message);
    void sendNotificationInternal(ui64 rakssid, std::shared_ptr<ChatComponentNotification> chatNotification);
    void sendNotificationToAllInternal(std::shared_ptr<ChatComponentNotification> chatNotification);

};

#endif
