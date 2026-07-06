#pragma once
// 传送门系统
#include "alchemist/types.hpp"

#include <optional>
#include <vector>
/*
 * 主要是地图探索和传送门逻辑；绘图在前端
 */
namespace alchemist
{

    class AlchemyMap
    {
    public:
        AlchemyMap();

        const std::vector<Portal> &portals() const;
        const std::vector<PotionNode> &potionNodes() const;
        const std::vector<Vec2> &explorationCenters() const;

        void resetExploration();
        void exploreAround(Vec2 position);
        bool isExplored(Vec2 position) const;
        // 尝试激活传送门，返回是否成功
        bool activatePortal(const std::string &portalKey);
        // 尝试传送，返回传送后的新位置（如果成功），并扣除稳定性
        std::optional<Vec2> tryTeleport(Vec2 position, int &stability);
        // 查找当前位置附近的药剂格
        const PotionNode *nearestPotionNode(Vec2 position) const;

    private:
        std::vector<Portal> portals_;
        std::vector<PotionNode> potionNodes_;
        std::vector<Vec2> exploredCenters_;
        double explorationRadius_ = 42.0;
        double portalTriggerRadius_ = 12.0;
    };

} // namespace alchemist
