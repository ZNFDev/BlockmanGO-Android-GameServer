#pragma once
#include "Api/Plugin.h"
#include "Network/NetworkDefine.h"
#include "Network/protocol/S2CPackets.h"
#include <vector>
#include <memory>
#include <functional>
#include "Enums/ItemID.h"
#include "Enums/BlockID.h"

class Entity;
class ClientPeer;

struct ChestGUIItem {
    int itemId;
    int count;
    int slot;
    int damage;

    ChestGUIItem(BlockID id, int cnt, int slotIdx, int dmg = 0)
        : itemId(static_cast<int>(id)), count(cnt), slot(slotIdx), damage(dmg) {}

    ChestGUIItem(ItemID id, int cnt, int slotIdx, int dmg = 0)
        : itemId(static_cast<int>(id)), count(cnt), slot(slotIdx), damage(dmg) {}

    ChestGUIItem(int id, int cnt, int slotIdx, int dmg = 0)
        : itemId(id), count(cnt), slot(slotIdx), damage(dmg) {}
};

struct ChestGUIInfo {
    int x;
    int y;
    int z;
    bool isOpened;
    std::shared_ptr<Entity> player;
    std::vector<ChestGUIItem> items;
    std::function<void(int slot, ChestGUIItem& item)> onItemClick;
    
    ChestGUIInfo() : x(0), y(0), z(0), isOpened(false), player(nullptr) {}
};

class ChestGUI : public Plugin {
private:
    std::vector<ChestGUIInfo> registeredChests;
    
    NETWORK_DEFINE::ItemStackInfo makeItemStack(const ChestGUIItem& item);
    ChestGUIInfo* findChestByPosition(int x, int y, int z);
    
public:
    ChestGUI();
    virtual ~ChestGUI();
    
    virtual void onEnable() override;
    virtual void onDisable() override;
    virtual void onTick() override;
    virtual String getName() override;
    virtual String getDescription() override;
    virtual String getAuthor() override;
    
    void registerChest(int x, int y, int z, 
                      const std::vector<ChestGUIItem>& items,
                      std::function<void(int slot, ChestGUIItem& item)> onClick = nullptr);
    
    void unregisterChest(int x, int y, int z);
    
    bool onOpenContainer(std::shared_ptr<ClientPeer>& clientPeer, int x, int y, int z, int face, float hitPos);
    bool onExchangeItem(std::shared_ptr<ClientPeer>& clientPeer, int x, int y, int z, 
                       int index, bool isPlayerInventoryToChest);
    
    void updateChestItems(int x, int y, int z, const std::vector<ChestGUIItem>& newItems);
    void closeChest(int x, int y, int z);
};