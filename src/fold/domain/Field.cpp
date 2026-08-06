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

void keepInside(Vec2& position, const float radius)
{
    clamp(position.x, radius, kFieldWidth - radius);
    clamp(position.y, radius, kFieldHeight - radius);
}

} // namespace fold::domain
