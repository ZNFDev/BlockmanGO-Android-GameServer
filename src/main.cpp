#include "TypeDef.h"
#include "Object/Singleton.h"
#include "Server.h"
#include "ServerConfig.h"
#include "ConfigIO.h"
#include "Log/Logger.h"

#include "json.hpp"
#include <unistd.h>

using json = nlohmann::json;

static void ApplyJson(ServerConfig& cfg, const json& j)
{
    cfg.ip = j.value("ip", cfg.ip);
    cfg.port = j.value("port", cfg.port);
    cfg.maxPlayers = j.value("maxPlayers", cfg.maxPlayers);
    cfg.onlineMode = j.value("onlineMode", cfg.onlineMode);
    cfg.mapFolder = j.value("mapFolder", cfg.mapFolder);
    cfg.spawnPosX = j.value("spawnPosX", cfg.spawnPosX);
    cfg.spawnPosY = j.value("spawnPosY", cfg.spawnPosY);
    cfg.spawnPosZ = j.value("spawnPosZ", cfg.spawnPosZ);
}

int main(int argc, char** argv)
{
    ServerConfig cfg;

    try {
        if (argc >= 2) {
            json j = json::parse(argv[1]);
            ApplyJson(cfg, j);
            LogInfo("Config loaded from argv JSON");
        }
        else {
            if (!LoadConfig(cfg, "config.json")) {
                LogWarn("config.json not found, creating default");

                json def;
                def["ip"] = cfg.ip;
                def["port"] = cfg.port;
                def["maxPlayers"] = cfg.maxPlayers;
                def["mapFolder"] = cfg.mapFolder;

                SaveConfig(cfg, "config.json");
            }

            LogInfo("Config loaded from config.json");
        }
    }
    catch (const std::exception& e) {
        LogError("Failed to load config JSON: %s", e.what());
        return 1;
    }

    LogDebug("IP=%s, Port=%d, Max Players=%d, Map Path=%s, Online Mode=%s",
         cfg.ip.c_str(), cfg.port, cfg.maxPlayers, cfg.mapFolder.c_str(),
         cfg.onlineMode ? "true" : "false");

    Server server(
        &cfg
        /*cfg.ip.c_str(),
        cfg.port*/
    );

    if (!server.start()) {
        LogError("Server failed to start");
        return 1;
    }

    LogInfo("Server started");

    while (true) {
        server.tick();
        usleep(1000 * 5);
    }

    return 0;
}