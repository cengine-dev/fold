#include <cmath>
#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/Dog.h" // kStep
#include "fold/domain/Obstacle.h" // kTreeRadius
#include "fold/domain/WolfBrain.h"
#include "fold/domain/WolfSight.h"

using fold::domain::Dog;
using fold::domain::hunt;
using fold::domain::kStep;
using fold::domain::kTreeRadius;
using fold::domain::kWolfDistraction;
using fold::domain::kWolfRadius;
using fold::domain::stalking;
using fold::domain::kWolfSpeed;
using fold::domain::length;
using fold::domain::Perception;
using fold::domain::Role;
using fold::domain::Seen;
using fold::domain::Sheep;
using fold::domain::Vec2;
using fold::domain::Wolf;
using fold::domain::World;

namespace {

[[nodiscard]] Perception seeing(const std::vector<Seen>& things)
{
    return {things.data(), things.size()};
}

/// Uma cena montada pelo filtro de verdade, e nao a mao.
///
/// Os testes de ESCOLHA usam `seeing()` com a lista escrita a mao, porque o que
/// eles afirmam e a regra. Os que usam isto afirmam a outra metade: que o filtro
/// produz o que a regra espera.
[[nodiscard]] std::vector<Seen> seenBy(const Wolf& wolf, const World& world)
{
    std::vector<Seen> into;
    fold::domain::look(wolf, world, into);
    return into;
}

/// Uma ovelha, como o lobo a ve: roubo ZERO — so vence por proximidade.
[[nodiscard]] Seen prey(const Vec2 where)
{
    return Seen{where, 0.0f, Role::Prey};
}

/// O cao, como o lobo o ve.
[[nodiscard]] Seen dogAt(const Vec2 where)
{
    return Seen{where, kWolfDistraction, Role::Prey};
}

} // namespace

// --- portados do `HuntTest`, que morreu com o `Hunt.h` ---
//
// O cerebro absorveu a escolha de alvo. As afirmacoes sao as mesmas; o que mudou
// e que nenhuma delas fala mais em ESPECIE — o cao virou "uma presa que rouba de
// 90", e a ovelha, "uma que nao rouba".

TEST(WolfBrainTest, AWolfWithNothingToChaseFindsNothing)
{
    const Wolf wolf{{500.0f, 200.0f}};

    EXPECT_FALSE(hunt(wolf, Perception{}).found);
}

TEST(WolfBrainTest, ItGoesForTheNEARESTPrey)
{
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> flock{prey({900.0f, 200.0f}), prey({560.0f, 200.0f}),
                                  prey({700.0f, 200.0f})};

    const auto chase = hunt(wolf, seeing(flock));

    ASSERT_TRUE(chase.found);
    EXPECT_FLOAT_EQ(chase.target.x, 560.0f);
}

TEST(WolfBrainTest, ADEADSheepIsNotPrey)
{
    // A mais proxima esta morta: ele passa por cima dela e vai na seguinte. Sem
    // isso, um lobo ficaria mastigando um cadaver enquanto o rebanho pasta ao lado.
    //
    // A regra saiu do cerebro e foi para o FILTRO — quem ja morreu nao chega a ser
    // percebido. E o corte de sempre: o cerebro decide entre o que existe para ele,
    // e o que existe para ele e outra pergunta.
    const Wolf         wolf{{500.0f, 200.0f}};
    std::vector<Sheep> flock{Sheep{{560.0f, 200.0f}}, Sheep{{700.0f, 200.0f}}};
    flock[0].alive = false;

    const World world{nullptr, nullptr, 0, flock.data(), flock.size()};
    const auto  seen = seenBy(wolf, world);

    ASSERT_EQ(seen.size(), 1u);
    EXPECT_FLOAT_EQ(hunt(wolf, seeing(seen)).target.x, 700.0f);
}

TEST(WolfBrainTest, PreyThatSTEALSBeatsPreyThatIsCloser)
{
    // ESTA e a decisao de desenho do degrau 05: o lobo nao foge do cao (viraria
    // decoracao) e nao o ignora (o jogador ficaria sem ferramenta antes das
    // habilidades). Ele **troca de alvo** — e o cao continua tendo uma ferramenta
    // so, a POSICAO.
    //
    // O que mudou no 05f e a forma: era um `if` sobre o cao, virou uma comparacao
    // entre numeros. Cabe agora uma presa que roube de 200, ou um cao cujo roubo
    // suba com um aprimoramento, sem tocar no cerebro.
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> around{prey({520.0f, 200.0f}), // MAIS perto
                                   dogAt({500.0f + kWolfDistraction - 5.0f, 200.0f})};

    const auto chase = hunt(wolf, seeing(around));

    ASSERT_TRUE(chase.found);
    EXPECT_NEAR(chase.target.x, 500.0f + kWolfDistraction - 5.0f, 1e-3f)
        << "a ovelha estava mais perto, e mesmo assim quem rouba tem prioridade";
}

TEST(WolfBrainTest, OutOfItsStealingRangeItIsJustAnotherPrey)
{
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> around{prey({900.0f, 200.0f}),
                                   dogAt({500.0f + kWolfDistraction + 5.0f, 200.0f})};

    // O cao continua sendo o mais PROXIMO, entao ele vence — mas por distancia, e
    // nao por prioridade. E o que o teste seguinte separa.
    EXPECT_NEAR(hunt(wolf, seeing(around)).target.x, 500.0f + kWolfDistraction + 5.0f, 1e-3f);
}

TEST(WolfBrainTest, ADogTooFarLosesToACloserSheep)
{
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> around{prey({560.0f, 200.0f}),
                                   dogAt({500.0f + kWolfDistraction + 5.0f, 200.0f})};

    EXPECT_FLOAT_EQ(hunt(wolf, seeing(around)).target.x, 560.0f);
}

TEST(WolfBrainTest, TheEDGEOfTheStealingRangeIsNotInsideIt)
{
    // Mesma escolha de sempre: encostar no limite nao conta. Sem isso, um cao
    // parado exatamente a 90 alternaria de status a cada quadro.
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> around{prey({520.0f, 200.0f}),
                                   dogAt({500.0f + kWolfDistraction, 200.0f})};

    EXPECT_FLOAT_EQ(hunt(wolf, seeing(around)).target.x, 520.0f); // a ovelha, mais perto
}

TEST(WolfBrainTest, WithNoPreyLeftItStandsStill)
{
    // Nao e um caso do jogo (uma fase sem ovelha viva acaba), mas o dominio precisa
    // nao inventar um alvo.
    const Wolf wolf{{500.0f, 200.0f}};

    const auto chase = hunt(wolf, Perception{});

    EXPECT_FALSE(chase.found);
    EXPECT_FLOAT_EQ(chase.move.x, 0.0f);
    EXPECT_FLOAT_EQ(chase.move.y, 0.0f);
}

TEST(WolfBrainTest, WithTheFlockGONEItComesForTheDogFromANYWHERE)
{
    // # A UNICA mudanca de comportamento do degrau 05f, e ela foi acidental
    //
    // O 05f prometeu nao mexer em comportamento, e mexeu aqui — a suite nao pegou,
    // e o defeito foi notado relendo a regra antiga contra a nova. Fica escrito
    // porque uma mudanca silenciosa e pior que uma mudanca errada.
    //
    // Antes: a escolha de alvo so considerava o cao DENTRO dos 90 de distracao.
    // Sem ovelha viva e com o cao longe, ela devolvia "nao ha presa" e o lobo
    // ficava parado.
    //
    // Agora: o cao e presa como qualquer outra, e o filtro o entrega enquanto ele
    // estiver na vista (que cobre o pasto inteiro). Sem ovelha viva, ele vem —
    // venha de onde vier.
    //
    // **Manteve-se de proposito**, por duas razoes. A primeira e de desenho: a
    // prioridade do cao e uma decisao, e decisao mora no cerebro; entregar o cao
    // so quando ele ja venceu seria a regra escondida no FILTRO, que e o erro que
    // o degrau 05d passou inteiro consertando. A segunda e que o estado nao existe
    // no jogo: `allPenned()` responde `true` com o rebanho vazio, entao a fase
    // acaba no mesmo passo em que a ultima ovelha morre.
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> onlyTheDog{dogAt({5000.0f, 200.0f})};

    const auto chase = hunt(wolf, seeing(onlyTheDog));

    EXPECT_TRUE(chase.found);
    EXPECT_GT(chase.move.x, 0.0f);
}

TEST(WolfBrainTest, TheChoiceHasNoMEMORY)
{
    // O lobo nao tem maquina de estados: a mesma situacao devolve a mesma escolha,
    // sempre. Um inimigo que decide pelo que aconteceu ANTES e um inimigo que o
    // jogador nao consegue prever — mesma razao que recusou boids na ovelha.
    //
    // E e o que torna a distracao uma TATICA: chegar perto funciona toda vez, e
    // parar de chegar perto para de funcionar na hora.
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> close{prey({900.0f, 200.0f}), dogAt({540.0f, 200.0f})};
    const std::vector<Seen> away{prey({900.0f, 200.0f}), dogAt({5000.0f, 200.0f})};

    EXPECT_FLOAT_EQ(hunt(wolf, seeing(close)).target.x, 540.0f);
    EXPECT_FLOAT_EQ(hunt(wolf, seeing(away)).target.x, 900.0f);
    EXPECT_FLOAT_EQ(hunt(wolf, seeing(close)).target.x, 540.0f); // e volta sem hesitar
}

// --- o que o cerebro acrescentou ---

TEST(WolfBrainTest, ItMovesAtItsOwnSpeed_TowardsThePrey)
{
    // O deslocamento saiu do `Pasture` e veio para ca: ate o degrau 05f a escolha
    // de alvo morava numa funcao e o passo que a seguia estava escrito inline no
    // laco do pasto, a tres linhas de distancia. Eram meia decisao em cada lugar.
    const Wolf wolf{{500.0f, 200.0f}};

    const std::vector<Seen> flock{prey({500.0f, 260.0f})};

    const auto chase = hunt(wolf, seeing(flock));

    EXPECT_NEAR(length(chase.move), kWolfSpeed * kStep, 1e-4f);
    EXPECT_NEAR(chase.move.x, 0.0f, 1e-4f);
    EXPECT_GT(chase.move.y, 0.0f);
}

TEST(WolfBrainTest, ItGoesAROUNDASolid_AndTheOldTestDidNotDoItsJob)
{
    // # Um teste que existia para cair, e nao caiu
    //
    // No degrau 05f havia aqui um `ItDoesNotSeeSOLIDS_AndThatIsTheDEBTOfThisStep`,
    // escrito para **cair no dia em que alguem desse olhos ao lobo** e obrigar a
    // decisao. Esse dia chegou no 05f-b, e ele passou verde.
    //
    // A razao: ele montava uma percepcao so com presas. Nunca houve um solido nela
    // para o lobo ignorar — ele afirmava a ausencia de um comportamento numa cena
    // onde o comportamento nao tinha como aparecer.
    //
    // > **Um teste que descreve uma divida precisa CONTER a divida.**
    //
    // Mesma familia do "verde depois de acrescentar nao e verde por causa do que se
    // acrescentou" (05b) e do "um teste montado no eixo de simetria testa a
    // simetria" (05e). Tres formas do mesmo erro: o cenario nao continha o que a
    // afirmacao dizia medir.
    const Wolf wolf{{500.0f, 200.0f}};

    // A presa esta bem atras da arvore, e a arvore, encostada nele.
    const std::vector<Seen> around{prey({700.0f, 200.0f}),
                                   Seen{{500.0f + kWolfRadius + kTreeRadius - 1.0f, 200.0f},
                                        kTreeRadius, Role::Solid}};

    const auto chase = hunt(wolf, seeing(around));

    ASSERT_TRUE(chase.found);
    EXPECT_NEAR(chase.move.x, 0.0f, 1e-4f);     // nao entra no tronco
    EXPECT_GT(std::abs(chase.move.y), 0.5f);    // contorna
    EXPECT_NEAR(length(chase.move), kWolfSpeed * kStep, 1e-4f); // na velocidade cheia
}

TEST(WolfBrainTest, TwoWolvesRoundATreeOnOPPOSITESides)
{
    // O desempate e o `bias`, e ele existe pelo mesmo motivo pratico que a deriva
    // da ovelha: sem numeros diferentes, dois lobos contornam sempre pelo mesmo
    // lado e a matilha vira fila.
    const Wolf first = stalking({500.0f, 200.0f}, 0);
    const Wolf second = stalking({500.0f, 200.0f}, 1);

    const std::vector<Seen> around{prey({700.0f, 200.0f}),
                                   Seen{{500.0f + kWolfRadius + kTreeRadius - 1.0f, 200.0f},
                                        kTreeRadius, Role::Solid}};

    EXPECT_LT(hunt(first, seeing(around)).move.y * hunt(second, seeing(around)).move.y, 0.0f);
}
