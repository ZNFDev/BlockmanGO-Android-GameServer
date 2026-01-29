#include "ChestGUI.h"
#include "Server.h"
#include "Entity/Entity.h"
#include "Log/Logger.h"
#include <algorithm>

ChestGUI::ChestGUI() {
}

ChestGUI::~ChestGUI() {
    registeredChests.clear();
}

void ChestGUI::onEnable() {
LogInfo("[ChestGUI] ==================================================");
LogInfo("[ChestGUI] ## ChestGUI Plugin ##");
LogInfo("[ChestGUI] Status -> RUNNING!");
LogInfo("[ChestGUI] Author -> ZNFDev");
LogInfo("[ChestGUI] ==================================================");
}

void ChestGUI::onDisable() {
    registeredChests.clear();
}

void ChestGUI::onTick() {
}

String ChestGUI::getName() {
    return "ChestGUI";
}

String ChestGUI::getDescription() {
    return "A plugin for creating custom chest GUI interfaces";
}

String ChestGUI::getAuthor() {
    return "ZNFDev";
}

void ChestGUI::registerChest(int x, int y, int z, 
                            const std::vector<ChestGUIItem>& items,
                            std::function<void(int slot, ChestGUIItem& item)> onClick) {
    auto* existing = findChestByPosition(x, y, z);
    if (existing) {
        existing->items = items;
        existing->onItemClick = onClick;
        return;
    }
    
    ChestGUIInfo info;
    info.x = x;
    info.y = y;
    info.z = z;
    info.isOpened = false;
    info.items = items;
    info.onItemClick = onClick;
    
    registeredChests.push_back(info);
}

void ChestGUI::unregisterChest(int x, int y, int z) {
    registeredChests.erase(
        std::remove_if(registeredChests.begin(), registeredChests.end(),
            [x, y, z](const ChestGUIInfo& chest) {
                return chest.x == x && chest.y == y && chest.z == z;
            }),
        registeredChests.end()
    );
}

ChestGUIInfo* ChestGUI::findChestByPosition(int x, int y, int z) {
    for (auto& chest : registeredChests) {
        if (chest.x == x && chest.y == y && chest.z == z) {
            return &chest;
        }
    }
    return nullptr;
}

NETWORK_DEFINE::ItemStackInfo ChestGUI::makeItemStack(const ChestGUIItem& item) {
    NETWORK_DEFINE::ItemStackInfo stackInfo;
    stackInfo.valid = true;
    stackInfo.id = item.itemId;
    stackInfo.size = item.count;
    stackInfo.damage = item.damage;
    stackInfo.curClipBullet = 0;
    stackInfo.totalBullet = 0;
    stackInfo.index = item.slot;
    stackInfo.maxDamage = 0;
    stackInfo.needAdjustStackIndex = false;
    return stackInfo;
}

bool ChestGUI::onOpenContainer(std::shared_ptr<ClientPeer>& clientPeer, 
                               int x, int y, int z, int face, float hitPos) {
    auto* chestInfo = findChestByPosition(x, y, z);
    if (!chestInfo) {return false;}
    
    chestInfo->isOpened = true;
    auto chestPkt = std::make_shared<S2CPacketChestInventory>();
    chestPkt->entityId = -1;
    chestPkt->blockPosX = x;
    chestPkt->blockPosY = y;
    chestPkt->blockPosZ = z;
    chestPkt->face = face;
    chestPkt->hitPos = {0,0,0};
    
    std::vector<NETWORK_DEFINE::ItemStackInfo> networkItems;
    for (const auto& item : chestInfo->items) {
        networkItems.push_back(makeItemStack(item));
    }
    chestPkt->chestInventory = networkItems;
    
    Server::Instance()->getNetwork()->sendPacket(chestPkt, clientPeer->getRakssid(), true);
    
    return true;
}

bool ChestGUI::onExchangeItem(std::shared_ptr<ClientPeer>& clientPeer,
                             int x, int y, int z,
                             int index, bool isPlayerInventoryToChest) {
    auto* chestInfo = findChestByPosition(x, y, z);
    if (!chestInfo) {return false;}
    
    ChestGUIItem* clickedItem = nullptr;
    for (auto& item : chestInfo->items) {
        if (isPlayerInventoryToChest == false && item.slot == index) {
            clickedItem = &item;
            break;
        }
    }
    
    if (clickedItem && chestInfo->onItemClick) {
    chestInfo->onItemClick(index, *clickedItem);
    }
    
    return true;
}

void ChestGUI::updateChestItems(int x, int y, int z, const std::vector<ChestGUIItem>& newItems) {
    auto* chestInfo = findChestByPosition(x, y, z);
    if (chestInfo) {
        chestInfo->items = newItems;
    }
}

void ChestGUI::closeChest(int x, int y, int z) {
    auto* chestInfo = findChestByPosition(x, y, z);
    if (chestInfo) {
        chestInfo->isOpened = false;
        chestInfo->player = nullptr;
    }
}