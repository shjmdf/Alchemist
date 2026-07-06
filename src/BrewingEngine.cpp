#include "alchemist/BrewingEngine.hpp"

#include <algorithm>
#include <cmath>
/*
 * 熬药引擎；核心逻辑
 * 主要是应用材料、加水、搅拌和溶解
 */
namespace alchemist
{
    namespace
    {
        constexpr double kPi = 3.14159265358979323846;

        double pseudoRandom01(double seed)
        {
            const double value = std::sin(seed * 12.9898 + 78.233) * 43758.5453;
            return value - std::floor(value);
        }

        void touchPotionNode(PotionState &state, AlchemyMap &map)
        {
            if (const PotionNode *node = map.nearestPotionNode(state.currentPosition))
            {
                const bool firstVisit = std::find(
                                            state.visitedPotionNodes.begin(),
                                            state.visitedPotionNodes.end(),
                                            node->id) == state.visitedPotionNodes.end();
                if (firstVisit)
                {
                    state.visitedPotionNodes.push_back(node->id);
                    state.log.push_back("The potion touched " + node->name + ".");
                    if (node->special)
                    {
                        state.humors.addScaled(node->signature, 0.04);
                        state.purity = clampInt(state.purity + node->potency * 2, 0, 100);
                        state.stability = clampInt(state.stability + (node->id == "ether_core" ? 2 : -node->potency), 0, 100);
                        state.log.push_back(node->name + " resonated with the brew.");
                    }
                }
            }
        }

        void applyHeatWobble(PotionState &state, AlchemyMap &map)
        {
            if (state.pendingHeatRadius <= 0.0)
            {
                return;
            }

            const double seed = state.currentPosition.x * 0.37 +
                                state.currentPosition.y * 0.61 +
                                static_cast<double>(state.historyPath.size()) * 1.73 +
                                state.pendingHeatRadius * 2.11;
            const double angle = pseudoRandom01(seed) * kPi * 2.0;
            const double radius = state.pendingHeatRadius * (0.35 + pseudoRandom01(seed + 9.0) * 0.65);
            const Vec2 offset = {std::cos(angle) * radius, std::sin(angle) * radius};

            state.currentPosition = state.currentPosition + offset;
            state.historyPath.push_back(state.currentPosition);
            map.exploreAround(state.currentPosition);
            state.pendingHeatRadius = 0.0;
            state.log.push_back("Residual heat made the core drift slightly.");
        }
    } // namespace

    BrewingEngine::BrewingEngine(const PathPlanner &pathPlanner)
        : pathPlanner_(pathPlanner)
    {
    }

    bool BrewingEngine::applyItem(PotionState &state, const Item &item, Inventory &inventory, AlchemyMap &map, int heat, double grindRatio) const
    {
        if (!inventory.consume(item.id))
        {
            return false;
        }

        finishCurrentPath(state, map);
        state.usedMaterial = true;

        const double heatFactor = 1.0 + clampDouble(static_cast<double>(heat), 0.0, 100.0) / 180.0;
        const double grindFactor = 0.6 + clampDouble(grindRatio, 0.0, 1.0) * 0.6;
        state.humors.addScaled(item.humorDelta, heatFactor * grindFactor);

        int stabilityDelta = item.stabilityDelta;
        if (item.type == ItemType::Herb)
        {
            stabilityDelta -= heat / 12;
        }
        state.stability = clampInt(state.stability + stabilityDelta, 0, 100);

        if (!item.portalKey.empty())
        {
            if (map.activatePortal(item.portalKey))
            {
                state.activatedPortals.push_back(item.portalKey);
                state.log.push_back(item.name + " activated " + item.portalKey + ".");
            }
        }

        PathPreview preview = pathPlanner_.buildItemPath(state, item, heat, grindRatio);
        state.pendingPath.insert(state.pendingPath.end(), preview.actualPath.begin(), preview.actualPath.end());
        state.pendingHeatRadius = preview.heatRadius;
        state.purity = clampInt(state.purity - 20, 0, 100);
        state.log.push_back("Applied " + item.name + ".");
        return true;
    }

    void BrewingEngine::addWater(PotionState &state, AlchemyMap &map) const
    {
        finishCurrentPath(state, map);

        state.currentPosition = state.currentPosition * 0.88;
        state.historyPath.push_back(state.currentPosition);
        map.exploreAround(state.currentPosition);
        state.humors.dilute(0.88);
        state.stability = clampInt(state.stability + 4, 0, 100);
        state.purity = clampInt(state.purity + (state.usedMaterial ? 4 : 16), 0, 100);
        state.log.push_back("Added water.");
        touchPotionNode(state, map);
    }

    bool BrewingEngine::stirStep(PotionState &state, AlchemyMap &map) const
    {
        if (state.pendingPath.empty())
        {
            return false;
        }

        state.currentPosition = state.pendingPath.front();
        state.pendingPath.erase(state.pendingPath.begin());
        state.historyPath.push_back(state.currentPosition);
        map.exploreAround(state.currentPosition);

        if (std::optional<Vec2> exit = map.tryTeleport(state.currentPosition, state.stability))
        {
            state.currentPosition = *exit;
            state.historyPath.push_back(state.currentPosition);
            state.log.push_back("A portal moved the core.");
        }

        if (state.pendingPath.empty())
        {
            applyHeatWobble(state, map);
        }
        touchPotionNode(state, map);

        return true;
    }

    int BrewingEngine::stirAll(PotionState &state, AlchemyMap &map, int maxSteps) const
    {
        int steps = 0;
        while (steps < maxSteps && stirStep(state, map))
        {
            ++steps;
        }
        return steps;
    }

    void BrewingEngine::finishCurrentPath(PotionState &state, AlchemyMap &map) const
    {
        if (!state.pendingPath.empty())
        {
            state.pendingPath.clear();
            state.log.push_back("Stopped stirring and discarded the remaining path.");
        }
        applyHeatWobble(state, map);
        touchPotionNode(state, map);
    }

    bool BrewingEngine::dissolve(PotionState &state, int steps) const
    {
        if (state.historyPath.empty() || steps <= 0)
        {
            return false;
        }

        const int actualSteps = std::min(steps, static_cast<int>(state.historyPath.size()));
        for (int i = 0; i < actualSteps; ++i)
        {
            state.historyPath.pop_back();
        }

        if (state.historyPath.empty())
        {
            state.currentPosition = {0.0, 0.0};
        }
        else
        {
            state.currentPosition = state.historyPath.back();
        }

        state.pendingHeatRadius = 0.0;
        state.stability = clampInt(state.stability + actualSteps / 2, 0, 100);
        state.log.push_back("Dissolved backward.");
        return true;
    }

    PotionState BrewingEngine::createFreshPotion() const
    {
        PotionState state;
        state.currentPosition = {0.0, 0.0};
        state.historyPath.push_back(state.currentPosition);
        state.stability = 100;
        state.purity = 0;
        state.pendingHeatRadius = 0.0;
        return state;
    }

} // namespace alchemist
