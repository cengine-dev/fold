#include "fold/domain/WolfBrain.h"

#include "fold/domain/Avoidance.h" // viable
#include "fold/domain/Dog.h"       // kStep

namespace fold::domain {

Hunt hunt(const Wolf& wolf, const Perception& around)
{
    bool  stolen = false; // ja achamos alguem dentro do proprio raio de roubo?
    bool  found = false;
    Vec2  target;
    float best = 0.0f;

    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];
        if (thing.role != Role::Prey)
        {
            continue;
        }

        const float distance = lengthSquared(thing.position - wolf.position);

        // ROUBA a atencao? Encostar no limite nao conta — com `<=`, uma presa
        // parada exatamente no raio alternaria de status a cada quadro.
        const bool steals = thing.radius > 0.0f && distance < thing.radius * thing.radius;

        if (stolen && !steals)
        {
            continue; // quem nao rouba nao disputa com quem roubou
        }

        // Uma presa que rouba REBAIXA todas as escolhidas antes dela: a disputa
        // recomeca entre as que roubam.
        if (steals && !stolen)
        {
            stolen = true;
            found = false;
        }

        if (!found || distance < best)
        {
            found = true;
            target = thing.position;
            best = distance;
        }
    }

    if (!found)
    {
        return {}; // nao sobrou ninguem para cacar
    }

    const Vec2 wanted = normalized(target - wolf.position) * (kWolfSpeed * kStep);

    // E ele DESVIA, desde o degrau 05f-b. Ate ali a direcao final dele era o
    // residuo de um empurrao, exatamente como a da ovelha antes do 05d.
    return {true, target, viable(wolf.position, wanted, kWolfRadius, around, wolf.bias, wolf.attempts)};
}

} // namespace fold::domain
