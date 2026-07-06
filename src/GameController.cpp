#include "alchemist/GameController.hpp"

#include <stdexcept>
#define original_gold 120
namespace alchemist
{

    GameController::GameController()
        : inventory_(original_gold), // 初始金币
          brewingEngine_(pathPlanner_)
    {
        startNewDay();

        for (const Item &item : itemRepository_.all())
        {
            inventory_.addItem(item.id, 1);
        }
        potion_ = brewingEngine_.createFreshPotion();
    }

    int GameController::day() const
    {
        return day_;
    }

    int GameController::reputation() const
    {
        return reputation_;
    }

    const ItemRepository &GameController::itemRepository() const
    {
        return itemRepository_;
    }

    const Inventory &GameController::inventory() const
    {
        return inventory_;
    }

    const ShopManager &GameController::shop() const
    {
        return shop_;
    }

    const OrderManager &GameController::orders() const
    {
        return orderManager_;
    }

    const AlchemyMap &GameController::map() const
    {
        return map_;
    }

    const PotionState &GameController::potion() const
    {
        return potion_;
    }

    const std::optional<Order> &GameController::activeOrder() const
    {
        return activeOrder_;
    }

    void GameController::startNewDay()
    {
        ++day_;
        orderManager_.refresh(day_, reputation_);
        shop_.refresh(itemRepository_, day_, reputation_);
    }

    bool GameController::buyItem(int itemId, int quantity)
    {
        return shop_.buy(itemId, quantity, inventory_);
    }

    bool GameController::acceptOrder(std::size_t index)
    {
        std::optional<Order> order = orderManager_.accept(index);
        if (!order)
        {
            return false;
        }

        activeOrder_ = *order;
        potion_ = brewingEngine_.createFreshPotion();
        map_.resetExploration();
        return true;
    }

    bool GameController::rejectOrder(std::size_t index)
    {
        return orderManager_.reject(index);
    }

    PathPreview GameController::previewItemPath(int itemId, int heat, double grindRatio) const
    {
        const Item *item = itemRepository_.find(itemId);
        if (item == nullptr)
        {
            return {};
        }
        return pathPlanner_.buildItemPath(potion_, *item, heat, grindRatio);
    }

    bool GameController::applyItemToPotion(int itemId, int heat, double grindRatio)
    {
        const Item *item = itemRepository_.find(itemId);
        if (item == nullptr || !activeOrder_)
        {
            return false;
        }
        return brewingEngine_.applyItem(potion_, *item, inventory_, map_, heat, grindRatio);
    }

    void GameController::addWater()
    {
        brewingEngine_.addWater(potion_, map_);
    }

    bool GameController::stirStep()
    {
        return brewingEngine_.stirStep(potion_, map_);
    }

    int GameController::stirAll(int maxSteps)
    {
        return brewingEngine_.stirAll(potion_, map_, maxSteps);
    }

    bool GameController::dissolve(int steps)
    {
        return brewingEngine_.dissolve(potion_, steps);
    }

    std::optional<ScoreResult> GameController::settlePotion()
    {
        if (!activeOrder_)
        {
            return std::nullopt;
        }

        brewingEngine_.finishCurrentPath(potion_, map_);
        ScoreResult score = scoringSystem_.evaluate(potion_, *activeOrder_);
        ScoreResult settled = customerSystem_.settle(*activeOrder_, score);

        if (settled.gold > 0)
        {
            inventory_.addGold(settled.gold);
        }
        reputation_ += settled.reputationDelta;

        if (settled.accepted)
        {
            activeOrder_.reset();
            potion_ = brewingEngine_.createFreshPotion();
            map_.resetExploration();
        }
        else if (settled.retrySuggested)
        {
            potion_ = brewingEngine_.createFreshPotion();
            map_.resetExploration();
        }
        else
        {
            activeOrder_.reset();
            potion_ = brewingEngine_.createFreshPotion();
            map_.resetExploration();
        }

        return settled;
    }

} // namespace alchemist
