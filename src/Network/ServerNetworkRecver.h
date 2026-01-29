#pragma once
#include <memory>
#include <queue>
#include <mutex>
#include <unordered_map>

#include "Network/protocol/DataPacket.h"
#include "Network/C2SPacketDispatcher.h"
#include "Network/ClientPeer.h"

class ServerNetworkRecver {
public:
    ServerNetworkRecver();

    void recvPacket(std::shared_ptr<DataPacket>& packet);
    void recvTick();

    void deferLoginProcess(ui64 platformUserId, std::shared_ptr<DataPacket>& packet);
    bool hasBeenDeferredLogin(ui64 platformUserId);
    void clearDeferLogin(ui64 platformUserId);

private:
    bool onPreHandlePacket(std::shared_ptr<ClientPeer>& peer,
                           std::shared_ptr<DataPacket>& packet);

private:
    std::queue<std::shared_ptr<DataPacket>> m_queue;
    std::mutex m_queueMutex;

    std::shared_ptr<C2SPacketDispatcher> m_dispatcher;
    std::unordered_map<ui64, std::shared_ptr<DataPacket>> m_deferLogin;
};