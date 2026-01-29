#include "ServerNetworkRecver.h"
#include "Network/ServerNetwork.h"
#include "Network/protocol/AutoRegisterPacketC2S.h"
#include "Network/C2SPacketHandles/C2SInitPacketHandles.h"
#include "Network/C2SPacketHandles/C2SPlayerActionPacketHandles.h"
//#include "Network/PacketHandles/C2SBreakBlockPacketHandles.h"

using namespace std::placeholders;

ServerNetworkRecver::ServerNetworkRecver()
{
    AutoRegisterC2S c2s;
    c2s.autoRegister<C2SPacketType::ProtocolEnd>();
    m_dispatcher = std::make_shared<C2SPacketDispatcher>();

    m_dispatcher->setPreHandle(
        std::bind(&ServerNetworkRecver::onPreHandlePacket, this, _1, _2)
    );

    m_dispatcher->registerClass<C2SInitPacketHandles>();
    m_dispatcher->registerClass<C2SPlayerActionPacketHandles>();
    //m_dispatcher->registerClass<C2SBreakBlockPacketHandles>();
}

void ServerNetworkRecver::recvPacket(std::shared_ptr<DataPacket>& packet)
{
    std::lock_guard<std::mutex> lock(m_queueMutex);
    m_queue.push(packet);
}

void ServerNetworkRecver::recvTick()
{
    while (true)
    {
        std::shared_ptr<DataPacket> packet;

        {
            std::lock_guard<std::mutex> lock(m_queueMutex);
            if (m_queue.empty())
                break;

            packet = m_queue.front();
            m_queue.pop();
        }

        auto peer = ServerNetwork::Instance()
            ->findPlayerByRakssid(packet->getSender());

        m_dispatcher->dispatch(peer, packet);
    }
}

bool ServerNetworkRecver::onPreHandlePacket(
    std::shared_ptr<ClientPeer>& peer,
    std::shared_ptr<DataPacket>& packet)
{
    if (!peer)
        return false;

    // if nut logged in then must allow login related packets and ignore rest
    if (!peer->hasLogon())
    {
        auto pid = packet->pid();
        if (pid != (short)C2SPacketType::Login &&
            pid != (short)C2SPacketType::CheckCSVersion &&
            pid != (short)C2SPacketType::Rebirth)
        {
            return false;
        }
    }
    return true;
}

void ServerNetworkRecver::deferLoginProcess(
    ui64 platformUserId,
    std::shared_ptr<DataPacket>& packet)
{
    m_deferLogin[platformUserId] = packet;
}

bool ServerNetworkRecver::hasBeenDeferredLogin(ui64 platformUserId)
{
    return m_deferLogin.find(platformUserId) != m_deferLogin.end();
}

void ServerNetworkRecver::clearDeferLogin(ui64 platformUserId)
{
    m_deferLogin.erase(platformUserId);
}