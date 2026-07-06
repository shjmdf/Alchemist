#pragma once

#include "alchemist/types.hpp"
/*
 * 评分系统
 */
namespace alchemist
{

    class ScoringSystem
    {
    public:
        ScoreResult evaluate(const PotionState &state, const Order &order) const;

    private:
        // 不同订单类型的评分逻辑
        ScoreResult evaluateNormal(const PotionState &state, const Order &order) const;
        // 以太，彩蛋
        ScoreResult evaluateEther(const PotionState &state, const Order &order) const;
        Grade gradeFromScore(int score) const;
        double humorSimilarity(const Humors &actual, const Humors &target) const;
    };

} // namespace alchemist
