#pragma once

#include "alchemist/types.hpp"
// 客户系统；结算订单
namespace alchemist
{

    class CustomerSystem
    {
    public:
        ScoreResult settle(const Order &order, const ScoreResult &score) const;
    };

} // namespace alchemist
