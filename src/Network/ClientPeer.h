// Network/ClientPeer.h
#pragma once
#include <memory>
#include "TypeDef.h"
#include <RakNetTypes.h>
#include "Network/RaknetInstance.h"
#include "Entity/EntityPlayerMP.h"

class ClientPeer {
public:
    ClientPeer(ui64 rakssid);/*
        : m_sid(sid) {}*/
    ~ClientPeer();
    ui64 getRakssid() const { return m_rakSsid; }
    bool hasLogon() {return m_logon;}
    void login();
    EntityPlayerMP* getEntityPlayer() { return m_entityPlayer; }
    void setEntityPlayer(EntityPlayerMP*player) {m_entityPlayer=player;}
    void setPlatformUserId(ui64 platformUserId) { m_platformUserId = platformUserId;}
    ui64 getPlatformUserId() { return m_platformUserId; }
    void setShowName(String name, ui64 targetId = 0) {m_showName=name;}
	String getShowName() { return m_showName; }
	void setName(String name) {m_showName=name;}
	String getName() { return m_name; }
	void sendLoginResult(bool suc, int teamId, String teamName, int curPlayer, int maxPlayer);

private:
    void checkAntiFloat(float deltaY);
    void teleportPlayer(int32_t entityId, const Vec3& pos);
    void sendPositionSync(const Vec3& pos, float yaw, float pitch);
    
    ui64 m_rakSsid;
    bool m_logon = false;
    ui64 m_platformUserId = 0;
    EntityPlayerMP* m_entityPlayer = nullptr;
	String m_name = "noname";
	String m_showName = "noshowname";
	String m_teamName = "noteamname";
	
	// Movement tracking
    Vec3 lastPos;
    int ticksForFloatKick;
    bool hasMoved;
    int currentTicks;
public:
    void movePlayer(float toX, float toY, float toZ, float toYaw, float toPitch, 
                   bool onGround, bool toMoving, bool rotating, bool fromServer = false);
};