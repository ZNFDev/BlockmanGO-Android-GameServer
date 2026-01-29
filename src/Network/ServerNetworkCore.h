#pragma once
#include <memory>
#include "TypeDef.h"
#include "Network/RaknetInstance.h"

class ServerNetworkCore {
public:
    ServerNetworkCore(const char* ip, ui16 port);
    ~ServerNetworkCore();

    void host(ui32 maxSession);
    void connTick();

    std::shared_ptr<RaknetInstance> getRaknetInstance();
    void closeSession(ui64 sid);

private:
    std::shared_ptr<RaknetInstance> m_raknet;
};