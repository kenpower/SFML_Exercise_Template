#pragma once

#include <algorithm>

inline float moveWithinBounds(float position, float distance, float maxPosition)
{
    return std::clamp(position + distance, 0.f, maxPosition);
}
