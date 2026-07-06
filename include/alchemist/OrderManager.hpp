#pragma once

#include "alchemist/types.hpp"

#include <optional>
#include <vector>

namespace alchemist
{

    class OrderManager
    {
    public:
        // 刷新
        void refresh(int day, int reputation);
        // 可接订单
        const std::vector<Order> &availableOrders() const;
        // 接单
        std::optional<Order> accept(std::size_t index);
        // 拒单
        bool reject(std::size_t index);

    private:
        std::vector<Order> buildTemplates() const;

        std::vector<Order> availableOrders_;
    };

} // namespace alchemist
