#pragma once
#include <vector>
#include <memory>
#include <RakNetTypes.h>

class DataPacket;

struct Session {
    RakNet::SystemAddress addr;
    bool disconnected = false;
    std::vector<std::shared_ptr<DataPacket>> sendQueue;
};