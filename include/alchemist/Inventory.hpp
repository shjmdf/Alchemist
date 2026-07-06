#pragma once

#include <unordered_map>
#include <vector>
/*
 * 背包系统
 * 当前的金币和材料数量
 */
namespace alchemist
{

    struct InventoryStack
    {
        int itemId = 0;
        int count = 0;
    };

    class Inventory
    {
    public:
        explicit Inventory(int startingGold = 0);

        int gold() const;
        void addGold(int amount);
        bool spendGold(int amount);

        int count(int itemId) const;
        void addItem(int itemId, int count);
        bool consume(int itemId, int count = 1);

        std::vector<InventoryStack> stacks() const;

    private:
        int gold_ = 0;
        std::unordered_map<int, int> itemCounts_;
    };

} // namespace alchemist
