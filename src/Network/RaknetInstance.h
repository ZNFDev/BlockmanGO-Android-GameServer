#pragma once

#include <functional>
#include <unordered_map>
#include <memory>

#include <RakPeerInterface.h>
#include <MessageIdentifiers.h>
#include <BitStream.h>

#include "Session.h"
#include "Network/protocol/DataPacket.h"
#include "TypeDef.h"

class RaknetInstance {
public:
    enum GAME_DATA_ID {
        emNormalData   = ID_USER_PACKET_ENUM + 1,
        emCompressData
    };

public:
    RaknetInstance(const char* ip, ui16 port);
    ~RaknetInstance();

    bool listen(int maxPlayers);
    void tick();

    void send(std::shared_ptr<DataPacket> packet, ui64 sid, bool immediate = true);
    void flush(ui64 sid = 0);

    void recv(std::function<void(std::shared_ptr<DataPacket>)> cb);
    
    std::function<bool(ui64)> m_onConnect;
    std::function<bool(ui64)> m_onDisconnect;
    
    void setConnectCallback(std::function<bool(ui64)> cb) {
        m_onConnect = cb;
    }
    
    void setDisconnectCallback(std::function<bool(ui64)> cb) {
        m_onDisconnect = cb;
    }
    void disconnect(ui64 sid);

private:
    void handlePacket(RakNet::Packet* p);
    void handleNormal(RakNet::Packet* p);
    void handleCompressed(RakNet::Packet* p);

    ui64 addrToSid(const RakNet::SystemAddress& addr);

private:
    RakNet::RakPeerInterface* m_peer;
    char m_ip[32];
    ui16 m_port;

    std::unordered_map<ui64, Session> m_sessions;
    std::function<void(std::shared_ptr<DataPacket>)> m_recvCallback;
};