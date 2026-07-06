#include "alchemist/alchemist.hpp"

#include <iostream>

namespace {

void printOrders(const alchemist::GameController& game) {
    std::cout << "Orders:\n";
    const auto& orders = game.orders().availableOrders();
    for (std::size_t i = 0; i < orders.size(); ++i) {
        const auto& order = orders[i];
        std::cout << "  [" << i << "] " << order.potionName
                  << " for " << order.customerName
                  << " (" << alchemist::toString(order.type) << ")"
                  << ", base " << order.basePrice << " gold\n";
    }
}

void printShop(const alchemist::GameController& game) {
    std::cout << "Shop:\n";
    for (const auto& offer : game.shop().offers()) {
        const alchemist::Item* item = game.itemRepository().find(offer.itemId);
        if (item == nullptr) {
            continue;
        }
        std::cout << "  " << item->id << " " << item->name
                  << " x" << offer.stock
                  << " price " << offer.price
                  << " (" << alchemist::toString(item->type) << ")\n";
    }
}

void printInventory(const alchemist::GameController& game) {
    std::cout << "Inventory, gold " << game.inventory().gold() << ":\n";
    for (const auto& stack : game.inventory().stacks()) {
        const alchemist::Item* item = game.itemRepository().find(stack.itemId);
        if (item == nullptr) {
            continue;
        }
        std::cout << "  " << item->name << " x" << stack.count << "\n";
    }
}

} // namespace

int main() {
    alchemist::GameController game;

    std::cout << "Day " << game.day() << ", reputation " << game.reputation() << "\n\n";
    printOrders(game);
    std::cout << "\n";
    printShop(game);
    std::cout << "\n";
    printInventory(game);
    std::cout << "\n";

    if (!game.acceptOrder(0)) {
        std::cout << "Could not accept order.\n";
        return 1;
    }

    std::cout << "Accepted: " << game.activeOrder()->potionName << "\n";

    const int rosemary = 1;
    const int heat = 65;
    const double grind = 0.85;
    alchemist::PathPreview preview = game.previewItemPath(rosemary, heat, grind);
    std::cout << "Preview path points: full=" << preview.fullPath.size()
              << ", actual=" << preview.actualPath.size() << "\n";

    if (game.applyItemToPotion(rosemary, heat, grind)) {
        std::cout << "Applied Rosemary.\n";
    }
    std::cout << "Stirred " << game.stirAll() << " steps.\n";

    game.addWater();
    std::cout << "Added water; the core moved one step toward center.\n";

    std::optional<alchemist::ScoreResult> result = game.settlePotion();
    if (!result) {
        std::cout << "No active order to settle.\n";
        return 1;
    }

    std::cout << "Result: grade " << alchemist::toString(result->grade)
              << ", score " << result->numericScore
              << ", gold " << result->gold
              << ", reputation " << result->reputationDelta << "\n";
    std::cout << result->message << "\n";
    std::cout << "After settlement: gold " << game.inventory().gold()
              << ", reputation " << game.reputation() << "\n";

    return 0;
}
