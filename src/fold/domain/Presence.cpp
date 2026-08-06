#include "fold/domain/Presence.h"

namespace fold::domain {

void flee(Sheep& sheep, const Dog& dog)
{
    const Vec2  away = sheep.position - dog.position;
    const float distanceSquared = lengthSquared(away);

    if (distanceSquared >= dog.presence * dog.presence)
    {
        return; // fora do alcance, ou exatamente na borda dele
    }

    if (distanceSquared == 0.0f)
    {
        return; // em cima do cao: nao ha direcao para fugir, e o jogo nao chega
                // aqui (o cao nunca encosta na ovelha)
    }

    // A raiz so e paga DEPOIS de a ovelha ter decidido que vai correr — o teste
    // de alcance acima compara quadrados.
    sheep.position += normalized(away) * (kSheepFleeSpeed * kStep);
}

} // namespace fold::domain
