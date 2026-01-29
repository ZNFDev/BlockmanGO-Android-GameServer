#pragma once
#include "Api/Command/GameCommand.h"

class TeleportCommand : public GameCommand {
public:
    TeleportCommand();
    virtual CommandResult execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                 StringArray& argsArr) override;
};