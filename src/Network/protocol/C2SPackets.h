#ifndef __C2S_PACKETS_H__
#define __C2S_PACKETS_H__
#include <array>
#include "Network/protocol/PacketDefine.h"
#include "Network/NetworkDefine.h"
#include "Chat/ChatComponent.h"


//C2SPacketAttack
_BEGIN_PACKET_C2S(C2SPacketType::Attack, DataPacket::emNormal, C2SPacketAttack)
_SERIALIZE_MEMBER(i32, m_targetEntityRuntimeId)
_SERIALIZE_MEMBER(real32, m_targetX)
_SERIALIZE_MEMBER(real32, m_targetY)
_SERIALIZE_MEMBER(real32, m_targetZ)
_END_PACKET

//C2SPacketCheckCSVersion
_BEGIN_PACKET_C2S(C2SPacketType::CheckCSVersion, DataPacket::emNormal, C2SPacketCheckCSVersion)
_SERIALIZE_MEMBER(int, m_version)
_END_PACKET

//C2SPacketLogin
_BEGIN_PACKET_C2S(C2SPacketType::Login, DataPacket::emNormal, C2SPacketLogin)
_SERIALIZE_MEMBER(String, m_gameToken)
_SERIALIZE_MEMBER(String, m_playerName)
_SERIALIZE_MEMBER(ui16, m_netVersion)
_SERIALIZE_MEMBER(ui64, m_platformUserId)
_SERIALIZE_MEMBER(ui64, m_gameTimestamp)
_SERIALIZE_MEMBER(String, m_language)
_END_PACKET

//C2SPacketAnimate
_BEGIN_PACKET_C2S(C2SPacketType::Animate, DataPacket::emNormal, C2SPacketAnimate)
_SERIALIZE_MEMBER(i32, m_entityRuntimeId)
_SERIALIZE_MEMBER(NETWORK_DEFINE::PacketAnimateType, m_animateType)
_SERIALIZE_MEMBER(i32, m_value)
_END_PACKET

//C2SPacketExchangeItemStack
_BEGIN_PACKET_C2S(C2SPacketType::ExchangeItemStack, DataPacket::emNormal, C2SPacketExchangeItemStack)
_SERIALIZE_MEMBER(bool8, isPlayerInventoryToChest)
_SERIALIZE_MEMBER(i32, touchTime)
_SERIALIZE_MEMBER(i32, index)
_SERIALIZE_MEMBER(i32, face)
_SERIALIZE_MEMBER(C2SPACKET_DETAIL::Vector3, hitPos)
_SERIALIZE_MEMBER(i16, blockPosX)
_SERIALIZE_MEMBER(i16, blockPosY)
_SERIALIZE_MEMBER(i16, blockPosZ)
_END_PACKET

//C2SPacketChatString
_BEGIN_PACKET_C2S(C2SPacketType::ChatMessageString, DataPacket::emNormal, C2SPacketChatString)
_SERIALIZE_MEMBER(i32, m_chatType)
_SERIALIZE_MEMBER(std::shared_ptr<ChatComponentString>, m_chatComponent)
_END_PACKET

//C2SPacketLogout
_BEGIN_PACKET_C2S(C2SPacketType::Logout, DataPacket::emNormal, C2SPacketLogout)
_END_PACKET


//C2SPacketPing
_BEGIN_PACKET_C2S(C2SPacketType::Ping, DataPacket::emNormal, C2SPacketPing)
_SERIALIZE_MEMBER(ui32, m_sendTime)
_END_PACKET

//C2SPacketPlayerMovement
_BEGIN_PACKET_C2S(C2SPacketType::PlayerMovement, DataPacket::emNormal, C2SPacketPlayerMovement)
public:
	C2SPacket()
		: m_x(0.f)
		, m_y(0.f)
		, m_z(0.f)
		, m_yaw(0.f)
		, m_pitch(0.f)
		, m_onGround(false)
		, m_moving(false)
		, m_rotating(false)
	{}

	C2SPacket(float x, float y, float z, float yaw, float pitch, bool onground)
		: m_x(x)
		, m_y(y)
		, m_z(z)
		, m_yaw(yaw)
		, m_pitch(pitch)
		, m_onGround(onground)
		, m_moving(false)
		, m_rotating(false)
	{}

_SERIALIZE_MEMBER(i32, m_playerRuntimeId)
_SERIALIZE_MEMBER(real32, m_x)
_SERIALIZE_MEMBER(real32, m_y)
_SERIALIZE_MEMBER(real32, m_z)
_SERIALIZE_MEMBER(real32, m_yaw)
_SERIALIZE_MEMBER(real32, m_pitch)
_SERIALIZE_MEMBER(bool8, m_onGround)
_SERIALIZE_MEMBER(bool8, m_moving)
_SERIALIZE_MEMBER(bool8, m_rotating)
_END_PACKET

//C2SPacketActivateBlock
_BEGIN_PACKET_C2S(C2SPacketType::ActivateBlock, DataPacket::emNormal, C2SPacketActivateBlock)
_SERIALIZE_MEMBER(i16, blockPosX)
_SERIALIZE_MEMBER(i16, blockPosY)
_SERIALIZE_MEMBER(i16, blockPosZ)
_SERIALIZE_MEMBER(i32, face)
_SERIALIZE_MEMBER(C2SPACKET_DETAIL::Vector3, hitPos)
_END_PACKET



#endif



