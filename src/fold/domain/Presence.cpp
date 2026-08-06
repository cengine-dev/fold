#include "fold/domain/Presence.h"

namespace fold::domain {

void flee(Sheep& sheep, const Vec2 from, const float radius)
{
    const Vec2  away = sheep.position - from;
    const float distanceSquared = lengthSquared(away);

    if (distanceSquared >= radius * radius)
    {
        return; // fora do alcance, ou exatamente na borda dele
    }

    if (distanceSquared == 0.0f)
    {
        return; // em cima dela: nao ha direcao para fugir, e o jogo nao chega aqui
    }

    // A raiz so e paga DEPOIS de a ovelha ter decidido que vai correr — o teste
    // de alcance acima compara quadrados.
    sheep.position += normalized(away) * (kSheepFleeSpeed * kStep);
}

} // namespace fold::domain
