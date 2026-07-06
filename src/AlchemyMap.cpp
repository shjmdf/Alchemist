#include "alchemist/AlchemyMap.hpp"

#include <algorithm>

namespace alchemist
{
    // 传送门系统
    AlchemyMap::AlchemyMap()
        : portals_{
              {"blood_gate", {0.0, -85.0}, {60.0, -60.0}, "blood_gate", 8, false},
              {"furnace_gate", {85.0, 0.0}, {-35.0, 65.0}, "furnace_gate", 14, false},
              {"frost_gate", {0.0, 85.0}, {-72.0, 25.0}, "frost_gate", 10, false},
              {"mirror_gate", {-85.0, 0.0}, {-55.0, -65.0}, "mirror_gate", 12, false},
              {"star_gate", {25.0, 25.0}, {0.0, 120.0}, "star_gate", 22, false},
          },
          potionNodes_{
              {"wound_salve", "Wound Salve", "Strong Blood medicine for healing wounds.", {0.0, -100.0}, {80, 8, 4, 8}, 0, 1, false, 14.0},
              {"vigor_tonic", "Vigor Tonic", "Blood with a trace of Yellow Bile.", {40.0, -75.0}, {55, 35, 0, 0}, 0, 1, false, 14.0},
              {"fury_draught", "Fury Draught", "A hot Yellow Bile potion.", {100.0, 0.0}, {4, 85, 0, 6}, 0, 1, false, 14.0},
              {"sleeping_draught", "Sleeping Draught", "Cold Phlegm, little Yellow Bile.", {0.0, 100.0}, {0, 2, 88, 10}, 0, 1, false, 14.0},
              {"cooling_mixture", "Cooling Mixture", "Phlegm and Blood for fever.", {-25.0, 75.0}, {30, 0, 60, 10}, 0, 1, false, 14.0},
              {"clear_mind", "Clear Mind", "Black Bile focus with a touch of Phlegm.", {-100.0, 0.0}, {0, 0, 24, 72}, 0, 1, false, 14.0},
              {"antidote", "Antidote", "Balanced Black Bile and Blood.", {-70.0, -45.0}, {45, 0, 5, 50}, 0, 2, false, 14.0},
              {"fireblood", "Fireblood", "Difficult Blood and Yellow Bile blend.", {78.0, -42.0}, {42, 58, 0, 0}, 0, 2, false, 14.0},
              {"ether_core", "Ether Core", "Pure center medicine. Water only.", {0.0, 0.0}, {}, 70, 3, true, 16.0},
              {"phoenix_spark", "Phoenix Spark", "A volatile rebirth potion cell.", {112.0, -82.0}, {45, 85, 0, 0}, 0, 4, true, 13.0},
              {"frost_seal", "Frost Seal", "A special preservation potion cell.", {-88.0, 92.0}, {8, 0, 95, 18}, 35, 4, true, 13.0},
              {"void_bloom", "Void Bloom", "A rare cleansing poison cell.", {-114.0, -82.0}, {20, 0, 0, 92}, 20, 5, true, 13.0},
              {"sun_crown", "Sun Crown", "A radiant catalyst potion cell.", {96.0, 76.0}, {10, 92, 30, 0}, 25, 5, true, 13.0},
          }
    {
        resetExploration();
    }
    // 返回所有传送门数据
    const std::vector<Portal> &AlchemyMap::portals() const
    {
        return portals_;
    }
    // 返回地图上的药剂格
    const std::vector<PotionNode> &AlchemyMap::potionNodes() const
    {
        return potionNodes_;
    }
    // 返回所有已探索区域
    const std::vector<Vec2> &AlchemyMap::explorationCenters() const
    {
        return exploredCenters_;
    }
    // 重置探索状态，回到初始状态
    void AlchemyMap::resetExploration()
    {
        exploredCenters_.clear();
        exploreAround({0.0, 0.0});
    }
    // 在当前位置周围进行探索，增加新的探索中心
    void AlchemyMap::exploreAround(Vec2 position)
    {
        for (Vec2 known : exploredCenters_)
        {
            if (distance(known, position) < explorationRadius_ * 0.5)
            {
                return;
            }
        }
        exploredCenters_.push_back(position);
    }
    // 判断当前位置是否在已探索区域内
    bool AlchemyMap::isExplored(Vec2 position) const
    {
        for (Vec2 center : exploredCenters_)
        {
            if (distance(center, position) <= explorationRadius_)
            {
                return true;
            }
        }
        return false;
    }
    // 尝试激活传送门，返回是否成功
    bool AlchemyMap::activatePortal(const std::string &portalKey)
    {
        bool activated = false;
        for (Portal &portal : portals_)
        {
            if (portal.requiredStone == portalKey || portal.id == portalKey)
            {
                portal.activated = true;
                activated = true;
            }
        }
        return activated;
    }
    // 尝试传送，返回传送后的新位置（如果成功），并扣除稳定性
    std::optional<Vec2> AlchemyMap::tryTeleport(Vec2 position, int &stability)
    {
        for (const Portal &portal : portals_)
        {
            if (!portal.activated)
            {
                continue;
            }
            if (distance(position, portal.entrance) <= portalTriggerRadius_)
            {
                stability = clampInt(stability - portal.stabilityCost, 0, 100);
                exploreAround(portal.exit);
                return portal.exit;
            }
        }
        return std::nullopt;
    }

    const PotionNode *AlchemyMap::nearestPotionNode(Vec2 position) const
    {
        const PotionNode *nearest = nullptr;
        double bestDistance = 0.0;
        for (const PotionNode &node : potionNodes_)
        {
            const double currentDistance = distance(position, node.position);
            if (currentDistance <= node.radius && (nearest == nullptr || currentDistance < bestDistance))
            {
                nearest = &node;
                bestDistance = currentDistance;
            }
        }
        return nearest;
    }

} // namespace alchemist
