#include "GameCommandManager.h"
#include "Network/ClientPeer.h"
#include "Log/Logger.h"
#include "Server.h"
#include <sstream>
#include <algorithm>

static String toLowerCase(const String& str) {
    String result = str;
    std::transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return result;
}

GameCommandManager* GameCommandManager::instance = nullptr;

GameCommandManager::GameCommandManager() : commandPrefix("/") {
}

GameCommandManager::~GameCommandManager() {
    commands.clear();
    aliases.clear();
}

GameCommandManager* GameCommandManager::Instance() {
    if (!instance) {
        instance = new GameCommandManager();
    }
    return instance;
}

void GameCommandManager::Destroy() {
    if (instance) {
        delete instance;
        instance = nullptr;
    }
}

void GameCommandManager::registerCommand(std::shared_ptr<GameCommand> command) {
    if (!command) {
        return;
    }
    
    String name = toLowerCase(command->getName());
    
    commands[name] = command;
    
    for (const auto& alias : command->getAliases()) {
        aliases[toLowerCase(alias)] = command;
    }
}

void GameCommandManager::unregisterCommand(const String& name) {
    auto it = commands.find(toLowerCase(name));
    if (it != commands.end()) {
        auto command = it->second;
        
        for (const auto& alias : command->getAliases()) {
            aliases.erase(toLowerCase(alias));
        }
        
        commands.erase(it);
    }
}

std::shared_ptr<GameCommand> GameCommandManager::getCommand(const String& name) {
    auto it = commands.find(toLowerCase(name));
    if (it != commands.end()) {
        return it->second;
    }
    
    auto aliasIt = aliases.find(toLowerCase(name));
    if (aliasIt != aliases.end()) {
        return aliasIt->second;
    }
    
    return nullptr;
}

std::vector<std::shared_ptr<GameCommand>> GameCommandManager::getAllCommands() {
    std::vector<std::shared_ptr<GameCommand>> result;
    for (const auto& pair : commands) {
        result.push_back(pair.second);
    }
    return result;
}

bool GameCommandManager::hasCommand(const String& name) {
    return getCommand(name) != nullptr;
}

void GameCommandManager::setCommandPrefix(const String& prefix) {
    commandPrefix = prefix;
}

String GameCommandManager::getCommandPrefix() const {
    return commandPrefix;
}

bool GameCommandManager::parseCommand(const String& input, String& cmdName, StringArray& args) {
    args.clear();
    
    String cleaned = input;
    if (cleaned.find(commandPrefix) == 0) {
        cleaned = cleaned.substr(commandPrefix.length());
    }
    
    cleaned.erase(0, cleaned.find_first_not_of(" \t\n\r"));
    cleaned.erase(cleaned.find_last_not_of(" \t\n\r") + 1);
    
    if (cleaned.empty()) {
        return false;
    }
    
    std::istringstream iss(cleaned);
    iss >> cmdName;
    
    cmdName = toLowerCase(cmdName);
    
    String arg;
    while (iss >> arg) {
        args.push_back(arg);
    }
    
    return !cmdName.empty();
}

void GameCommandManager::sendMessage(std::shared_ptr<ClientPeer>& clientPeer, const String& message) {
String formattedMessage = ColorCodeParser::parseMinecraftColors(message);
LogDebug(formattedMessage.c_str());
    auto notify = std::make_shared<ChatComponentNotification>(
		formattedMessage, 5, ChatComponentNotification::Type(0));
	Server::Instance()->getNetwork()->getSender()->sendNotification(notify);
}

void GameCommandManager::sendErrorMessage(std::shared_ptr<ClientPeer>& clientPeer, const String& message) {
    sendMessage(clientPeer, "§c"/*[Error] " */+ message);
}

void GameCommandManager::sendSuccessMessage(std::shared_ptr<ClientPeer>& clientPeer, const String& message) {
    sendMessage(clientPeer, "§a"/*[Success] " */+ message);
}

bool GameCommandManager::executeCommand(std::shared_ptr<ClientPeer>& clientPeer, 
                                       const String& commandString) {
    String cmdName;
    StringArray args;
    
    if (!parseCommand(commandString, cmdName, args)) {
        sendErrorMessage(clientPeer, "Invalid command format");
        return false;
    }
    
    auto command = getCommand(cmdName);
    if (!command) {
        sendErrorMessage(clientPeer, "Unknown command -> " + cmdName);
        return false;
    }
    
    if (!command->hasPermission(clientPeer)) {
        sendErrorMessage(clientPeer, "You don't have permission to use this command");
        return false;
    }
    
    try {
        CommandResult result = command->execute(clientPeer, args);
        
        if (result.success) {
            if (!result.message.empty()) {
                sendSuccessMessage(clientPeer, result.message);
            }
        } else {
            sendErrorMessage(clientPeer, result.message);
        }
        
        return result.success;
    } catch (const std::exception& e) {
        sendErrorMessage(clientPeer, "Command execution failed -> " + String(e.what()));
        return false;
    }
}

String GameCommandManager::getCommandList(std::shared_ptr<ClientPeer>& clientPeer) {
    std::ostringstream oss;
    oss << "§eAvailable commands ->\n";
    
    for (const auto& pair : commands) {
        auto cmd = pair.second;
        if (cmd->hasPermission(clientPeer)) {
            oss << "§7" << commandPrefix << cmd->getName() << " §f-§7 " << cmd->getDescription() << "\n";
        }
    }
    
    return oss.str();
}