#include "fold/domain/Separation.h"

namespace fold::domain {

Vec2 nudgeOut(const Vec2 position, const float radius, const Circle& solid, const float share)
{
    // A ordem dos argumentos importa: a normal aponta de `a` para `b`, e aqui
    // queremos o deslocamento para LONGE do solido — entao o solido e `a`.
    const Contact hit = contact(solid, Circle{position, radius});
    if (!hit.touching)
    {
        return {}; // nao ha sobreposicao: nao ha o que desfazer
    }

    return hit.normal * (hit.depth * share);
}

} // namespace fold::domain
