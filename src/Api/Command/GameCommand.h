#pragma once
#include "TypeDef.h"
#include <memory>
#include <vector>

class ClientPeer;

using StringArray = std::vector<String>;

enum class CommandPermission {
    EVERYONE = 0,
    MODERATOR = 1,
    ADMIN = 2,
    OWNER = 3
};

struct CommandResult {
    bool success;
    String message;
    
    CommandResult(bool s = true, const String& msg = "") 
        : success(s), message(msg) {}
    
    static CommandResult Success(const String& msg = "") {
        return CommandResult(true, msg);
    }
    
    static CommandResult Fail(const String& msg) {
        return CommandResult(false, msg);
    }
};

class GameCommand {
protected:
    String name;
    String description;
    String usage;
    CommandPermission permission;
    std::vector<String> aliases;
    
public:
    GameCommand(const String& cmdName, const String& desc, const String& use, 
                CommandPermission perm = CommandPermission::EVERYONE)
        : name(cmdName), description(desc), usage(use), permission(perm) {}
    
    virtual ~GameCommand() = default;
    
    virtual CommandResult execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                 StringArray& argsArr) = 0;
    
    String getName() const { return name; }
    String getDescription() const { return description; }
    String getUsage() const { return usage; }
    CommandPermission getPermission() const { return permission; }
    std::vector<String> getAliases() const { return aliases; }
    
    void addAlias(const String& alias) {
        aliases.push_back(alias);
    }
    
    virtual bool hasPermission(std::shared_ptr<ClientPeer>& clientPeer);
};