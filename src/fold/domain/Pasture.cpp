#include "fold/domain/Pasture.h"

#include <utility>

#include "fold/domain/Field.h"
#include "fold/domain/Graze.h"
#include "fold/domain/Hunt.h"
#include "fold/domain/Separation.h"
#include "fold/domain/SheepBrain.h"

namespace fold::domain {
namespace {

/// O raio do cao. Ele existe so para o cao ser BLOQUEADO — o cao nunca empurra,
/// e nunca e empurrado por ninguem que nao seja solido.
inline constexpr float kDogRadius = 11.0f;

} // namespace

Pasture::Pasture(Dog dog, std::vector<Sheep> sheep, std::vector<Obstacle> obstacles, Pen pen,
                 std::vector<Wolf> wolves)
    : m_dog(dog), m_flock(std::move(sheep)), m_obstacles(std::move(obstacles)), m_pen(pen),
      m_wolves(std::move(wolves))
{
}

Pasture::Report Pasture::step(const Command& command)
{
    Report report;

    // 1. O CAO ANDA.
    advance(m_dog, command);

    // 2. E e BLOQUEADO pelas ovelhas. So ele cede — a ovelha nao e empurrada, e
    //    isso e o que mantem a fronteira-titulo de pe: o cao nunca move nada, ele
    //    so nao atravessa.
    for (const Sheep& sheep : m_flock)
    {
        if (sheep.alive)
        {
            pushOut(m_dog.position, kDogRadius, Circle{sheep.position, kSheepRadius});
        }
    }

    // 3. E pelos obstaculos, que sao a restricao DURA e por isso vem por ultimo.
    for (const Obstacle& obstacle : m_obstacles)
    {
        pushOut(m_dog.position, kDogRadius, Circle{obstacle.position, obstacle.radius});
    }

    // 4. AS OVELHAS DECIDEM.
    //
    //    A lista de ameacas e montada UMA vez por passo, e nao uma por ovelha:
    //    ela e a mesma para todas, e o cerebro so a percorre.
    //
    //    O cao e os lobos entram nela do mesmo jeito, com raios diferentes — o
    //    cerebro nao sabe qual e qual, e nao precisa: medo e medo, e a diferenca
    //    entre os dois ja esta na distancia.
    std::vector<Threat> threats;
    threats.reserve(m_wolves.size() + 1);
    threats.push_back(Threat{m_dog.position, m_dog.presence});
    for (const Wolf& wolf : m_wolves)
    {
        threats.push_back(Threat{wolf.position, kWolfMenace});
    }

    const Perception around{threats.data(), threats.size()};

    for (Sheep& sheep : m_flock)
    {
        if (!sheep.alive)
        {
            continue;
        }

        const Decision decision = decide(sheep, around);

        // UM comportamento, UM deslocamento. As duas coisas nunca se somam: e a
        // regra que protege a promessa do degrau 02 (dentro do alcance, a
        // resposta a presenca e exatamente a fuga) e a que vai valer para os
        // comportamentos que ainda nao existem.
        switch (decision.behaviour)
        {
        case Behaviour::Fleeing:
            sheep.position += decision.move;
            break;
        case Behaviour::Grazing:
            graze(sheep);
            break;
        }
    }

    // 5. E se acomodam: primeiro entre si, depois fora das arvores.
    for (std::size_t i = 0; i + 1 < m_flock.size(); ++i)
    {
        if (!m_flock[i].alive)
        {
            continue;
        }

        for (std::size_t j = i + 1; j < m_flock.size(); ++j)
        {
            if (m_flock[j].alive)
            {
                separate(m_flock[i].position, m_flock[j].position, kSheepRadius);
            }
        }
    }

    for (Sheep& sheep : m_flock)
    {
        if (!sheep.alive)
        {
            continue;
        }

        for (const Obstacle& obstacle : m_obstacles)
        {
            pushOut(sheep.position, kSheepRadius, Circle{obstacle.position, obstacle.radius});
        }
    }

    // 6. OS LOBOS. Eles vem DEPOIS de todo mundo ter se acomodado, e por isso
    //    cacam o mundo como ele ficou — a mesma razao de o cao andar antes das
    //    ovelhas: perseguir a posicao do quadro anterior seria perseguir um
    //    fantasma.
    for (Wolf& wolf : m_wolves)
    {
        const Prey prey = chooseTarget(wolf, m_dog, m_flock);
        if (!prey.found)
        {
            continue; // nao sobrou ninguem para cacar
        }

        wolf.position += normalized(prey.position - wolf.position) * (kWolfSpeed * kStep);

        // A arvore segura o lobo como segura qualquer um. Ele nao contorna, e o
        // veto ao pathfinding ganha o QUARTO caso.
        for (const Obstacle& obstacle : m_obstacles)
        {
            pushOut(wolf.position, kWolfRadius, Circle{obstacle.position, obstacle.radius});
        }
        keepInside(wolf.position, kWolfRadius);

        // Encostou, mordeu. Sem recarga, e por segundo: assim nao ha estado
        // nenhum no lobo, e o jogador le a ameaca pela DISTANCIA em vez de por um
        // relogio invisivel.
        if (contact(Circle{wolf.position, kWolfRadius}, Circle{m_dog.position, kDogRadius}).touching)
        {
            report.damageTaken += hurt(m_dog, kWolfDamagePerSecond * kStep);
        }

        for (Sheep& sheep : m_flock)
        {
            if (!sheep.alive)
            {
                continue;
            }

            if (contact(Circle{wolf.position, kWolfRadius}, Circle{sheep.position, kSheepRadius}).touching)
            {
                sheep.alive = false;
                ++report.sheepLost;
            }
        }
    }

    // 7. E a CERCA por ultimo de tudo: sair do pasto nao e opcao para ninguem,
    //    nem por um quadro.
    keepInside(m_dog.position, kDogRadius);
    for (Sheep& sheep : m_flock)
    {
        if (sheep.alive)
        {
            keepInside(sheep.position, kSheepRadius);
        }
    }

    return report;
}

std::size_t Pasture::penned() const
{
    std::size_t count = 0;
    for (const Sheep& sheep : m_flock)
    {
        if (sheep.alive && inside(m_pen, sheep.position))
        {
            ++count;
        }
    }
    return count;
}

std::size_t Pasture::alive() const
{
    std::size_t count = 0;
    for (const Sheep& sheep : m_flock)
    {
        if (sheep.alive)
        {
            ++count;
        }
    }
    return count;
}

bool Pasture::allPenned() const
{
    return penned() == alive();
}

} // namespace fold::domain
