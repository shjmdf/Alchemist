#include "alchemist/ScoringSystem.hpp"

#include <cmath>
/*
 * 评分系统；结算时根据订单要求和药水状态计算分数和等级
 * 主要是位置、体液属性、稳定性的综合评估
 */
namespace alchemist
{

    ScoreResult ScoringSystem::evaluate(const PotionState &state, const Order &order) const
    {
        if (order.type == OrderType::Ether)
        {
            return evaluateEther(state, order);
        }
        return evaluateNormal(state, order);
    }

    ScoreResult ScoringSystem::evaluateNormal(const PotionState &state, const Order &order) const
    {
        const double dist = distance(state.currentPosition, order.targetPosition);
        const int positionScore = static_cast<int>(std::round(clampDouble(100.0 - dist / 130.0 * 100.0, 0.0, 100.0)));
        const int attributeScore = static_cast<int>(std::round(humorSimilarity(state.humors, order.targetHumors) * 100.0));
        const int stabilityScore = state.stability;
        const int numeric = static_cast<int>(std::round(
            positionScore * 0.45 +
            attributeScore * 0.35 +
            stabilityScore * 0.20));

        ScoreResult result;
        result.numericScore = numeric;
        result.grade = gradeFromScore(numeric);
        result.message = "Position " + std::to_string(positionScore) +
                         ", humors " + std::to_string(attributeScore) +
                         ", stability " + std::to_string(stabilityScore) + ".";
        return result;
    }
    // 彩蛋
    ScoreResult ScoringSystem::evaluateEther(const PotionState &state, const Order &order) const
    {
        ScoreResult result;

        if (state.usedMaterial)
        {
            result.numericScore = 0;
            result.grade = Grade::Failed;
            result.message = "Ether was contaminated by material.";
            return result;
        }

        const double dist = distance(state.currentPosition, order.targetPosition);
        const int positionScore = static_cast<int>(std::round(clampDouble(100.0 - dist / 55.0 * 100.0, 0.0, 100.0)));
        const int purityScore = order.requiredPurity <= 0
                                    ? 100
                                    : static_cast<int>(std::round(clampDouble(static_cast<double>(state.purity) / order.requiredPurity * 100.0, 0.0, 100.0)));
        const int stabilityScore = state.stability;
        const int numeric = static_cast<int>(std::round(
            positionScore * 0.40 +
            purityScore * 0.40 +
            stabilityScore * 0.20));

        result.numericScore = numeric;
        result.grade = gradeFromScore(numeric);
        result.message = "Center " + std::to_string(positionScore) +
                         ", purity " + std::to_string(purityScore) +
                         ", stability " + std::to_string(stabilityScore) + ".";
        return result;
    }

    Grade ScoringSystem::gradeFromScore(int score) const
    {
        if (score >= 90)
        {
            return Grade::S;
        }
        if (score >= 75)
        {
            return Grade::A;
        }
        if (score >= 60)
        {
            return Grade::B;
        }
        if (score >= 40)
        {
            return Grade::C;
        }
        return Grade::Failed;
    }

    double ScoringSystem::humorSimilarity(const Humors &actual, const Humors &target) const
    {
        const double actualMagnitude = actual.magnitude();
        const double targetMagnitude = target.magnitude();
        if (actualMagnitude <= 0.000001 || targetMagnitude <= 0.000001)
        {
            return 0.0;
        }
        return clampDouble(actual.dot(target) / (actualMagnitude * targetMagnitude), 0.0, 1.0);
    }

} // namespace alchemist
