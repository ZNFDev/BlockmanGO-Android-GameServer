#include "ServerNetworkCore.h"

ServerNetworkCore::ServerNetworkCore(const char* ip, ui16 port)
{
    m_raknet = std::make_shared<RaknetInstance>(ip, port);
}

ServerNetworkCore::~ServerNetworkCore()
{
    m_raknet.reset();
}

void ServerNetworkCore::host(ui32 maxSession)
{
    m_raknet->listen(maxSession);
}

void ServerNetworkCore::connTick()
{
    m_raknet->tick();
}

std::shared_ptr<RaknetInstance> ServerNetworkCore::getRaknetInstance()
{
    return m_raknet;
}

void ServerNetworkCore::closeSession(ui64 sid)
{
    m_raknet->disconnect(sid);
}