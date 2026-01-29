#pragma once
#include "Api/Command/GameCommand.h"

class HelpCommand : public GameCommand {
public:
    HelpCommand();
    virtual CommandResult execute(std::shared_ptr<ClientPeer>& clientPeer, 
                                 StringArray& argsArr) override;
};