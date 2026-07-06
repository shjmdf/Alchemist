#include "alchemist/OrderManager.hpp"

#include <algorithm>

namespace alchemist {

void OrderManager::refresh(int day, int reputation) {
    std::vector<Order> templates = buildTemplates();
    availableOrders_.clear();

    const int count = reputation >= 10 ? 4 : 3;
    for (int i = 0; i < count; ++i) {
        const std::size_t index = static_cast<std::size_t>((day + i * 2 + reputation) % static_cast<int>(templates.size()));
        Order order = templates[index];
        order.id = day * 100 + i + 1;
        order.basePrice += reputation / 2;
        availableOrders_.push_back(order);
    }

    if (day % 3 == 0 || reputation >= 8) {
        Order ether;
        ether.id = day * 100 + 90;
        ether.customerName = "Quiet Monk";
        ether.potionName = "Ether Draught";
        ether.description = "A pure center potion. Only water is allowed.";
        ether.type = OrderType::Ether;
        ether.targetPosition = {0.0, 0.0};
        ether.requiredPurity = 70;
        ether.basePrice = 70 + reputation;
        ether.difficulty = 3;
        ether.canRetry = false;
        availableOrders_.push_back(ether);
    }
}

const std::vector<Order>& OrderManager::availableOrders() const {
    return availableOrders_;
}

std::optional<Order> OrderManager::accept(std::size_t index) {
    if (index >= availableOrders_.size()) {
        return std::nullopt;
    }

    Order order = availableOrders_[index];
    availableOrders_.erase(availableOrders_.begin() + static_cast<std::ptrdiff_t>(index));
    return order;
}

bool OrderManager::reject(std::size_t index) {
    if (index >= availableOrders_.size()) {
        return false;
    }

    availableOrders_.erase(availableOrders_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

std::vector<Order> OrderManager::buildTemplates() const {
    return {
        {0, "Wounded Guard", "Wound Salve", "Needs strong Blood and decent stability.", OrderType::Normal, {0.0, -100.0}, {80, 8, 4, 8}, 0, 42, 1, true},
        {0, "Tired Porter", "Vigor Tonic", "Blood with a trace of Yellow Bile.", OrderType::Normal, {40.0, -75.0}, {55, 35, 0, 0}, 0, 46, 1, true},
        {0, "Arena Squire", "Fury Draught", "A hot Yellow Bile potion.", OrderType::Normal, {100.0, 0.0}, {4, 85, 0, 6}, 0, 54, 2, true},
        {0, "Sleepless Scribe", "Sleeping Draught", "Cold Phlegm, little Yellow Bile.", OrderType::Normal, {0.0, 100.0}, {0, 2, 88, 10}, 0, 50, 1, true},
        {0, "Feverish Child", "Cooling Mixture", "Phlegm and Blood without too much heat.", OrderType::Normal, {-25.0, 75.0}, {30, 0, 60, 10}, 0, 52, 2, true},
        {0, "Suspicious Noble", "Clear Mind", "Black Bile for focus, with a touch of Phlegm.", OrderType::Normal, {-100.0, 0.0}, {0, 0, 24, 72}, 0, 58, 2, true},
        {0, "Poisoned Scout", "Antidote", "Black Bile and Blood must be balanced.", OrderType::Normal, {-70.0, -45.0}, {45, 0, 5, 50}, 0, 66, 3, true},
        {0, "Cold-Fingered Smith", "Fireblood", "A difficult blend between Blood and Yellow Bile.", OrderType::Normal, {78.0, -42.0}, {42, 58, 0, 0}, 0, 68, 3, true},
    };
}

} // namespace alchemist
