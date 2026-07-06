#pragma once

#include "alchemist/AlchemyMap.hpp"
#include "alchemist/Inventory.hpp"
#include "alchemist/PathPlanner.hpp"
#include "alchemist/types.hpp"
/*
 * 熬药引擎
 */
namespace alchemist
{

    class BrewingEngine
    {
    public:
        explicit BrewingEngine(const PathPlanner &pathPlanner);

        bool applyItem(PotionState &state, const Item &item, Inventory &inventory, AlchemyMap &map, int heat, double grindRatio) const;
        void addWater(PotionState &state, AlchemyMap &map) const;
        bool stirStep(PotionState &state, AlchemyMap &map) const;
        int stirAll(PotionState &state, AlchemyMap &map, int maxSteps = 500) const;
        void finishCurrentPath(PotionState &state, AlchemyMap &map) const;
        bool dissolve(PotionState &state, int steps = 8) const;
        PotionState createFreshPotion() const;

    private:
        const PathPlanner &pathPlanner_;
    };

} // namespace alchemist
