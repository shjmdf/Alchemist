#pragma once

#include <cmath>
#include <string>
#include <vector>

namespace alchemist
{
    // 路径向量和运算
    struct Vec2
    {
        double x = 0.0;
        double y = 0.0;
    };

    inline Vec2 operator+(Vec2 a, Vec2 b)
    {
        return {a.x + b.x, a.y + b.y};
    }

    inline Vec2 operator-(Vec2 a, Vec2 b)
    {
        return {a.x - b.x, a.y - b.y};
    }

    inline Vec2 operator*(Vec2 a, double value)
    {
        return {a.x * value, a.y * value};
    }

    inline Vec2 operator/(Vec2 a, double value)
    {
        return {a.x / value, a.y / value};
    }

    inline double length(Vec2 value)
    {
        return std::sqrt(value.x * value.x + value.y * value.y);
    }

    inline double distance(Vec2 a, Vec2 b)
    {
        return length(a - b);
    }

    inline Vec2 normalized(Vec2 value)
    {
        const double len = length(value);
        if (len <= 0.000001)
        {
            return {};
        }
        return value / len;
    }
    // 数值限制(float)
    inline double clampDouble(double value, double minValue, double maxValue)
    {
        if (value < minValue)
        {
            return minValue;
        }
        if (value > maxValue)
        {
            return maxValue;
        }
        return value;
    }
    // 数值限制（int)
    inline int clampInt(int value, int minValue, int maxValue)
    {
        if (value < minValue)
        {
            return minValue;
        }
        if (value > maxValue)
        {
            return maxValue;
        }
        return value;
    }
    // 体液
    struct Humors
    {
        double blood = 0.0;
        double yellowBile = 0.0;
        double phlegm = 0.0;
        double blackBile = 0.0;
        // 计算体液向量的模长
        double magnitude() const
        {
            return std::sqrt(
                blood * blood +
                yellowBile * yellowBile +
                phlegm * phlegm +
                blackBile * blackBile);
        }
        // 计算与另一个体液向量的点积
        double dot(const Humors &other) const
        {
            return blood * other.blood +
                   yellowBile * other.yellowBile +
                   phlegm * other.phlegm +
                   blackBile * other.blackBile;
        }
        // 将另一个体液向量按比例加到当前向量上
        void addScaled(const Humors &other, double scale)
        {
            blood += other.blood * scale;
            yellowBile += other.yellowBile * scale;
            phlegm += other.phlegm * scale;
            blackBile += other.blackBile * scale;
        }

        // 将体液向量按比例缩放
        void dilute(double factor)
        {
            blood *= factor;
            yellowBile *= factor;
            phlegm *= factor;
            blackBile *= factor;
        }
    };
    // 两种材料，Herb & Stone
    enum class ItemType
    {
        Herb,
        Stone
    };
    // 订单类型，普通订单和以太订单（这个是彩蛋）
    enum class OrderType
    {
        Normal,
        Ether
    };
    // 等级，挂钩价格和声誉
    enum class Grade
    {
        S,
        A,
        B,
        C,
        Failed
    };
    // 物品
    struct Item
    {
        // id
        int id = 0;
        // 名称
        std::string name;
        // Herb or Stone
        ItemType type = ItemType::Herb;
        // 基础的材料属性
        Vec2 directionBias;
        // 体液属性
        Humors humorDelta;
        // 基础路径长度（单位：像素）
        double basePathLength = 0.0;
        // 稳定性delta
        int stabilityDelta = 0;
        // 价格
        int basePrice = 0;
        // 稀有度；商店刷新
        int rarity = 1;
        // 传送门
        std::string portalKey;
        // 效果
        std::string effectText;
    };

    struct ShopOffer
    {
        int itemId = 0;
        int price = 0;
        int stock = 0;
    };

    struct Order
    {
        int id = 0;
        std::string customerName;
        std::string potionName;
        std::string description;
        OrderType type = OrderType::Normal;
        Vec2 targetPosition;
        Humors targetHumors;
        int requiredPurity = 0;
        int basePrice = 0;
        int difficulty = 1;
        bool canRetry = true;
    };
    // 传送门；stone
    struct Portal
    {
        std::string id;
        Vec2 entrance;
        Vec2 exit;
        std::string requiredStone;
        int stabilityCost = 0;
        bool activated = false;
    };
    // 地图上的药剂格；靠近这些位置时代表接近某种药剂效果
    struct PotionNode
    {
        std::string id;
        std::string name;
        std::string description;
        Vec2 position;
        Humors signature;
        int requiredPurity = 0;
        int potency = 1;
        bool special = false;
        double radius = 14.0;
    };
    // 药剂状态
    struct PotionState
    {
        // 当前位置
        Vec2 currentPosition;
        // 已经走过的路径
        std::vector<Vec2> historyPath;
        // 正在走的路径（包括预览和实际路径）
        std::vector<Vec2> pendingPath;
        // 当前路径走完后的热量扰动半径
        double pendingHeatRadius = 0.0;
        // 四体液状态
        Humors humors;
        int stability = 100;
        int purity = 0;
        // 已使用的材料
        bool usedMaterial = false;
        // 已激活的传送门
        std::vector<std::string> activatedPortals;
        // 已经过的药剂格
        std::vector<std::string> visitedPotionNodes;
        // 日志
        std::vector<std::string> log;
    };
    // 路径预览
    struct PathPreview
    {
        std::vector<Vec2> fullPath;
        std::vector<Vec2> actualPath;
        Vec2 heatCenter;
        double heatRadius = 0.0;
    };
    // 评分结果
    struct ScoreResult
    {
        Grade grade = Grade::Failed;
        int numericScore = 0;
        int gold = 0;
        int reputationDelta = 0;
        bool accepted = false;
        bool retrySuggested = false;
        std::string message;
    };

    std::string toString(Grade grade);
    std::string toString(ItemType type);
    std::string toString(OrderType type);

} // namespace alchemist
