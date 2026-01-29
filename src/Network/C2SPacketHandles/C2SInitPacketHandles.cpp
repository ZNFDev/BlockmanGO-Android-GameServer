#include "C2SInitPacketHandles.h"
#include "Network/ClientPeer.h"
#include "Network/ServerNetwork.h"
#include "Core.h"
#include "Network/protocol/S2CPackets.h"
#include "Server.h"
#include "Entity/Entity.h"
#include "World/World.h"

#define I64FMT "%lld"
#define U64FMT "%llu"

void C2SInitPacketHandles::handlePacket(std::shared_ptr<ClientPeer>& clientPeer, std::shared_ptr<C2SPacketLogin>& packet)
{
	if (!clientPeer) {
		LogError("C2SPacketLogin clientPeer is nullptr, platform uid " U64FMT ", name %s",
			packet->m_platformUserId, packet->m_gameToken.c_str());

		return;
	}

	// handle the situation that receive login packet twice
	// don't know why receive login packet twice yet
	if (clientPeer->hasLogon() && clientPeer->getPlatformUserId() == packet->m_platformUserId) {
		LogError("C2SPacketLogin , recv same login packet twice, session id " U64FMT ", platform uid " U64FMT ", name %s",
			 clientPeer->getRakssid(), packet->m_platformUserId, packet->m_gameToken.c_str());

		return;
	}

	{
	    EntityPlayerMP *pPlayer = new EntityPlayerMP(packet->m_gameToken.c_str(),clientPeer->getPlatformUserId(),clientPeer->getRakssid()/*pworld, packet->m_playerName, spawnPos*/);
	    auto cfg = Server::Instance()->m_cfg;
	    auto world = Server::Instance()->getWorld();
	    pPlayer->position.set(cfg->spawnPosX, cfg->spawnPosY, cfg->spawnPosZ);
	    //pPlayer->setRaknetId(clientPeer->getRakssid());
	    pPlayer->world = world;
	    world->addEntity(pPlayer);
	    world->updatePlayerChunks(pPlayer);
	    clientPeer->setEntityPlayer(pPlayer);
	    if (pPlayer->firstSpawn)
        {
            pPlayer->clearLoadedChunks();
            pPlayer->firstSpawn = false;
        }
	    Server::Instance()->getEntityTracker()->trackEntity(pPlayer);
	    auto sender = Server::Instance()->getNetwork()->getSender();
	    sender->sendGameInfo(clientPeer->getRakssid(), pPlayer->entityId, { cfg->spawnPosX, cfg->spawnPosY, cfg->spawnPosZ },
			false, 0, "g1014", 0);
		sender->sendLoginResult(clientPeer->getRakssid(),0);
	    /*auto gi = std::make_shared<S2CPacketGameInfo>();
        gi->m_playerRuntimeId = 1;
    
        gi->spawnPos = { 318, 62, 294 };
        gi->recipes.clear();
        gi->isTimeStopped = true;
        gi->sex = 0;
        gi->m_gameType = "g1014";
        gi->m_defaultIdle = 0;
    
        gi->m_coinMapping.clear();
    
        //gi->encode();
        ServerNetwork::Instance()->sendPacket(gi, clientPeer->getRakssid(), true);
    
        // LoginResult (AFTER)
        auto login = std::make_shared<S2CPacketLoginResult>();
        login->m_resultCode = 0; // success*/
    
        //login->encode();
		LogInfo("C2SPacketLogin token correct, session id " U64FMT ", platform uid " U64FMT ", name %s",
			clientPeer->getRakssid(), packet->m_platformUserId, packet->m_gameToken.c_str());
		clientPeer->setPlatformUserId(packet->m_platformUserId);
		clientPeer->setShowName(packet->m_gameToken);
		clientPeer->setName(packet->m_gameToken);
		LogInfo("C2SPacketLogin begin lua event, session id " U64FMT ", platform uid " U64FMT ", name %s, entityId %d",
			clientPeer->getRakssid(), packet->m_platformUserId, packet->m_gameToken.c_str(), 1);
		clientPeer->login();
		//ServerNetwork::Instance()->sendPacket(login, clientPeer->getRakssid(), true);
		LogInfo("C2SPacketLogin end lua event, session id " U64FMT ", platform uid " U64FMT ", name %s, entityId %d",
			clientPeer->getRakssid(), packet->m_platformUserId, packet->m_gameToken.c_str(), 1);
		
		auto gs = std::make_shared<S2CPacketGameStatus>();
        gs->m_status = 1;
		ServerNetwork::Instance()->sendPacket(gs, clientPeer->getRakssid(), true);
		auto af = std::make_shared<S2CPacketSetAllowFlying>();
        af->allowFlying = 1;
        ServerNetwork::Instance()->sendPacket(af, clientPeer->getRakssid(), true);
	}
}


void C2SInitPacketHandles::handlePacket(std::shared_ptr<ClientPeer>&  clientPeer,
	std::shared_ptr<C2SPacketCheckCSVersion>& packet)
{
	if (!clientPeer)
	{
		LogError("C2SPacketCheckCSVersion clientPeer is nullptr, return");
		return;
	}

	int curVersion = 10039;
	bool bIsSameVersion = true;//packet->m_version == curVersion;
	auto resultPacket = std::make_shared<S2CPacketCheckCSVersionResult>();
	resultPacket->m_success = bIsSameVersion;
	resultPacket->m_serverVersion = curVersion;
	ServerNetwork::Instance()->sendPacket(resultPacket, clientPeer->getRakssid(), true);
}
