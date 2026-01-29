#pragma once
#ifndef __NETWORK_DEFINE_H__
#define __NETWORK_DEFINE_H__

#include "TypeDef.h"
#include "Network/protocol/PacketDefine.h"

using namespace LORD;

namespace NETWORK_DEFINE {
	enum PacketPlayerActionType : ui8 {
		START_SNEAK,
		STOP_SNEAK,
		START_PULL_BOW,
		STOP_PULL_BOW,
		START_SPRINTING,
		STOP_SPRINTING,
		START_ON_FIRE,
		STOP_ON_FIRE
	};

	enum C2SPacketUseItemUseType : ui8 {
		ITEM_USE_TYPE_EASTABLE,
		ITEM_USE_TYPE_BUCKET,
		ITEM_USE_TYPE_COMMON,
	};

	enum PacketAnimateType : ui8 {
		ANIMATE_TYPE_ATTACK,
		ANIMATE_TYPE_BASE_ACTION,
		ANIMATE_TYPE_UPPER_ACTION
	};

	enum class PacketLoginResult
	{
		emSucc = 0,
		emErrTokenWrong = 1,
		emErrBeKicked = 2,
		emErrGetUserAttrFail = 3,
		emErrWaitRoleAttrFail = 4
	};
}

namespace C2SPACKET_DETAIL
{
	using Vector3 = std::array<real32, 3>;
	using Vector3i = std::array<i32, 3>;
}

#endif