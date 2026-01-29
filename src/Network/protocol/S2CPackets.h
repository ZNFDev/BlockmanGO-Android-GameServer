#ifndef __S2C_PACKETS_H__
#define __S2C_PACKETS_H__

#include <array>
#include "Network/protocol/PacketDefine.h"
#include "Network/NetworkDefine.h"
#include "Chat/ChatComponent.h"
#include "Entity/EntityPlayerMP.h"
#include <list>
#include <cmath>
/*struct Vector3 { float x, y, z; };
struct Vector3i { int x, y, z; };*/
struct Vector3;
struct Vector3i;


namespace S2CPACKET_DETAIL
{
	using Vector3 = std::array<real32, 3>;
	using Vector3i = std::array<i32, 3>;
}

namespace NETWORK_DEFINE
{
    class S2CPacketUpdateBlockInfo{
	public:
		i16 x, y, z;
		ui16 blockMetaAndId;

		S2CPacketUpdateBlockInfo() {}
		S2CPacketUpdateBlockInfo(const Vector3i& pos, int blockId, int blockMeta = 0)
			: x((i16)pos.x)
			, y((i16)pos.y)
			, z((i16)pos.z)
			, blockMetaAndId(blockMeta << 12 | blockId & 0xFFF)
		{
		}
		DEFINE_NETWORK_SERIALIZER(x, y, z, blockMetaAndId);
		ui16 getBlockId() const { return blockMetaAndId & 0xFFF; }
		ui8 getBlockMeta() const { return (blockMetaAndId >> 12) & 15; }
	};
	struct CoinMapping
	{
		i32 coinId;
		i32 itemId;
		DEFINE_NETWORK_SERIALIZER(coinId, itemId);

		CoinMapping() = default;
		CoinMapping(int coinId, int itemId)
		{
			this->coinId = coinId;
			this->itemId = itemId;
		}
	};
	
	struct EnchantmentInfo
	{
		i16 id;
		i16 level;
		DEFINE_NETWORK_SERIALIZER(id, level);
	};
	
	struct ItemStackInfo
	{
		bool8 valid;
		i32 id;
		i32 size;
		i32 damage;
		i32 curClipBullet;
		i32 totalBullet;
		i32 index;
		i32 maxDamage;
		bool8 needAdjustStackIndex;
		std::vector<EnchantmentInfo> enchantments;
		DEFINE_NETWORK_SERIALIZER(valid, id, size, damage, curClipBullet, totalBullet, index, maxDamage, needAdjustStackIndex, enchantments);

		ItemStackInfo() = default;
		
	};
}

//S2CPacketAnimate
_BEGIN_PACKET_S2C(S2CPacketType::Animate, DataPacket::emNormal, S2CPacketAnimate)
_SERIALIZE_MEMBER(i32, m_entityRuntimeId)
_SERIALIZE_MEMBER(NETWORK_DEFINE::PacketAnimateType, m_animateType)
_SERIALIZE_MEMBER(i32, m_value)
_END_PACKET

// S2CPacketEntityMovement
_BEGIN_PACKET_S2C(S2CPacketType::EntityMovement, DataPacket::emNormal, S2CPacketEntityMovement)
public:
    // Existing constructors (KEEP THEM)
    S2CPacket(int etyid)
        : m_entityId(etyid)
        , m_x(0)
        , m_y(0)
        , m_z(0)
        , m_yaw(0.0f)
        , m_pitch(0.0f)
        , m_moving(false)
        , m_rotating(false)
    {}

    S2CPacket(int etyid, i16 x, i16 y, i16 z)
        : m_entityId(etyid)
        , m_x(x)
        , m_y(y)
        , m_z(z)
        , m_yaw(0.0f)
        , m_pitch(0.0f)
        , m_moving(true)
        , m_rotating(false)
    {}

    S2CPacket(int etyid, real32 yaw, real32 pitch)
        : m_entityId(etyid)
        , m_x(0)
        , m_y(0)
        , m_z(0)
        , m_yaw(yaw)
        , m_pitch(pitch)
        , m_moving(false)
        , m_rotating(true)
    {}

    S2CPacket(int etyid, i16 x, i16 y, i16 z, real32 yaw, real32 pitch)
        : m_entityId(etyid)
        , m_x(x)
        , m_y(y)
        , m_z(z)
        , m_yaw(yaw)
        , m_pitch(pitch)
        , m_moving(true)
        , m_rotating(true)
    {}

    S2CPacket(Entity* ent)
    {
        EntityPlayerMP* p = static_cast<EntityPlayerMP*>(ent);
        m_entityId = p->entityId;
    
        double dx = p->position.x - p->prevPosition.x;
        double dy = p->position.y - p->prevPosition.y;
        double dz = p->position.z - p->prevPosition.z;
    
        m_x = (i16)(dx * 32.0);
        m_y = (i16)(dy * 32.0);
        m_z = (i16)(dz * 32.0);
    
        m_yaw   = p->yaw;
        m_pitch = p->pitch;
    
        m_moving   = (dx != 0 || dy != 0 || dz != 0);
        m_rotating = true;
    }
_SERIALIZE_MEMBER(i32,    m_entityId)
_SERIALIZE_MEMBER(i16,    m_x)
_SERIALIZE_MEMBER(i16,    m_y)
_SERIALIZE_MEMBER(i16,    m_z)
_SERIALIZE_MEMBER(real32, m_yaw)
_SERIALIZE_MEMBER(real32, m_pitch)
_SERIALIZE_MEMBER(bool8,  m_moving)
_SERIALIZE_MEMBER(bool8,  m_rotating)
_END_PACKET

// S2CPacketUserIn
_BEGIN_PACKET_S2C(S2CPacketType::UserIn, DataPacket::emNormal, S2CPacketUserIn)
_SERIALIZE_MEMBER(ui64, m_platformUserId)
_SERIALIZE_MEMBER(String, m_nickName)
_SERIALIZE_MEMBER(i32, m_teamId)
_SERIALIZE_MEMBER(String, m_teamName)
_SERIALIZE_MEMBER(i32, m_curPlayer)
_SERIALIZE_MEMBER(i32, m_maxPlayer)
_END_PACKET

// S2CPacketUserOut
_BEGIN_PACKET_S2C(S2CPacketType::UserOut, DataPacket::emNormal, S2CPacketUserOut)
_SERIALIZE_MEMBER(ui64, m_platformUserId)
_END_PACKET

// S2CPacketLoginResult
_BEGIN_PACKET_S2C(S2CPacketType::LoginFailure, DataPacket::emNormal, S2CPacketLoginResult)
_SERIALIZE_MEMBER(i32, m_resultCode)
_END_PACKET

// S2CPacketPing
_BEGIN_PACKET_S2C(S2CPacketType::Ping, DataPacket::emNormal, S2CPacketPing)
_SERIALIZE_MEMBER(ui32, m_sendTime)
_END_PACKET

// S2CPacketCheckCSVersionResult
_BEGIN_PACKET_S2C(S2CPacketType::CheckCSVersionResult, DataPacket::emNormal, S2CPacketCheckCSVersionResult)
_SERIALIZE_MEMBER(bool8, m_success)
_SERIALIZE_MEMBER(int, m_serverVersion)
_END_PACKET

//S2CPacketGameInfo
_BEGIN_PACKET_S2C(S2CPacketType::GameInfo, DataPacket::emNormal, S2CPacketGameInfo)
_SERIALIZE_MEMBER(i32, m_playerRuntimeId)
_SERIALIZE_MEMBER(S2CPACKET_DETAIL::Vector3i, spawnPos)
_SERIALIZE_MEMBER(std::vector<String>, recipes)
_SERIALIZE_MEMBER(bool8, isTimeStopped)
_SERIALIZE_MEMBER(i32, sex)
_SERIALIZE_MEMBER(String, m_gameType)
_SERIALIZE_MEMBER(i32, m_defaultIdle)
_SERIALIZE_MEMBER(std::vector<NETWORK_DEFINE::CoinMapping>, m_coinMapping)
_END_PACKET

_BEGIN_PACKET_S2C(S2CPacketType::PlaySound, DataPacket::emNormal, S2CPacketPlaySound)
_SERIALIZE_MEMBER(uint, m_soundType)
_SERIALIZE_MEMBER(i32, m_entityId)
//_SERIALIZE_MEMBER(String, m_soundName)
//_SERIALIZE_MEMBER(real32, m_volumn)
//_SERIALIZE_MEMBER(real32, m_pitch)
_END_PACKET

//S2CPacketSetAllowFlying
_BEGIN_PACKET_S2C(S2CPacketType::SetAllowFlying, DataPacket::emNormal, S2CPacketSetAllowFlying)
_SERIALIZE_MEMBER(bool8, allowFlying)
_END_PACKET

// S2CPacketUpdateBlocks
_BEGIN_PACKET_S2C(S2CPacketType::UpdateBlocks, DataPacket::emNormal, S2CPacketUpdateBlocks)
_SERIALIZE_MEMBER(std::vector<NETWORK_DEFINE::S2CPacketUpdateBlockInfo>, updates)
_END_PACKET

_BEGIN_PACKET_S2C(S2CPacketType::GameStatus, DataPacket::emNormal, S2CPacketGameStatus)
_SERIALIZE_MEMBER(i32, m_status)
_END_PACKET

// S2CPacketChatString
_BEGIN_PACKET_S2C(S2CPacketType::ChatMessageString, DataPacket::emNormal, S2CPacketChatString)
_SERIALIZE_MEMBER(i32, m_chatType)
_SERIALIZE_MEMBER(std::shared_ptr<ChatComponentString>, m_chatComponent)
_END_PACKET

// ChatComponentNotification
_BEGIN_PACKET_S2C(S2CPacketType::ChatMessageNotification, DataPacket::emNormal, S2CPacketChatNotification)
_SERIALIZE_MEMBER(i32, m_chatType)
_SERIALIZE_MEMBER(std::shared_ptr<ChatComponentNotification>, m_chatComponent)
_END_PACKET

// S2CPacketSpawnPlayer
_BEGIN_PACKET_S2C(S2CPacketType::SpawnPlayer, DataPacket::emNormal, S2CPacketSpawnPlayer)
public:
    S2CPacket(Entity* ent)
    {
        EntityPlayerMP* p =
            static_cast<EntityPlayerMP*>(ent);
        m_entityID = p->entityId;

        m_name      = p->getCommandSenderName();
        m_showName = p->getShowName();

        m_posX = (i32)(p->position.x * 32.0f);
        m_posY = (i32)(p->position.y * 32.0f);
        m_posZ = (i32)(p->position.z * 32.0f);

        m_yaw   = p->yaw;
        m_pitch = p->pitch;

        m_invisible = p->isInvisible();
        m_sex       = p->sex;
        m_teamId    = p->getTeamId();
        m_teamName  = p->getTeamName();

        m_platformUserId = p->getPlatformUserId();
        m_defaultIdle    = p->defaultIdle;

        m_isSpYaw        = p->spYaw;
        m_SpYawRadian    = p->spYawRadian;

        m_isNamePerspective = p->namePerspective;
    }
_SERIALIZE_MEMBER(i32, m_entityID)
_SERIALIZE_MEMBER(String, m_name)
_SERIALIZE_MEMBER(String, m_showName)
_SERIALIZE_MEMBER(i32, m_posX)
_SERIALIZE_MEMBER(i32, m_posY)
_SERIALIZE_MEMBER(i32, m_posZ)
_SERIALIZE_MEMBER(real32, m_yaw)
_SERIALIZE_MEMBER(real32, m_pitch)
_SERIALIZE_MEMBER(bool8, m_invisible)
_SERIALIZE_MEMBER(i32, m_sex)
_SERIALIZE_MEMBER(i32, m_teamId)
_SERIALIZE_MEMBER(String, m_teamName)
_SERIALIZE_MEMBER(ui64, m_platformUserId)
_SERIALIZE_MEMBER(i32, m_defaultIdle)
_SERIALIZE_MEMBER(bool8, m_isSpYaw)
_SERIALIZE_MEMBER(real32, m_SpYawRadian)
_SERIALIZE_MEMBER(bool8, m_isNamePerspective)
_END_PACKET

// S2CPacketChestInventory
_BEGIN_PACKET_S2C(S2CPacketType::ChestInventory, DataPacket::emNormal, S2CPacketChestInventory)
_SERIALIZE_MEMBER(i32, entityId)
_SERIALIZE_MEMBER(i16, blockPosX)
_SERIALIZE_MEMBER(i16, blockPosY)
_SERIALIZE_MEMBER(i16, blockPosZ)
_SERIALIZE_MEMBER(i32, face)
_SERIALIZE_MEMBER(S2CPACKET_DETAIL::Vector3, hitPos)
_SERIALIZE_MEMBER(std::vector<NETWORK_DEFINE::ItemStackInfo>, chestInventory)
_END_PACKET

//S2CPacketSyncEntityHealth
_BEGIN_PACKET_S2C(S2CPacketType::SyncEntityHealth, DataPacket::emNormal, S2CPacketSyncEntityHealth)
_SERIALIZE_MEMBER(i32, entityId)
_SERIALIZE_MEMBER(float, health)
_SERIALIZE_MEMBER(float, maxHealth)
_END_PACKET

//S2CPacketEntityHurtTime
_BEGIN_PACKET_S2C(S2CPacketType::EntityHurtTime, DataPacket::emNormal, S2CPacketEntityHurtTime)
_SERIALIZE_MEMBER(i32, entityId)
_SERIALIZE_MEMBER(float, time)
_END_PACKET

#endif




