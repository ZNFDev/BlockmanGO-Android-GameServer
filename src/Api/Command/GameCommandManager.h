#pragma once
#include "GameCommand.h"
#include "TypeDef.h"
#include "Api/Utils/ColorCodeParser.h"
#include <memory>
#include <unordered_map>
#include <vector>
class ClientPeer;
class GameCommandManager{
private:
    static GameCommandManager* instance;
    
    std::unordered_map<String, std::shared_ptr<GameCommand>> commands;
    std::unordered_map<String, std::shared_ptr<GameCommand>> aliases;
    String commandPrefix;
    
    GameCommandManager();
    
    bool parseCommand(const String& input, String& cmdName, StringArray& args);
    void sendMessage(std::shared_ptr<ClientPeer>& clientPeer, const String& message);
    void sendErrorMessage(std::shared_ptr<ClientPeer>& clientPeer, const String& message);
    void sendSuccessMessage(std::shared_ptr<ClientPeer>& clientPeer, const String& message);
public:
    static GameCommandManager* Instance();
    static void Destroy();
    
    ~GameCommandManager();
    
    void registerCommand(std::shared_ptr<GameCommand> command);
    void unregisterCommand(const String& name);
    bool executeCommand(std::shared_ptr<ClientPeer>& clientPeer, const String& commandString);
    std::shared_ptr<GameCommand> getCommand(const String& name);
    std::vector<std::shared_ptr<GameCommand>> getAllCommands();
    bool hasCommand(const String& name);
    void setCommandPrefix(const String& prefix);
    String getCommandPrefix() const;
    String getCommandList(std::shared_ptr<ClientPeer>& clientPeer);
};