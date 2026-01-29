#include "TeleportCommand.h"
#include "Network/ClientPeer.h"
#include "Entity/Entity.h"
#include <sstream>

TeleportCommand::TeleportCommand() 
    : GameCommand("tp", "Teleport to coordinates", "/tp <x> <y> <z>", 
                 CommandPermission::MODERATOR) {
    addAlias("teleport");
}

CommandResult TeleportCommand::execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                       StringArray& argsArr) {
    if (argsArr.size() < 3) {
        return CommandResult::Fail("Usage >" + usage);
    }
    
    try {
        float x = std::stof(argsArr[0]);
        float y = std::stof(argsArr[1]);
        float z = std::stof(argsArr[2]);
        
        // TODO: Implement actual and sexual teleport systumm
        
        std::ostringstream oss;
        oss << "Teleported to " << x << ", " << y << ", " << z;
        return CommandResult::Success(oss.str());
        
    } catch (const std::exception& e) {
        return CommandResult::Fail("Invalid coordinates");
    }
}