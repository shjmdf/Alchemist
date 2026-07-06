#include "alchemist/PathPlanner.hpp"

#include <algorithm>
#include <cmath>

/*
 * 路径生成。主要是稳定性的影响
 */
namespace alchemist
{
    namespace
    {
        constexpr double kPi = 3.14159265358979323846;

        Vec2 perpendicular(Vec2 value)
        {
            return {-value.y, value.x};
        }

        Vec2 directionFromAngle(double radians)
        {
            return {std::cos(radians), std::sin(radians)};
        }

        Vec2 rotate(Vec2 value, double radians)
        {
            const double c = std::cos(radians);
            const double s = std::sin(radians);
            return {value.x * c - value.y * s, value.x * s + value.y * c};
        }

        double heatRadius(int heat)
        {
            const double t = clampDouble(static_cast<double>(heat), 0.0, 100.0) / 100.0;
            return 1.2 + t * t * 8.8;
        }
    } // namespace

    // 生成材料路径，考虑煅烧度、研磨度和不稳定性
    PathPreview PathPlanner::buildItemPath(const PotionState &state, const Item &item, int heat, double grindRatio) const
    {
        PathPreview preview;

        Vec2 direction = normalized(item.directionBias);
        if (length(direction) <= 0.000001)
        {
            direction = directionFromAngle(static_cast<double>(item.id % 16) / 16.0 * kPi * 2.0);
        }

        if (item.basePathLength <= 0.0)
        {
            return preview;
        }

        const double heatFactor = 0.45 + clampDouble(static_cast<double>(heat), 0.0, 100.0) / 100.0 * 1.25;
        const double fullLength = item.basePathLength * heatFactor;

        preview.fullPath = buildShapedPath(state.currentPosition, direction, fullLength, 36, item.id);

        const double clampedGrind = clampDouble(grindRatio, 0.0, 1.0);
        const std::size_t actualCount = static_cast<std::size_t>(
            std::max(1.0, std::round(static_cast<double>(preview.fullPath.size()) * clampedGrind)));

        preview.actualPath.assign(
            preview.fullPath.begin(),
            preview.fullPath.begin() + static_cast<std::ptrdiff_t>(std::min(actualCount, preview.fullPath.size())));
        preview.actualPath = applyInstabilityDrift(preview.actualPath, state.stability);
        preview.heatCenter = preview.actualPath.empty() ? state.currentPosition : preview.actualPath.back();
        preview.heatRadius = heatRadius(heat);

        return preview;
    }

    std::vector<Vec2> PathPlanner::buildWaterPath(const PotionState &state) const
    {
        const Vec2 target = state.currentPosition * 0.72;
        return buildLine(state.currentPosition, target, 8);
    }

    std::vector<Vec2> PathPlanner::buildLine(Vec2 start, Vec2 end, int steps) const
    {
        std::vector<Vec2> path;
        if (steps <= 0)
        {
            return path;
        }

        path.reserve(static_cast<std::size_t>(steps));
        for (int i = 1; i <= steps; ++i)
        {
            const double t = static_cast<double>(i) / static_cast<double>(steps);
            path.push_back(start * (1.0 - t) + end * t);
        }
        return path;
    }

    std::vector<Vec2> PathPlanner::buildShapedPath(Vec2 start, Vec2 direction, double pathLength, int steps, int itemId) const
    {
        std::vector<Vec2> path;
        if (steps <= 0)
        {
            return path;
        }

        const Vec2 forward = normalized(direction);
        const Vec2 side = perpendicular(forward);
        const double amplitude = std::max(8.0, pathLength * 0.20);
        const double smallAmplitude = amplitude * 0.55;
        const int shape = itemId % 16;

        path.reserve(static_cast<std::size_t>(steps));
        for (int i = 1; i <= steps; ++i)
        {
            const double t = static_cast<double>(i) / static_cast<double>(steps);
            Vec2 point = start + forward * (pathLength * t);

            switch (shape)
            {
            case 1:
                // Rosemary / Hematite: soft bow, easy to aim.
                point = point + side * (std::sin(kPi * t) * smallAmplitude);
                break;
            case 2:
                // Comfrey / Pyrite: two-step bend.
                point = point + side * ((t < 0.5 ? t : 1.0 - t) * amplitude);
                break;
            case 3:
                // Nettle / Moonstone: sharp zigzag push.
                point = point + side * (((i % 6) - 2.5) / 2.5 * smallAmplitude);
                break;
            case 4:
                // Tarragon / Obsidian: hook route.
                point = point + side * (std::sin(kPi * t) * amplitude) - forward * (std::sin(kPi * t) * pathLength * 0.10);
                break;
            case 5:
                // Valerian / Aether Shard: gentle S curve.
                point = point + side * (std::sin(kPi * 2.0 * t) * smallAmplitude);
                break;
            case 6:
                // Bay Dew: wide crescent.
                point = point + side * (std::sin(kPi * t) * amplitude * 1.15);
                break;
            case 7:
                // Sage: step-and-drift route.
                point = point + side * ((std::floor(t * 4.0) - 1.5) * smallAmplitude * 0.45);
                break;
            case 8:
                // Wormwood: rough bitter wave.
                point = point + side * (std::sin(kPi * 5.0 * t) * smallAmplitude * (1.0 - t * 0.25));
                break;
            case 9:
                // Bloodcap: smooth diagonal bow.
                point = point + side * (std::sin(kPi * t) * amplitude * 0.65);
                break;
            case 10:
                // Spark Mint: crystalline facets.
                point = point + side * ((i % 4 < 2 ? 1.0 : -1.0) * smallAmplitude * 0.45);
                break;
            case 11:
                // Dream Moss: magnetic arc.
                point = point + side * (std::sin(kPi * t) * amplitude * 0.85) + forward * (std::sin(kPi * 2.0 * t) * pathLength * 0.04);
                break;
            case 12:
                // Inkcap: spiral-like curling wave.
                point = start + rotate(forward, kPi * 1.25 * t) * (pathLength * t) + side * (std::sin(kPi * 3.0 * t) * smallAmplitude * 0.5);
                break;
            case 13:
                // Sunseed: long sweeping flame.
                point = point + side * (std::sin(kPi * t) * amplitude * 1.25) + forward * (t * t * pathLength * 0.10);
                break;
            case 14:
                // Frost Fern: squared stepping path.
                point = point + side * ((std::floor(t * 5.0) - 2.0) * smallAmplitude * 0.35);
                break;
            case 15:
                // Serpent Root: deep zigzag.
                point = point + side * (((i % 8) - 3.5) / 3.5 * amplitude * 0.65);
                break;
            default:
                // Star Anise and fallback: spiral hook.
                point = start + rotate(forward, -kPi * 0.85 * t) * (pathLength * t) + side * (std::sin(kPi * t) * smallAmplitude);
                break;
            }

            path.push_back(point);
        }

        return path;
    }

    // 根据稳定性对路径进行随机漂移
    std::vector<Vec2> PathPlanner::applyInstabilityDrift(const std::vector<Vec2> &path, int stability) const
    {
        if (path.empty() || stability >= 70)
        {
            return path;
        }

        std::vector<Vec2> drifted = path;
        const double driftStrength = (70.0 - static_cast<double>(stability)) / 70.0 * 12.0;

        for (std::size_t i = 0; i < drifted.size(); ++i)
        {
            const double wave = (static_cast<double>(i % 5) - 2.0) / 2.0;
            drifted[i].x += wave * driftStrength;
            drifted[i].y -= wave * driftStrength * 0.5;
        }

        return drifted;
    }

} // namespace alchemist
