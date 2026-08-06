#include "fold/domain/Graze.h"

#include <cmath>

#include "fold/domain/Dog.h" // kStep

namespace fold::domain {

void graze(Sheep& sheep)
{
    sheep.wander += sheep.wanderTurn * kStep;
    sheep.position += Vec2{std::cos(sheep.wander), std::sin(sheep.wander)} * (kGrazeSpeed * kStep);
}

Sheep grazing(const Vec2 position, const std::size_t index)
{
    // Duas contas sobre o indice, e nada mais. A razao aurea espalha os angulos
    // iniciais sem repetir cedo; o giro varia num ciclo de cinco, de modo que
    // ovelhas vizinhas na lista nao ficam parecidas.
    constexpr float kGolden = 2.39996323f;

    const float phase = static_cast<float>(index) * kGolden;
    const float mix = static_cast<float>(index % 5u) / 4.0f;

    Sheep sheep;
    sheep.position = position;
    sheep.wander = phase;
    sheep.wanderTurn = kSlowestWanderTurn + (kFastestWanderTurn - kSlowestWanderTurn) * mix;

    // As de indice impar giram para o outro lado. Sem isso o rebanho inteiro
    // curva no mesmo sentido, e a deriva vira uma correnteza.
    if (index % 2u == 1u)
    {
        sheep.wanderTurn = -sheep.wanderTurn;
    }

    return sheep;
}

} // namespace fold::domain
