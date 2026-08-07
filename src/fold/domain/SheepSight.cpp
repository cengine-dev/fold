#include "fold/domain/SheepSight.h"

namespace fold::domain {
namespace {

/// Esta coisa esta dentro da vista dela?
///
/// A conta mede de BORDA a borda, e nao de centro a centro: uma arvore larga a
/// dois passos de distancia esta perto dela, mesmo com o tronco longe. Sem isso, o
/// que ela ve dependeria do tamanho da coisa vista.
[[nodiscard]] bool withinSight(const Vec2 eye, const float sight, const Vec2 what, const float radius)
{
    const float reach = sight + radius;
    return lengthSquared(what - eye) < reach * reach;
}

} // namespace

void look(const Sheep& sheep, const World& world, std::vector<Seen>& into)
{
    into.clear();

    const float sight = sheep.temperament.sight;

    // O CAO. O alcance que entra aqui e a presenca DELE, e nao um numero deste
    // arquivo — ela e atributo do cao e cresce com os aprimoramentos do degrau 07.
    if (world.dog != nullptr && withinSight(sheep.position, sight, world.dog->position, kDogRadius))
    {
        into.push_back(Seen{world.dog->position, world.dog->presence, Role::Threat, kDogRank});
    }

    // OS LOBOS, com o alcance deles. O cerebro nao vai saber qual e qual.
    for (std::size_t i = 0; i < world.wolfCount; ++i)
    {
        const Wolf& wolf = world.wolves[i];
        if (withinSight(sheep.position, sight, wolf.position, kWolfRadius))
        {
            into.push_back(Seen{wolf.position, kWolfMenace, Role::Threat, kWolfRank});
        }
    }

    // AS VIZINHAS, desde o degrau 05h.
    //
    // Ela se desvia delas em vez de ser acomodada depois — e foi isso que matou a
    // separacao do `Pasture`, que era a ultima coisa no passo que movia uma ovelha
    // sem ela ter escolhido.
    //
    // **Ela nao ve a si mesma**, e a comparacao e de ENDERECO: comparar posicao
    // daria falso positivo com duas ovelhas exatamente sobrepostas, que e
    // justamente o caso em que a exclusao importa.
    for (std::size_t i = 0; i < world.sheepCount; ++i)
    {
        const Sheep& other = world.flock[i];

        // Uma ovelha morta nao atrapalha ninguem: ela sai do caminho do rebanho no
        // mesmo instante em que sai da contagem do redil.
        if (&other == &sheep || !other.alive)
        {
            continue;
        }

        if (withinSight(sheep.position, sight, other.position, kSheepRadius))
        {
            // O posto nao vale para `Kin` (fica no padrao); o que ela publica e o
            // `heading`, e ele e o ultimo campo — ver a nota na `Seen`.
            Seen kin;
            kin.position = other.position;
            kin.radius = kSheepRadius;
            kin.role = Role::Kin;
            kin.heading = other.bolting;
            into.push_back(kin);
        }
    }

    // O QUE NAO SE ATRAVESSA. Arvores, pedras e mouroes entram iguais — um redil
    // que precisasse de codigo proprio para bloquear seria um segundo mecanismo
    // fazendo o trabalho do primeiro.
    for (std::size_t i = 0; i < world.obstacleCount; ++i)
    {
        const Obstacle& obstacle = world.obstacles[i];
        if (withinSight(sheep.position, sight, obstacle.position, obstacle.radius))
        {
            into.push_back(Seen{obstacle.position, obstacle.radius, Role::Solid});
        }
    }
}

} // namespace fold::domain
