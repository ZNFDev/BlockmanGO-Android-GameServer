#include "TypeDef.h"
#include "Server.h"
#include "Core.h"
#include <iostream>
#include <unistd.h>
#include <chrono>
#include "Network/protocol/C2SPackets.h"
#include "Network/protocol/S2CPackets.h"
#include "Network/protocol/PacketDefine.h"
#include "Network/protocol/AutoRegisterPacketC2S.h"
#include "World/World.h"
#include "Api/PluginManager.h"
#include "Api/ChestGUI/ChestGUI.h"
#include "Enums/ItemID.h"
#include "Enums/BlockID.h"
#include "Api/Command/GameCommandManager.h"
#include "Api/Command/Commands/HelpCommand.h"
#include "Api/Command/Commands/PluginsCommand.h"
#include "Api/Command/Commands/TeleportCommand.h"


static ui32 getTimestampMs()
{
    using namespace std::chrono;
    return (ui32)duration_cast<milliseconds>(
        steady_clock::now().time_since_epoch()
    ).count();
}
Server::Server(ServerConfig* cfg/*const char* ip, ui16 port*/)
{
    m_cfg = cfg;
    m_network = std::make_shared<ServerNetwork>(cfg->ip.c_str(), cfg->port);
    m_entityTracker = std::make_shared<EntityTracker>();
    m_world = std::make_shared<World>(3315535095586843436LL);
    
    auto chestGUI = std::make_shared<ChestGUI>();
    PluginManager::Instance()->registerPlugin(chestGUI);
    std::vector<ChestGUIItem> shopItems = {
        ChestGUIItem(ItemID::DIAMOND, 5, 0),
        ChestGUIItem(ItemID::INGOT_IRON, 32, 1),
        ChestGUIItem(BlockID::WOOD, 16, 2),
        ChestGUIItem(ItemID::SWORD_DIAMOND, 1, 3)
    };
    chestGUI->registerChest(380, 63, 135, shopItems, 
        [](int slot, ChestGUIItem& item) {
            String msg = "slot number -> " + slot;
            auto sender = Server::Instance()->getNetwork()->getSender();
            sender->sendChat(std::make_shared<ChatComponentString>(0, msg, "ServerEngine"));
        }
    );
    
    auto cmdMgr = GameCommandManager::Instance();
    
    cmdMgr->registerCommand(std::make_shared<HelpCommand>());
    cmdMgr->registerCommand(std::make_shared<PluginsCommand>());
    cmdMgr->registerCommand(std::make_shared<TeleportCommand>());
}

bool Server::start()
{
    LogInfo("Starting server...");
    m_network->host(20);
    LogInfo("Server started at 0.0.0.0:19130");
    return true;
    /*//std::cout << "Starting niggerish server...\n";
    LogInfo("Starting niggerish server...");

    AutoRegisterC2S c2s;
    c2s.autoRegister<C2SPacketType::ProtocolEnd>();

    m_raknet.recv([this](std::shared_ptr<DataPacket> pk) {
        ui16 pid = pk->pid();
        ui64 sid = pk->getSender();

        LogDebug("recv yumiiii pussy type=%u from %llu\n",
               pid,
               (unsigned long long)sid);

        // packet id based test responses :moyaying:


        // pid 1 → CheckCSVersionResult (pid 10039)
        if (pid == 1) {
            auto res = std::make_shared<S2CPacketCheckCSVersionResult>();
            res->m_success = true;
            res->m_serverVersion = 10051; // client doesn't checks if success is true which is what we want
            res->encode();

            m_raknet.send(res, sid);
            return;
        }

        // pid 2 → LoginResult
        if (pid == 2) {
        
            // GameInfo (must return else the game will not load
            auto gi = std::make_shared<S2CPacketGameInfo>();
            gi->m_playerRuntimeId = 1;
        
            gi->spawnPos = { 318, 62, 294 };
            gi->recipes.clear();
            gi->isTimeStopped = true;
            gi->sex = 0;
            gi->m_gameType = "g1014";
            gi->m_defaultIdle = 0;
        
            gi->m_coinMapping.clear();
        
            gi->encode();
            m_raknet.send(gi, sid);
        
            // LoginResult
            auto login = std::make_shared<S2CPacketLoginResult>();
            login->m_resultCode = 0; // success
        
            login->encode();
            m_raknet.send(login, sid);
        
            return;
        }

        // pid 29 → ping
        if (pid == 29) {
            auto ping = std::make_shared<S2CPacketPing>();
            ping->m_sendTime = getTimestampMs();
            ping->encode();
        
            m_raknet.send(ping, sid);
            return;
        }
    });

    return m_raknet.listen(20);*/
}

void Server::tick()
{
    m_network->logicTick();
    m_world->tick();
    PluginManager::Instance()->tickAll();
}