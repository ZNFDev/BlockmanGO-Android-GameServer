#include "Core.h"
#include "RaknetInstance.h"
#include "protocol/DataPacketFactory.h"
#include <cstring>
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>

using namespace RakNet;

RaknetInstance::RaknetInstance(const char* ip, ui16 port) {
    strcpy(m_ip, ip);
    m_port = port;
    m_peer = RakPeerInterface::GetInstance();
}

RaknetInstance::~RaknetInstance() {
    m_peer->Shutdown(0);
    RakPeerInterface::DestroyInstance(m_peer);
}

bool RaknetInstance::listen(int maxPlayers) {
    SocketDescriptor sd(m_port, m_ip[0] ? m_ip : nullptr);
    if (m_peer->Startup(maxPlayers, &sd, 1) != RAKNET_STARTED)
        return false;

    m_peer->SetMaximumIncomingConnections(maxPlayers);
    return true;
}

void RaknetInstance::recv(std::function<void(std::shared_ptr<DataPacket>)> cb) {
    m_recvCallback = cb;
}

void RaknetInstance::tick() {
    for (Packet* p = m_peer->Receive(); p; m_peer->DeallocatePacket(p), p = m_peer->Receive()) {
        handlePacket(p);
    }
}

void RaknetInstance::handlePacket(Packet* p) {
    ui64 sid = addrToSid(p->systemAddress);
    switch (p->data[0]) {
        case ID_NEW_INCOMING_CONNECTION: {
            Session s;
            s.addr = p->systemAddress;
            m_sessions[sid] = s;
            if (m_onConnect) m_onConnect(sid);
            LogInfo("[New Connection] session id -> %llu", (unsigned long long)sid);
            break;
            }

        case ID_DISCONNECTION_NOTIFICATION:
        case ID_CONNECTION_LOST:
            m_sessions.erase(sid);
            if (m_onDisconnect) m_onDisconnect(sid);
            LogInfo("[Disconnected] session id -> %llu", (unsigned long long)sid);
            break;

        case emNormalData:
            handleNormal(p);
            break;

        case emCompressData:
            handleCompressed(p);
            break;
    }
}

#define GET_PID(data) ntohs(*(ui16*)(data + 1))

void RaknetInstance::handleNormal(Packet* p) {
    ui16 pid = GET_PID(p->data);

    auto packet = std::shared_ptr<DataPacket>(
    C2SDataPacketFactory::getInstance()->create(pid)
    );
    if (!packet){
        LogWarn("packet is nullptr; the pid -> %d", pid);
        return;}

    packet->Write((char*)p->data + 3, p->length - 3);
    packet->decode();
    packet->setSender(addrToSid(p->systemAddress));

    if (m_recvCallback) {
        m_recvCallback(packet);
    }
}

void RaknetInstance::handleCompressed(Packet* p) {
    uint32_t pos = 1;

    while (pos < p->length) {
        ui16 pid = ntohs(*(ui16*)(p->data + pos));
        pos += 2;

        ui16 len = ntohs(*(ui16*)(p->data + pos));
        pos += 2;

        auto packet = std::shared_ptr<DataPacket>(
        C2SDataPacketFactory::getInstance()->create(pid)
        );
        if (!packet) break;

        packet->Write((char*)p->data + pos, len);
        packet->decode();
        packet->setSender(addrToSid(p->systemAddress));

        if (m_recvCallback)
            m_recvCallback(packet);

        pos += len;
    }
}

void RaknetInstance::send(std::shared_ptr<DataPacket> packet, ui64 sid, bool immediate) {
    auto it = m_sessions.find(sid);
    if (it == m_sessions.end()) return;

    if (immediate) {
        BitStream bs;
        bs.Write((char)emNormalData);
        bs.Write((ui16)packet->pid());
        bs.Write((const char *)packet->GetData(), packet->GetNumberOfBytesUsed());

        PacketReliability rel = packet->channel() == 0 ? RELIABLE : RELIABLE_ORDERED;
        m_peer->Send(&bs, HIGH_PRIORITY, rel, packet->channel(), it->second.addr, false);
    } else {
        it->second.sendQueue.push_back(packet);
    }
}

void RaknetInstance::flush(ui64 sid) {
    for (auto& [id, session] : m_sessions) {
        if (sid != 0 && id != sid) continue;

        BitStream bs;
        bs.Write((char)emCompressData);

        for (auto& pk : session.sendQueue) {
            bs.Write((ui16)pk->pid());
            bs.Write((ui16)pk->GetNumberOfBytesUsed());
            bs.Write((const char *)pk->GetData(), pk->GetNumberOfBytesUsed());
        }

        if (bs.GetNumberOfBytesUsed() > 1)
            m_peer->Send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0, session.addr, false);

        session.sendQueue.clear();
    }
}

void RaknetInstance::disconnect(ui64 sid) {
    auto it = m_sessions.find(sid);
    if (it != m_sessions.end()) {
        m_peer->CloseConnection(it->second.addr, true);
        m_sessions.erase(it);
    }
}

ui64 RaknetInstance::addrToSid(const SystemAddress& addr) {
    return SystemAddress::ToInteger(addr);
}