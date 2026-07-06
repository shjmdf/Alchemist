#include "alchemist/CustomerSystem.hpp"
/*
 * 客户系统；结算订单
 * 客户对药水的接受程度和支付金额根据评分结果决定，
 * 评分结果又根据订单要求和药水状态计算得出
 * 评分等级和金钱奖励的关系：
 * S：1.65倍，客户非常满意，声誉+4
 * A：1.25倍，客户满意，声誉+2
 * B：1.0倍，客户接受，声誉+1
 * C：0.55倍，客户勉强接受，声誉不变
 * Failed：0.0倍，客户拒绝，声誉-2，
 * 如果订单允许重试则建议重试，否则不建议
 */
namespace alchemist
{

    ScoreResult CustomerSystem::settle(const Order &order, const ScoreResult &score) const
    {
        ScoreResult result = score;

        double multiplier = 0.0;
        switch (score.grade)
        {
        case Grade::S:
            multiplier = 1.65;
            result.reputationDelta = 4;
            result.accepted = true;
            result.message += " The customer is delighted.";
            break;
        case Grade::A:
            multiplier = 1.25;
            result.reputationDelta = 2;
            result.accepted = true;
            result.message += " The customer pays well.";
            break;
        case Grade::B:
            multiplier = 1.0;
            result.reputationDelta = 1;
            result.accepted = true;
            result.message += " The customer accepts it.";
            break;
        case Grade::C:
            multiplier = 0.55;
            result.reputationDelta = 0;
            result.accepted = true;
            result.message += " The customer accepts reluctantly.";
            break;
        case Grade::Failed:
            multiplier = 0.0;
            result.reputationDelta = -2;
            result.accepted = false;
            result.retrySuggested = order.canRetry;
            result.message += order.canRetry
                                  ? " The customer refuses it and asks for a remake."
                                  : " The customer refuses it.";
            break;
        }

        result.gold = static_cast<int>(order.basePrice * multiplier);
        return result;
    }

} // namespace alchemist
