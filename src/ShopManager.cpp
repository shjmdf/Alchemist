#include "alchemist/ShopManager.hpp"

#include <algorithm>
#include <random>
/*
 * 商店系统
 * 每天刷新，提供材料购买
 */
namespace alchemist
{

    void ShopManager::refresh(const ItemRepository &repository, int day, int reputation)
    {
        offers_.clear();
        // 随机数
        std::mt19937 rng(static_cast<unsigned>(day * 7919 + reputation * 97 + 11));
        std::uniform_int_distribution<int> roll(1, 100);
        std::uniform_int_distribution<int> priceNoise(-2, 5);

        for (const Item &item : repository.all())
        {
            const int chance = std::max(20, 95 - item.rarity * 13 + reputation / 3);
            if (roll(rng) > chance)
            {
                continue;
            }

            const int stockBase = std::max(1, 5 - item.rarity);
            const int stock = stockBase + (roll(rng) % 3);
            const int price = std::max(1, item.basePrice + item.rarity * 3 + priceNoise(rng));
            offers_.push_back({item.id, price, stock});
        }
        // 确保至少有一些常见材料
        if (offers_.empty())
        {
            for (const Item &item : repository.all())
            {
                if (item.rarity <= 1)
                {
                    offers_.push_back({item.id, item.basePrice, 3});
                }
            }
        }
    }
    // 当前offers
    const std::vector<ShopOffer> &ShopManager::offers() const
    {
        return offers_;
    }

    bool ShopManager::buy(int itemId, int quantity, Inventory &inventory)
    {
        if (quantity <= 0)
        {
            return false;
        }

        ShopOffer *offer = findOffer(itemId);
        if (offer == nullptr || offer->stock < quantity)
        {
            return false;
        }

        const int totalPrice = offer->price * quantity;
        if (!inventory.spendGold(totalPrice))
        {
            return false;
        }

        offer->stock -= quantity;
        inventory.addItem(itemId, quantity);
        return true;
    }
    // 查找offer
    ShopOffer *ShopManager::findOffer(int itemId)
    {
        for (ShopOffer &offer : offers_)
        {
            if (offer.itemId == itemId)
            {
                return &offer;
            }
        }
        return nullptr;
    }

} // namespace alchemist
