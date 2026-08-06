#include "fold/domain/Hunt.h"

namespace fold::domain {

Prey chooseTarget(const Wolf& wolf, const Dog& dog, const std::vector<Sheep>& flock)
{
    // O CAO PRIMEIRO, e essa prioridade e o desenho do degrau: chegar perto de um
    // lobo o traz atras de voce, e e assim que se leva um lobo para longe do
    // rebanho. A unica ferramenta continua sendo a posicao.
    if (lengthSquared(dog.position - wolf.position) < kWolfDistraction * kWolfDistraction)
    {
        return {true, dog.position, true, 0};
    }

    Prey  nearest;
    float best = 0.0f;

    for (std::size_t i = 0; i < flock.size(); ++i)
    {
        if (!flock[i].alive)
        {
            continue; // quem ja morreu nao e presa
        }

        const float distance = lengthSquared(flock[i].position - wolf.position);
        if (!nearest.found || distance < best)
        {
            nearest = {true, flock[i].position, false, i};
            best = distance;
        }
    }

    return nearest;
}

} // namespace fold::domain
