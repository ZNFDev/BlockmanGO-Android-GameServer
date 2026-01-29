#pragma once
#include "Plugin.h"
#include "TypeDef.h"
#include <vector>
#include <memory>
#include <unordered_map>

class PluginManager {
private:
    static PluginManager* instance;
    std::vector<std::shared_ptr<Plugin>> plugins;
    std::unordered_map<String, std::shared_ptr<Plugin>> pluginMap;
    
    PluginManager();
    
public:
    static PluginManager* Instance();
    static void Destroy();
    
    ~PluginManager();
    
    void registerPlugin(std::shared_ptr<Plugin> plugin);
    void unregisterPlugin(const String& name);
    
    std::shared_ptr<Plugin> getPlugin(const String& name);
    
    template<typename T>
    std::shared_ptr<T> getPlugin(const String& name) {
        auto plugin = getPlugin(name);
        return std::dynamic_pointer_cast<T>(plugin);
    }
    
    void enableAll();
    void disableAll();
    void tickAll();
    
    bool hasPlugin(const String& name);
    std::vector<std::shared_ptr<Plugin>> getAllPlugins();
    size_t getPluginCount();
};