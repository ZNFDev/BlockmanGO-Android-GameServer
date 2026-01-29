#include "PluginsCommand.h"
#include "Api/Command/GameCommandManager.h"
#include "Api/PluginManager.h"
#include "Network/ClientPeer.h"

PluginsCommand::PluginsCommand() 
    : GameCommand("plugins", "Shows list of all plugins", "/pl", 
                 CommandPermission::EVERYONE) {
    addAlias("pl");
}

CommandResult PluginsCommand::execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                   StringArray& argsArr) {

    if (argsArr.empty()) {
    auto pls = PluginManager::Instance()->getAllPlugins();
    String list = "Plugins: ";
    for (auto plugin : pls) {
        list += "§a" + plugin->getName() + "§r,";
    }
    return CommandResult::Success(list);
    } else {
        String plName = argsArr[0];
        auto pl = PluginManager::Instance()->getPlugin(plName);
        
        if (!pl) {
            return CommandResult::Fail("Unknown plugin -> " + plName);
        }
        
        String msg = "Plugin -> " + pl->getName() + "\n";
        msg += "Description -> " + pl->getDescription() + "\n";
        msg += "Author -> " + pl->getAuthor();
        
        return CommandResult::Success(msg);
    }
}