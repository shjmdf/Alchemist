#pragma once

#include "alchemist/AlchemyMap.hpp"
#include "alchemist/types.hpp"
/*
 * 路径生成
 */
namespace alchemist
{

    class PathPlanner
    {
    public:
        // 生成材料路径，考虑煅烧度、研磨度和不稳定性
        PathPreview buildItemPath(const PotionState &state, const Item &item, int heat, double grindRatio) const;
        // 生成加水路径，考虑当前状态
        std::vector<Vec2> buildWaterPath(const PotionState &state) const;

    private:
        // 构建两点之间的线性路径
        std::vector<Vec2> buildLine(Vec2 start, Vec2 end, int steps) const;
        // 根据材料设计不同形状的路径
        std::vector<Vec2> buildShapedPath(Vec2 start, Vec2 direction, double pathLength, int steps, int itemId) const;
        // 根据稳定性对路径进行随机漂移
        std::vector<Vec2> applyInstabilityDrift(const std::vector<Vec2> &path, int stability) const;
    };

} // namespace alchemist
