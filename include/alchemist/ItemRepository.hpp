#pragma once

#include "alchemist/types.hpp"

#include <vector>
/*
 * 所有的材料
 */
namespace alchemist
{

    class ItemRepository
    {
    public:
        ItemRepository();

        const std::vector<Item> &all() const;
        const Item *find(int itemId) const;

    private:
        std::vector<Item> items_;
    };

} // namespace alchemist
