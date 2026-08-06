#include "fold/domain/Contact.h"

#include <cmath>

namespace fold::domain {

Contact contact(const Circle& a, const Circle& b)
{
    const Vec2  delta = b.center - a.center;
    const float distanceSquared = lengthSquared(delta);
    const float reach = a.radius + b.radius;

    if (distanceSquared >= reach * reach)
    {
        return {}; // longe, ou encostado — e encostar nao conta
    }

    if (distanceSquared == 0.0f)
    {
        return {}; // centros coincidentes: nao ha normal
    }

    // A raiz e paga UMA vez, e o resultado sai inteiro: a normal e a
    // profundidade saem do mesmo calculo. E precisamente o que o `intersects` da
    // engine calcula e descarta.
    const float distance = std::sqrt(distanceSquared);

    return {true, delta * (1.0f / distance), reach - distance};
}

} // namespace fold::domain
