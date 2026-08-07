#include "fold/domain/WolfSight.h"

namespace fold::domain {
namespace {

[[nodiscard]] bool withinSight(const Vec2 eye, const float sight, const Vec2 what, const float radius)
{
    const float reach = sight + radius;
    return lengthSquared(what - eye) < reach * reach;
}

} // namespace

void look(const Wolf& wolf, const World& world, std::vector<Seen>& into)
{
    into.clear();

    // O CAO PRIMEIRO NA LISTA, e a ordem aqui nao e enfeite: com dois alvos
    // empatados na distancia, quem vier antes vence. E o cao roubar a atencao ja e
    // a prioridade do desenho — chegar perto de um lobo o traz atras de voce, e e
    // assim que se leva um lobo para longe do rebanho.
    if (world.dog != nullptr && withinSight(wolf.position, wolf.sight, world.dog->position, kDogRadius))
    {
        into.push_back(Seen{world.dog->position, kWolfDistraction, Role::Prey});
    }

    for (std::size_t i = 0; i < world.sheepCount; ++i)
    {
        const Sheep& sheep = world.flock[i];

        // Quem ja morreu nao e presa. A ovelha continua no vetor — o redil precisa
        // saber quantas EXISTIAM —, e e aqui que ela deixa de contar.
        if (!sheep.alive)
        {
            continue;
        }

        if (withinSight(wolf.position, wolf.sight, sheep.position, kSheepRadius))
        {
            // Roubo ZERO: uma ovelha nunca vence por importancia, so por estar
            // mais perto.
            into.push_back(Seen{sheep.position, 0.0f, Role::Prey});
        }
    }

    // O QUE ELE NAO ATRAVESSA. Entrou no degrau 05f-b, e ate ali ele nao via nada
    // disso: andava reto, entrava na arvore, e o `nudgeOut` do `Pasture` o jogava
    // pela tangente depois. Medido, era o empurrao dirigindo o lobo — **118
    // correcoes em 1800 passos**, contra ZERO da ovelha, que ja evitava.
    for (std::size_t i = 0; i < world.obstacleCount; ++i)
    {
        const Obstacle& obstacle = world.obstacles[i];
        if (withinSight(wolf.position, wolf.sight, obstacle.position, obstacle.radius))
        {
            into.push_back(Seen{obstacle.position, obstacle.radius, Role::Solid});
        }
    }
}

} // namespace fold::domain
