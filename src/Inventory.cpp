#include "alchemist/Inventory.hpp"

#include <algorithm>
/*
 * 背包系统
 * 当前的金币和材料数量
 */
namespace alchemist
{

    Inventory::Inventory(int startingGold)
        : gold_(startingGold)
    {
    }

    int Inventory::gold() const
    {
        return gold_;
    }

    void Inventory::addGold(int amount)
    {
        gold_ += amount;
        if (gold_ < 0)
        {
            gold_ = 0;
        }
    }

    bool Inventory::spendGold(int amount)
    {
        if (amount < 0 || gold_ < amount)
        {
            return false;
        }
        gold_ -= amount;
        return true;
    }

    int Inventory::count(int itemId) const
    {
        const auto it = itemCounts_.find(itemId);
        if (it == itemCounts_.end())
        {
            return 0;
        }
        return it->second;
    }

    void Inventory::addItem(int itemId, int count)
    {
        if (count <= 0)
        {
            return;
        }
        itemCounts_[itemId] += count;
    }

    bool Inventory::consume(int itemId, int count)
    {
        if (count <= 0 || this->count(itemId) < count)
        {
            return false;
        }

        itemCounts_[itemId] -= count;
        if (itemCounts_[itemId] <= 0)
        {
            itemCounts_.erase(itemId);
        }
        return true;
    }
    // 返回当前所有物品的id和数量
    std::vector<InventoryStack> Inventory::stacks() const
    {
        std::vector<InventoryStack> result;
        result.reserve(itemCounts_.size());
        for (const auto &entry : itemCounts_)
        {
            result.push_back({entry.first, entry.second});
        }
        std::sort(result.begin(), result.end(), [](const InventoryStack &lhs, const InventoryStack &rhs)
                  { return lhs.itemId < rhs.itemId; });
        return result;
    }

} // namespace alchemist
