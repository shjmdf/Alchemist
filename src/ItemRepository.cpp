#include "alchemist/ItemRepository.hpp"

namespace alchemist
{
    // 所有的材料数据
    ItemRepository::ItemRepository()
        : items_{
              // Herbs
              {1, "Rosemary", ItemType::Herb, {0.0, -1.0}, {24, 4, 0, 2}, 62.0, -4, 8, 1, "", "Common Blood herb. Cheap basic north route."},
              {2, "Comfrey", ItemType::Herb, {0.0, -1.0}, {34, 0, 0, 0}, 58.0, 2, 12, 2, "", "Steady Blood herb for wounds."},
              {3, "Nettle", ItemType::Herb, {1.0, 0.0}, {2, 34, 0, 0}, 68.0, -8, 9, 1, "", "Common Yellow Bile herb. Cheap basic east route."},
              {4, "Tarragon", ItemType::Herb, {1.0, 0.15}, {0, 28, 0, 4}, 70.0, -8, 15, 2, "", "Yellow Bile herb with a hooked route."},
              {5, "Valerian", ItemType::Herb, {0.0, 1.0}, {0, 0, 34, 0}, 62.0, -2, 9, 1, "", "Common Phlegm herb. Cheap basic south route."},
              {6, "Bay Dew", ItemType::Herb, {-0.15, 1.0}, {0, 0, 25, 5}, 60.0, 1, 16, 2, "", "Smooth cooling herb with a crescent route."},
              {7, "Sage", ItemType::Herb, {-1.0, 0.0}, {0, 0, 8, 24}, 58.0, 0, 9, 1, "", "Common Black Bile herb. Cheap basic west route."},
              {8, "Wormwood", ItemType::Herb, {-1.0, -0.1}, {0, 0, 0, 36}, 76.0, -14, 15, 2, "", "Bitter herb with a rough wave route."},
              {9, "Bloodcap", ItemType::Herb, {0.25, -1.0}, {30, 10, 0, 0}, 74.0, -6, 14, 2, "", "Blood herb that bows toward Yellow Bile."},
              {10, "Spark Mint", ItemType::Herb, {1.0, -0.25}, {0, 38, 8, 0}, 66.0, -7, 14, 2, "", "Bright herb with a faceted route."},
              {11, "Dream Moss", ItemType::Herb, {-0.2, 1.0}, {0, 0, 32, 8}, 72.0, -4, 13, 2, "", "Sleep herb with a magnetic arc route."},
              {12, "Inkcap", ItemType::Herb, {-1.0, 0.3}, {0, 0, 5, 35}, 70.0, -6, 14, 2, "", "Black Bile herb with a spiral wave route."},
              {13, "Sunseed", ItemType::Herb, {0.8, -0.55}, {18, 34, 0, 0}, 82.0, -10, 20, 3, "", "Rare hot herb with a long bow route."},
              {14, "Frost Fern", ItemType::Herb, {-0.45, 0.9}, {0, 0, 44, 12}, 78.0, -5, 19, 3, "", "Rare cold herb with a two-step bend."},
              {15, "Serpent Root", ItemType::Herb, {-0.85, -0.4}, {20, 0, 0, 42}, 84.0, -13, 22, 3, "", "Poison herb with a sharp zigzag route."},
              {16, "Star Anise", ItemType::Herb, {0.55, 0.85}, {0, 25, 30, 0}, 80.0, -8, 21, 3, "", "Hybrid herb with a hooked celestial route."},
              // Stones
              {101, "Alum Stone", ItemType::Stone, {-0.25, -0.2}, {}, 28.0, 18, 22, 2, "", "Protects stability with a small grounding drift."},
              {102, "Salt Crystal", ItemType::Stone, {0.25, 0.2}, {}, 24.0, 12, 18, 1, "", "Stabilizes and cuts a faceted short path."},
              {103, "Lodestone", ItemType::Stone, {0.6, -0.15}, {}, 36.0, -3, 26, 3, "", "Pulls the core along a magnetic arc."},
              {104, "Cinnabar", ItemType::Stone, {0.45, -0.45}, {}, 42.0, -20, 30, 4, "", "Overcharges the next reaction with a volatile wave."},
              {105, "Quartz Needle", ItemType::Stone, {-0.35, 0.15}, {}, 30.0, 10, 20, 2, "", "A precise stone that cuts a narrow line."},
              {106, "Basalt Chip", ItemType::Stone, {-0.5, -0.45}, {}, 38.0, 16, 24, 2, "", "Heavy stone with a slow crescent route."},
              {107, "Amber Lens", ItemType::Stone, {0.2, -0.6}, {6, 8, 0, 0}, 34.0, 4, 28, 3, "", "Warm stone that bends light into an arc."},
              {108, "Pearl Ash", ItemType::Stone, {-0.1, 0.55}, {0, 0, 8, 4}, 32.0, 8, 26, 3, "", "Pale stone with a soft wave route."},
              {201, "Hematite", ItemType::Stone, {0.0, -0.4}, {12, 0, 0, 0}, 22.0, -5, 34, 3, "blood_gate", "Activates the Blood Gate."},
              {202, "Pyrite", ItemType::Stone, {0.4, 0.0}, {0, 12, 0, 0}, 22.0, -6, 36, 3, "furnace_gate", "Activates the Furnace Gate."},
              {203, "Moonstone", ItemType::Stone, {0.0, 0.4}, {0, 0, 12, 0}, 22.0, -4, 38, 4, "frost_gate", "Activates the Frost Gate."},
              {204, "Obsidian", ItemType::Stone, {-0.4, 0.0}, {0, 0, 0, 12}, 22.0, -8, 38, 4, "mirror_gate", "Activates the Black Mirror Gate."},
              {205, "Aether Shard", ItemType::Stone, {0.0, 0.65}, {}, 34.0, -18, 60, 5, "star_gate", "Activates the Star Ring and ruins Ether purity."},
          }
    {
    }
    // 返回所有材料数据
    const std::vector<Item> &ItemRepository::all() const
    {
        return items_;
    }
    // 顺序查找
    const Item *ItemRepository::find(int itemId) const
    {
        for (const Item &item : items_)
        {
            if (item.id == itemId)
            {
                return &item;
            }
        }
        return nullptr;
    }

} // namespace alchemist
