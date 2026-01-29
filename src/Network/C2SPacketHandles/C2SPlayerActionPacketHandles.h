/********************************************************************
filename: 	C2SPlayerActionPacketHandles
file path:	H:\sandboxol\client\blockmango-client\dev\server\src\Network\C2SPacketHandles\C2SPlayerActionPacketHandles.h

version:	1
author:		qutianxiang
company:    sandboxol
date:		2017/07/25
*********************************************************************/
#ifndef __PLAYERACTIONPACKETHANDLES_H__
#define __PLAYERACTIONPACKETHANDLES_H__
#include <memory>
#include "Network/protocol/C2SPackets.h"
#include "Network/protocol/S2CPackets.h"

class ClientPeer;
class C2SPlayerActionPacketHandles
{
public:
    static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketAnimate> & packet);
    static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketAttack> & packet);
    static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketPlayerMovement>& packet);
	static void handlePacket(std::shared_ptr<ClientPeer>& clientPeer, std::shared_ptr<C2SPacketPing>& packet);
	static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketChatString> &packet);
	static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketLogout> &packet);
	static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketActivateBlock> &packet);
	static void handlePacket(std::shared_ptr<ClientPeer>&  clientPeer, std::shared_ptr<C2SPacketExchangeItemStack> &packet);
};
#endif
