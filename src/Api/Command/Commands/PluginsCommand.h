#pragma once
#include "Api/Command/GameCommand.h"

class PluginsCommand : public GameCommand {
public:
    PluginsCommand();
    virtual CommandResult execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                 StringArray& argsArr) override;
};