#include "PluginManager.h"
#include <algorithm>

PluginManager* PluginManager::instance = nullptr;

PluginManager::PluginManager() {
}

PluginManager::~PluginManager() {
    disableAll();
    plugins.clear();
    pluginMap.clear();
}

PluginManager* PluginManager::Instance() {
    if (!instance) {
        instance = new PluginManager();
    }
    return instance;
}

void PluginManager::Destroy() {
    if (instance) {
        delete instance;
        instance = nullptr;
    }
}

void PluginManager::registerPlugin(std::shared_ptr<Plugin> plugin) {
    if (!plugin) {
        return;
    }
    
    String name = plugin->getName();
    
    if (hasPlugin(name)) {
        return;
    }
    
    plugins.push_back(plugin);
    pluginMap[name] = plugin;
    
    plugin->onEnable();
}

void PluginManager::unregisterPlugin(const String& name) {
    auto it = pluginMap.find(name);
    if (it != pluginMap.end()) {
        it->second->onDisable();
        
        plugins.erase(
            std::remove(plugins.begin(), plugins.end(), it->second),
            plugins.end()
        );
        // forcefully sex with the plugin :moyaying:
        pluginMap.erase(it);
    }
}

std::shared_ptr<Plugin> PluginManager::getPlugin(const String& name) {
    auto it = pluginMap.find(name);
    if (it != pluginMap.end()) {
        return it->second;
    }
    return nullptr;
}

void PluginManager::enableAll() {
    for (auto& plugin : plugins) {
        plugin->onEnable();
    }
}

void PluginManager::disableAll() {
    for (auto& plugin : plugins) {
        plugin->onDisable();
    }
}

void PluginManager::tickAll() {
    for (auto& plugin : plugins) {
        plugin->onTick();
    }
}

bool PluginManager::hasPlugin(const String& name) {
    return pluginMap.find(name) != pluginMap.end();
}

std::vector<std::shared_ptr<Plugin>> PluginManager::getAllPlugins() {
    return plugins;
}

size_t PluginManager::getPluginCount() {
    return plugins.size();
}