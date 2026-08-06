#include "fold/domain/Separation.h"

namespace fold::domain {

bool separate(Vec2& a, Vec2& b, const float radius)
{
    const Contact hit = contact(Circle{a, radius}, Circle{b, radius});
    if (!hit.touching)
    {
        return false;
    }

    const Vec2 push = hit.normal * (hit.depth * 0.5f);
    a -= push;
    b += push;

    return true;
}

bool pushOut(Vec2& position, const float radius, const Circle& solid)
{
    // A ordem dos argumentos importa: a normal aponta de `a` para `b`, e aqui
    // queremos empurrar `position` para LONGE do solido — entao o solido e `a`.
    const Contact hit = contact(solid, Circle{position, radius});
    if (!hit.touching)
    {
        return false;
    }

    position += hit.normal * hit.depth;

    return true;
}

} // namespace fold::domain
