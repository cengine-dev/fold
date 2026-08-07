#include "fold/domain/Field.h"

namespace fold::domain {
namespace {

void clamp(float& value, const float low, const float high)
{
    if (value < low)
    {
        value = low;
    }
    else if (value > high)
    {
        value = high;
    }
}

} // namespace

Vec2 heldInside(Vec2 position, const float radius, const Fence& fence)
{
    clamp(position.x, fence.min.x + radius, fence.max.x - radius);
    clamp(position.y, fence.min.y + radius, fence.max.y - radius);
    return position;
}

} // namespace fold::domain
