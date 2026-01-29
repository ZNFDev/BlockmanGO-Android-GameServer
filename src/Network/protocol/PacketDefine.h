#pragma once
#ifndef PACKET_DEFINE_H
#define PACKET_DEFINE_H
#include <functional>
#include <vector>
#include <iostream>
#include <cstring>
#include <type_traits>
#include "Network/protocol/DataPacket.h"


// =======================================================================
// SECTION 1: Mocks & Dependencies
// (These replace Core.h, DataPacket.h, and the Serializer includes)
// =======================================================================

namespace LORD {
    template<typename T>
    using vector = std::vector<T>;
}
using namespace LORD;

// Mocking BLOCKMAN::void_t
namespace BLOCKMAN {
    struct void_t {};
    inline constexpr void_t void_value{};
}

// =======================================================================
// SECTION 2: Your Code (PacketDefine.h)
// =======================================================================


template<S2CPacketType type>
class S2CPacket;

template<C2SPacketType type>
class C2SPacket;

template<typename Packet>
class PacketBase
{
private:
    template<typename T>
    static void relayToWrite(Packet* objPtr, T Packet::* memberPtr)
    {
        // objPtr is 'this', which inherits DataPacket -> NetDataStream
        Serializer::write(objPtr->*memberPtr, objPtr);
    }

    template<typename T>
    static void relayToRead(Packet* objPtr, T Packet::* memberPtr)
    {
        Serializer::read(objPtr->*memberPtr, objPtr);
    }

protected:
    static typename std::vector<std::function<void(Packet*)>> encoders;
    static typename std::vector<std::function<void(Packet*)>> decoders;
    static bool isInitialized;

    template<typename T>
    static T addMember(T Packet::* memberPtr)
    {
        // Only register the member reflection data ONCE per Packet Type
        if (!isInitialized)
        {
            using std::placeholders::_1;
            encoders.push_back(std::bind(&PacketBase::relayToWrite<T>, _1, memberPtr));
            decoders.push_back(std::bind(&PacketBase::relayToRead<T>, _1, memberPtr));
        }
        return T(); // Return default constructed value to initialize the member
    }

    void callEncoders()
    {
        for (const auto& encoder : encoders)
        {
            encoder(static_cast<Packet*>(this));
        }
    }

    void callDecoders()
    {
        for (const auto& decoder : decoders)
        {
            decoder(static_cast<Packet*>(this));
        }
    }
};

template<typename Packet>
typename std::vector<std::function<void(Packet*)>> PacketBase<Packet>::encoders;
template<typename Packet>
typename std::vector<std::function<void(Packet*)>> PacketBase<Packet>::decoders;
template<typename Packet>
bool PacketBase<Packet>::isInitialized = false;

// PACKET BEGIN
#define _INNER_BEGIN_PACKET(TYPE, CHANNEL, NAME, PACKETNAME)                   \
using PACKETNAME = NAME < TYPE >;                                              \
template<>                                                                     \
class NAME < TYPE > : public PacketBase< NAME < TYPE > >, public DataPacket    \
{                                                                              \
private:                                                                       \
    using Packet = NAME < TYPE >;                                              \
                                                                               \
public:                                                                        \
    template<typename = void>                                                  \
    NAME(::BLOCKMAN::void_t = ::BLOCKMAN::void_value) { isInitialized = true; }    \
    int  channel() override { return CHANNEL; }                                \
    ui16  pid() override { return static_cast<ui16>(TYPE); }                   \
    void encode() override { callEncoders(); }                                 \
    void decode() override { callDecoders(); }

// DEF ARG (The Reflection Magic)
#define _SERIALIZE_MEMBER(A, a)                                                \
public:                                                                        \
    A a = addMember(&Packet::a);

//PACKET END
#define _END_PACKET };


// S2C PACKET
#define _BEGIN_PACKET_S2C(TYPE, CHANNEL, PACKETNAME)                           \
template<>                                                                     \
class S2CPacket<TYPE>;                                                         \
_INNER_BEGIN_PACKET(TYPE, CHANNEL, S2CPacket, PACKETNAME)


// C2S PACKET
#define _BEGIN_PACKET_C2S(TYPE, CHANNEL, PACKETNAME)                           \
template<>                                                                     \
class C2SPacket<TYPE>;                                                         \
_INNER_BEGIN_PACKET(TYPE, CHANNEL, C2SPacket, PACKETNAME) 


#define DEFINE_NETWORK_SERIALIZER(...)                                         \
void netRead(NetDataStream *dataStream)                                        \
{                                                                              \
    Serializer::readMultiple(dataStream, ##__VA_ARGS__);                       \
}                                                                              \
void netWrite(NetDataStream *dataStream) const                                 \
{                                                                              \
    Serializer::writeMultiple(dataStream, ##__VA_ARGS__);                      \
}

#endif // !__PACKETDEFINE_H__
