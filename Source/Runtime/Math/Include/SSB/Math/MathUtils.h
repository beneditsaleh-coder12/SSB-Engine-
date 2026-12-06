#pragma once

#include "MathConstants.h"

#include <algorithm>
#include <cmath>
#include <type_traits>

namespace SSB::Math
{
    template<typename T>
    constexpr T Min(T a, T b) noexcept
    {
        return a < b ? a : b;
    }

    template<typename T>
    constexpr T Max(T a, T b) noexcept
    {
        return a > b ? a : b;
    }

    template<typename T>
    constexpr T Clamp(T value, T minimum, T maximum) noexcept
    {
        return Max(minimum, Min(value, maximum));
    }

    template<typename T>
    constexpr T Lerp(T a, T b, T t) noexcept
    {
        return a + (b - a) * t;
    }

    inline float DegreesToRadians(float

        degrees) noexcept
    {
        return degrees * MathConstants::DEG_TO_RAD;
    }

    inline float RadiansToDegrees(float radians) noexcept
    {
        return radians * MathConstants::RAD_TO_DEG;
    }

    inline bool NearlyEqual(
        float a,
        float b,
        float epsilon = MathConstants::EPSILON) noexcept
    {
        return std::abs(a - b) <= epsilon;
    }


    inline float SmoothStep(float edge0, float edge1, float x) noexcept
    {
        if (NearlyEqual(edge0, edge1))
            return x < edge0 ? 0.0f : 1.0f;

        const float t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
        return t * t * (3.0f - 2.0f * t);
    }
}
