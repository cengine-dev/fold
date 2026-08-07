#include "fold/domain/Pasture.h"

#include <utility>

#include "fold/domain/Field.h"
#include "fold/domain/Graze.h"
#include "fold/domain/Separation.h"
#include "fold/domain/SheepBrain.h"
#include "fold/domain/SheepSight.h"
#include "fold/domain/WolfBrain.h"
#include "fold/domain/WolfSight.h"

namespace fold::domain {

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
            m_dog.position += nudgeOut(m_dog.position, kDogRadius,
                                       Circle{sheep.position, kSheepRadius}, kDogYieldsToSheep);
        }
    }

    // 3. E pelos obstaculos, que sao a restricao DURA e por isso vem por ultimo.
    for (const Obstacle& obstacle : m_obstacles)
    {
        m_dog.position += nudgeOut(m_dog.position, kDogRadius,
                                   Circle{obstacle.position, obstacle.radius}, kDogYieldsToSolid);
    }

    // 4. AS OVELHAS DECIDEM.
    //
    //    O mundo e montado UMA vez por passo e nao tem dono nem opiniao: ele e a
    //    lista crua do que existe. Cada ovelha tira dali o pedaco que ENXERGA,
    //    pelo filtro dela — que usa os atributos dela e e quem sabe traduzir
    //    especie em papel.
    //
    //    Este arquivo nao sabe o que um lobo significa para uma ovelha. Ele
    //    sequencia; quem sabe e ela.
    const World world{&m_dog,          m_wolves.data(),    m_wolves.size(),
                      m_flock.data(),  m_flock.size(),     m_obstacles.data(),
                      m_obstacles.size(), &kFence};

    for (Sheep& sheep : m_flock)
    {
        if (!sheep.alive)
        {
            continue;
        }

        look(sheep, world, m_seen);

        const Perception around{m_seen.data(), m_seen.size(), world.fence};

        // UM comportamento, UM deslocamento — e SEM ramo. Nao existe caminho em
        // que dois movimentos se somem, nem em que nenhum aconteca; a promessa
        // do degrau 02 (dentro do alcance, a resposta a presenca e exatamente a
        // fuga) deixou de depender de o chamador lembrar de nada.
        const Decision decision = decide(sheep, around);

        sheep.position += decision.move;
        sheep.wander = decision.wander;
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
                // Os DOIS deslocamentos saem do mesmo estado anterior. Aplicar um
                // antes de calcular o outro faria a segunda ovelha responder a uma
                // posicao que a primeira ja mudou — e a metade deixaria de ser
                // metade. Isto e ordenacao, e ordenacao e o trabalho deste arquivo.
                const Vec2 before = m_flock[i].position;

                m_flock[i].position += nudgeOut(before, kSheepRadius,
                                                Circle{m_flock[j].position, kSheepRadius},
                                                kSheepYieldsToSheep);
                m_flock[j].position += nudgeOut(m_flock[j].position, kSheepRadius,
                                                Circle{before, kSheepRadius}, kSheepYieldsToSheep);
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
            sheep.position += nudgeOut(sheep.position, kSheepRadius,
                                       Circle{obstacle.position, obstacle.radius},
                                       kSheepYieldsToSolid);
        }
    }

    // 6. OS LOBOS. Eles vem DEPOIS de todo mundo ter se acomodado, e por isso
    //    cacam o mundo como ele ficou — a mesma razao de o cao andar antes das
    //    ovelhas: perseguir a posicao do quadro anterior seria perseguir um
    //    fantasma.
    for (Wolf& wolf : m_wolves)
    {
        look(wolf, world, m_seen);

        const Hunt chase = hunt(wolf, Perception{m_seen.data(), m_seen.size()});
        if (!chase.found)
        {
            continue; // nao sobrou ninguem para cacar
        }

        wolf.position += chase.move;

        // A arvore segura o lobo como segura qualquer um: ele cede inteiro.
        for (const Obstacle& obstacle : m_obstacles)
        {
            wolf.position += nudgeOut(wolf.position, kWolfRadius,
                                      Circle{obstacle.position, obstacle.radius}, kWolfYieldsToSolid);
        }

        // E OUTRO LOBO nao o segura, porque `kWolfYieldsToWolf` e zero: dois lobos
        // se atravessam. Ate o degrau 05d isso era uma AUSENCIA — o passo
        // simplesmente nao tinha estas linhas, e ninguem conseguia notar que a
        // travessia tinha sido escolhida. Agora e um numero que da para trocar.
        for (const Wolf& other : m_wolves)
        {
            if (&other != &wolf)
            {
                wolf.position += nudgeOut(wolf.position, kWolfRadius,
                                          Circle{other.position, kWolfRadius}, kWolfYieldsToWolf);
            }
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
