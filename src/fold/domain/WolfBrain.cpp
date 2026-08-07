#include "fold/domain/WolfBrain.h"

#include "fold/domain/Dog.h" // kStep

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

    return {true, target, normalized(target - wolf.position) * (kWolfSpeed * kStep)};
}

} // namespace fold::domain
