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

    // 5. NAO EXISTE MAIS.
    //
    //    Aqui moravam duas passadas: a separacao entre ovelhas (metade cada) e a
    //    correcao que as tirava das arvores depois. As duas morreram no degrau
    //    05h, e a razao e a mesma: **a ovelha passou a evitar a vizinha**, e com
    //    isso deixou de existir qualquer coisa no passo que a mova sem ela ter
    //    escolhido.
    //
    //    A separacao era a ultima. Enquanto ela existia, a correcao contra as
    //    arvores tinha de existir junto — duas ovelhas se acomodando podiam
    //    empurrar uma para dentro de um tronco. Sem uma, a outra nao tem o que
    //    consertar.
    //
    //    O que garantia isto agora e uma AFIRMACAO, e nao um empurrao:
    //    `NOBODYEverEndsAStepInsideAnything`. Se o evitar tiver um buraco, e um
    //    teste que aponta para ele.
    //
    //    (O cao continua sendo corrigido nas passadas 2 e 3, e vai continuar para
    //    sempre: ele nao tem cerebro. Quem o dirige e o jogador.)

    // 6. OS LOBOS. Eles vem DEPOIS de todo mundo ter se acomodado, e por isso
    //    cacam o mundo como ele ficou — a mesma razao de o cao andar antes das
    //    ovelhas: perseguir a posicao do quadro anterior seria perseguir um
    //    fantasma.
    for (Wolf& wolf : m_wolves)
    {
        look(wolf, world, m_seen);

        const Hunt chase = hunt(wolf, Perception{m_seen.data(), m_seen.size(), world.fence});
        if (!chase.found)
        {
            continue; // nao sobrou ninguem para cacar
        }

        wolf.position += chase.move;

        // NAO HA CORRECAO NENHUMA DEPOIS DISTO, e e a diferenca que o degrau
        // 05f-b comprou. O lobo decidiu para onde ir sabendo onde estao as arvores
        // e a cerca, e **nada mais no passo o move** — nao ha quem o empurre.
        //
        // Ate aqui havia tres linhas aqui: uma que o tirava das arvores, uma que o
        // separava de outro lobo (com fator ZERO, ou seja, nada) e o grampeamento
        // da cerca. Medido depois do aperto, as tres nunca disparavam. Elas nao
        // eram rede de seguranca — eram codigo morto que PARECIA rede.
        //
        // A travessia entre lobos continua sendo a decisao de sempre (dois lobos se
        // atravessam), e agora ela e uma ausencia de verdade: nao ha nada para
        // ligar. Quando alguem quiser lobos solidos entre si, o lugar e a percepcao
        // deles — `Role::Solid` para o vizinho —, e nao um empurrao aqui.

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
