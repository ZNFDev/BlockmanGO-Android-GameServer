// Network/dispatcher/C2SPacketDispatcher.h
#pragma once
#include <vector>
#include <functional>
#include <memory>
#include <memory>
#include "Network/ClientPeer.h"
#include "Network/protocol/C2SPackets.h"

template<typename T, typename Packet>
class HasHandle {
private:
    template<typename U>
    static auto test(int) -> decltype(
        U::handlePacket(
            std::declval<std::shared_ptr<ClientPeer>&>(),
            std::declval<std::shared_ptr<Packet>&>()
        ),
        std::true_type{}
    );

    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

class C2SPacketDispatcher {
public:
    using Handler = std::function<void(
        std::shared_ptr<ClientPeer>&,
        std::shared_ptr<DataPacket>&
    )>;

    using PreHandle = std::function<bool(
        std::shared_ptr<ClientPeer>&,
        std::shared_ptr<DataPacket>&
    )>;

    void setPreHandle(PreHandle h) { m_preHandle = h; }

    void dispatch(
        std::shared_ptr<ClientPeer>& peer,
        std::shared_ptr<DataPacket>& packet)
    {
        int pid = packet->pid();
        if (pid >= handlers.size()) return;

        if (m_preHandle && !m_preHandle(peer, packet))
            return;

        if (handlers[pid])
            handlers[pid](peer, packet);
    }

    template<typename T>
    void registerClass() {
        registerClassImpl<T, C2SPacketType::ProtocolEnd>();
    }

private:
    std::vector<Handler> handlers;
    PreHandle m_preHandle;

    template<typename T, C2SPacketType type>
    void registerClassImpl() {
        if constexpr (type != C2SPacketType::ProtocolBegin) {
            registerOne<T, type>();
            registerClassImpl<T, static_cast<C2SPacketType>((int)type - 1)>();
        }
    }

    template<typename T, C2SPacketType type>
    void registerOne() {
        using PacketT = C2SPacket<type>;

        if constexpr (HasHandle<T, PacketT>::value) {
            int index = static_cast<int>(type);
            if (handlers.size() <= index)
                handlers.resize(index + 1);

            handlers[index] =
                [](std::shared_ptr<ClientPeer>& peer,
                   std::shared_ptr<DataPacket>& base)
                {
                    auto pkt = std::static_pointer_cast<PacketT>(base);
                    T::handlePacket(peer, pkt);
                };
        }
    }
};