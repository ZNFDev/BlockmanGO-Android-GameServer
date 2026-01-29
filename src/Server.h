#pragma once
#include "Entity/EntityTracker.h"
#include "Network/ServerNetwork.h"
#include "Object/Singleton.h"
#include "ServerConfig.h"

class World;
class Server : public Singleton<Server>
{
public:
    Server(ServerConfig* cfg/*const char* ip, ui16 port*/);

    bool start();
    void tick();
    std::shared_ptr<ServerNetwork> getNetwork() { return m_network; }
    std::shared_ptr<EntityTracker> getEntityTracker() { return m_entityTracker; }
    ServerConfig* m_cfg;
    World* getWorld() { return m_world.get(); }

private:
    std::shared_ptr<ServerNetwork> m_network;
    std::shared_ptr<EntityTracker> m_entityTracker;
    std::shared_ptr<World> m_world;
};