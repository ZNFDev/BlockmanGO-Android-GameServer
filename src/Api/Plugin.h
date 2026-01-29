#pragma once
#include "TypeDef.h"

class Plugin {
public:
    virtual ~Plugin() = default;
    
    virtual void onEnable() = 0;
    virtual void onDisable() = 0;
    virtual void onTick() = 0;
    virtual String getName() = 0;
    virtual String getDescription() = 0;
    virtual String getAuthor() = 0;
};