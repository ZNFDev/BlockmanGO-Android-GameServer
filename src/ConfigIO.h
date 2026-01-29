#pragma once
#include "ServerConfig.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

inline void SaveConfig(const ServerConfig& cfg, const char* path)
{
    json j;
    j["ip"] = cfg.ip;
    j["port"] = cfg.port;
    j["maxPlayers"] = cfg.maxPlayers;
    j["onlineMode"] = cfg.onlineMode;
    j["mapFolder"] = cfg.mapFolder;
    j["spawnPosX"] = cfg.spawnPosX;
    j["spawnPosY"] = cfg.spawnPosY;
    j["spawnPosZ"] = cfg.spawnPosZ;

    std::ofstream out(path);
    out << j.dump(4);
}

inline bool LoadConfig(ServerConfig& cfg, const char* path)
{
    std::ifstream in(path);
    if (!in.is_open())
        return false;

    json j;
    in >> j;

    cfg.ip = j.value("ip", cfg.ip);
    cfg.port = j.value("port", cfg.port);
    cfg.maxPlayers = j.value("maxPlayers", cfg.maxPlayers);
    cfg.onlineMode = j.value("onlineMode", cfg.onlineMode);
    cfg.mapFolder = j.value("mapFolder", cfg.mapFolder);
    cfg.spawnPosX = j.value("spawnPosX", cfg.spawnPosX);
    cfg.spawnPosY = j.value("spawnPosY", cfg.spawnPosY);
    cfg.spawnPosZ = j.value("spawnPosZ", cfg.spawnPosZ);

    return true;
}