#include "alchemist/types.hpp"
// 输出格式化
namespace alchemist
{

    std::string toString(Grade grade)
    {
        switch (grade)
        {
        case Grade::S:
            return "S";
        case Grade::A:
            return "A";
        case Grade::B:
            return "B";
        case Grade::C:
            return "C";
        case Grade::Failed:
            return "Failed";
        }
        return "Failed";
    }

    std::string toString(ItemType type)
    {
        switch (type)
        {
        case ItemType::Herb:
            return "Herb";
        case ItemType::Stone:
            return "Stone";
        }
        return "Unknown";
    }

    std::string toString(OrderType type)
    {
        switch (type)
        {
        case OrderType::Normal:
            return "Normal";
        case OrderType::Ether:
            return "Ether";
        }
        return "Unknown";
    }

} // namespace alchemist
