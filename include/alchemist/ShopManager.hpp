#pragma once

#include "alchemist/Inventory.hpp"
#include "alchemist/ItemRepository.hpp"
#include "alchemist/types.hpp"

#include <vector>

namespace alchemist
{

    class ShopManager
    {
    public:
        // 刷新
        void refresh(const ItemRepository &repository, int day, int reputation);
        // 当前offers
        const std::vector<ShopOffer> &offers() const;
        // 购买药材
        bool buy(int itemId, int quantity, Inventory &inventory);

    private:
        // 查找offer
        ShopOffer *findOffer(int itemId);

        std::vector<ShopOffer> offers_;
    };

} // namespace alchemist
