#pragma once

#include "alchemist/AlchemyMap.hpp"
#include "alchemist/BrewingEngine.hpp"
#include "alchemist/CustomerSystem.hpp"
#include "alchemist/Inventory.hpp"
#include "alchemist/ItemRepository.hpp"
#include "alchemist/OrderManager.hpp"
#include "alchemist/PathPlanner.hpp"
#include "alchemist/ScoringSystem.hpp"
#include "alchemist/ShopManager.hpp"
#include "alchemist/types.hpp"

#include <optional>
// 控制器；流程
namespace alchemist
{
    /*
    startNewDay();          // 新的一天，
    buyItem();              // 买材料
    acceptOrder();          // 接单
    rejectOrder();          // 拒单
    previewItemPath();      // 预览材料路径
    applyItemToPotion();    // 投入材料
    addWater();             // 加水
    stirStep();             // 搅拌一步
    stirAll();              // 一次搅拌完整路径
    dissolve();             // 溶解回退
    settlePotion();         // 凝结结算
    */
    class GameController
    {
    public:
        GameController();

        int day() const;
        int reputation() const;

        const ItemRepository &itemRepository() const;
        const Inventory &inventory() const;
        const ShopManager &shop() const;
        const OrderManager &orders() const;
        const AlchemyMap &map() const;
        const PotionState &potion() const;
        const std::optional<Order> &activeOrder() const;

        void startNewDay();
        bool buyItem(int itemId, int quantity);
        bool acceptOrder(std::size_t index);
        bool rejectOrder(std::size_t index);

        PathPreview previewItemPath(int itemId, int heat, double grindRatio) const;
        bool applyItemToPotion(int itemId, int heat, double grindRatio);
        void addWater();
        bool stirStep();
        int stirAll(int maxSteps = 500);
        bool dissolve(int steps = 8);
        std::optional<ScoreResult> settlePotion();

    private:
        ItemRepository itemRepository_;
        Inventory inventory_;
        ShopManager shop_;
        OrderManager orderManager_;
        AlchemyMap map_;
        PathPlanner pathPlanner_;
        BrewingEngine brewingEngine_;
        ScoringSystem scoringSystem_;
        CustomerSystem customerSystem_;

        int day_ = 0;
        int reputation_ = 0;
        PotionState potion_;
        std::optional<Order> activeOrder_;
    };

} // namespace alchemist
