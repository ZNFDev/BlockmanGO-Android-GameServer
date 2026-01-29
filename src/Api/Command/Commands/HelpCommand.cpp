#include "HelpCommand.h"
#include "Api/Command/GameCommandManager.h"
#include "Network/ClientPeer.h"

HelpCommand::HelpCommand() 
    : GameCommand("help", "Shows list of available commands", "/help [command]", 
                 CommandPermission::EVERYONE) {
    addAlias("?");
}

CommandResult HelpCommand::execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                   StringArray& argsArr) {
    if (argsArr.empty()) {

        String list = GameCommandManager::Instance()->getCommandList(clientPeer);
        return CommandResult::Success(list);
    } else {
        String cmdName = argsArr[0];
        auto command = GameCommandManager::Instance()->getCommand(cmdName);
        
        if (!command) {
            return CommandResult::Fail("Unknown command -> " + cmdName);
        }
        
        String help = "Command -> " + command->getName() + "\n";
        help += "Description -> " + command->getDescription() + "\n";
        help += "Usage -> " + command->getUsage();
        
        return CommandResult::Success(help);
    }
}