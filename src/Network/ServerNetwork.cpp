#include "ServerNetwork.h"
#include <iostream>

ServerNetwork* ServerNetwork::s_instance = nullptr;


ServerNetwork::ServerNetwork(const char* ip, ui16 port)
{
    s_instance = this;
    m_networkCore   = std::make_shared<ServerNetworkCore>(ip, port);
    m_networkRecver = std::make_shared<ServerNetworkRecver>();
    m_packetSender = std::make_shared<ServerPacketSender>();
}

ServerNetwork::~ServerNetwork()
{
    s_instance = this;
    m_players.clear();
}

ServerNetwork* ServerNetwork::Instance()
{
    return s_instance;
}

void ServerNetwork::host(ui32 maxSession)
{
    m_networkCore->host(maxSession);

    auto rak = m_networkCore->getRaknetInstance();

    // packet recv sexually
    rak->recv([this](std::shared_ptr<DataPacket> packet) {
        m_networkRecver->recvPacket(packet);
    });

    // conection events xxx
    rak->setConnectCallback([this](ui64 sid) {
        return onConnect(sid);
    });

    rak->setDisconnectCallback([this](ui64 sid) {
        return onDisconnect(sid);
    });
}

void ServerNetwork::logicTick()
{
    m_networkCore->connTick();
    m_networkRecver->recvTick();
    flush();
}

void ServerNetwork::flush()
{
    m_networkCore->getRaknetInstance()->flush();
}

bool ServerNetwork::onConnect(ui64 sid)
{
    auto peer = std::make_shared<ClientPeer>(sid);
    m_players[sid] = peer;

    return true;
}

bool ServerNetwork::onDisconnect(ui64 sid)
{
    auto it = m_players.find(sid);
    if (it != m_players.end()) {
        m_players.erase(it);
    }
    return true;
}

std::shared_ptr<ClientPeer> ServerNetwork::findPlayerByRakssid(ui64 sid)
{
    auto it = m_players.find(sid);
    return it == m_players.end() ? nullptr : it->second;
}

void ServerNetwork::foreachPlayer(std::function<void(std::shared_ptr<ClientPeer>)> cb)
{
    for (auto& [_, peer] : m_players)
        cb(peer);
}

int ServerNetwork::getPlayerNumber() const
{
    return (int)m_players.size();
}

void ServerNetwork::sendPacket(
    std::shared_ptr<DataPacket> packet,
    ui64 sid,
    bool immediate)
{
    if (!packet->GetNumberOfBytesUsed())
        packet->encode();

    m_networkCore->getRaknetInstance()->send(packet, sid, immediate);
}

void ServerNetwork::broadcastPacket(std::shared_ptr<DataPacket> packet)
{
    if (!packet->GetNumberOfBytesUsed())
        packet->encode();

    for (auto& [sid, peer] : m_players)
        m_networkCore->getRaknetInstance()->send(packet, sid, true);
}

void ServerNetwork::closeSession(std::shared_ptr<ClientPeer>& peer)
{
    if (!peer)
        return;

    ui64 sid = peer->getRakssid();
    m_networkCore->closeSession(sid);
    m_players.erase(sid);
}