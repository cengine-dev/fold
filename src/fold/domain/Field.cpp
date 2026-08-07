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

void keepInside(Vec2& position, const float radius)
{
    // UMA conta, dois chamadores. O cerebro pergunta antes de andar, o passo 7
    // garante depois — e os dois nao podem discordar sobre onde a cerca esta.
    position = heldInside(position, radius, kFence);
}

} // namespace fold::domain
