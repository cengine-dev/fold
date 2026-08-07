#include <cmath>

#include <gtest/gtest.h>

#include "fold/domain/Graze.h"
#include "fold/domain/Pasture.h"
#include "fold/domain/SheepBrain.h"

using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::grazing;
using fold::domain::kGrazeSpeed;
using fold::domain::kSheepFleeSpeed;
using fold::domain::kStep;
using fold::domain::length;
using fold::domain::Pasture;
using fold::domain::Sheep;
using fold::domain::Perception;
using fold::domain::Vec2;

namespace {

/// Um passo de deriva.
///
/// O `graze()` morreu no degrau 05d: o deslocamento do pasto virou uma das
/// respostas do `decide()`, e nao mais uma funcao que o `Pasture` tinha de
/// lembrar de chamar no ramo certo. As afirmacoes deste arquivo continuam as
/// mesmas — o que mudou e que agora elas passam pelo cerebro, que e por onde o
/// jogo passa.
void drift(Sheep& sheep)
{
    const auto decision = decide(sheep, Perception{});
    sheep.position += decision.move;
    sheep.wander = decision.wander;
}

} // namespace

TEST(GrazeTest, ASheepThatGrazesMovesSlowly)
{
    Sheep sheep = grazing({500.0f, 200.0f}, 0);

    const Vec2 before = sheep.position;
    drift(sheep);

    EXPECT_NEAR(length(sheep.position - before), kGrazeSpeed * kStep, 1e-4f);
}

TEST(GrazeTest, GrazingIsATENTHOfFleeing)
{
    // O numero e escolhido para ser visivel sem ser um evento: a ovelha se mexe,
    // e nada do que ela faz sozinha disputa atencao com o que o cao faz.
    EXPECT_NEAR(kGrazeSpeed * 10.0f, kSheepFleeSpeed, 1.0f);
}

TEST(GrazeTest, TheDirectionTURNS_ItIsNotAStraightLine)
{
    // Girar e o que torna a deriva LIMITADA. Uma direcao fixa levaria toda ovelha
    // ate a cerca e a deixaria la, e o pasto viraria uma moldura de ovelhas.
    Sheep sheep = grazing({500.0f, 200.0f}, 0);

    const float first = sheep.wander;
    for (int i = 0; i < 120; ++i)
    {
        drift(sheep);
    }

    EXPECT_NE(sheep.wander, first);
}

TEST(GrazeTest, TheDriftIsBOUNDED_ItComesBack)
{
    // Consequencia do giro: cada ovelha traca um arco e volta. Em quatro minutos
    // ela nao esta a quatro minutos de distancia — esta no proprio circulo.
    Sheep       sheep = grazing({500.0f, 200.0f}, 0);
    const Vec2  start = sheep.position;
    float       farthest = 0.0f;

    for (int i = 0; i < 60 * 240; ++i)
    {
        drift(sheep);
        const float away = length(sheep.position - start);
        farthest = away > farthest ? away : farthest;
    }

    // Quatro minutos a 7 u/s dariam 1680 unidades em linha reta — mais que o
    // pasto inteiro. O arco a mantem num raio pequeno.
    EXPECT_LT(farthest, 300.0f);
}

TEST(GrazeTest, TwoSheepDriftDIFFERENTLY)
{
    // E o que faz o rebanho se abrir com o tempo em vez de marchar em bloco — e a
    // razao de o jogador ter de voltar e re-arrumar.
    Sheep first = grazing({500.0f, 200.0f}, 0);
    Sheep second = grazing({500.0f, 200.0f}, 1);

    for (int i = 0; i < 300; ++i)
    {
        drift(first);
        drift(second);
    }

    EXPECT_GT(length(second.position - first.position), 20.0f);
}

TEST(GrazeTest, TheDriftIsDETERMINISTIC)
{
    // Sem gerador nenhum: o "sorteio" e uma conta sobre o indice. A suite precisa
    // poder repetir uma cena inteira, e um passo com RNG dentro tornaria "a mesma
    // situacao da o mesmo resultado" uma frase falsa.
    Sheep once = grazing({500.0f, 200.0f}, 3);
    Sheep twice = grazing({500.0f, 200.0f}, 3);

    for (int i = 0; i < 500; ++i)
    {
        drift(once);
        drift(twice);
    }

    EXPECT_FLOAT_EQ(once.position.x, twice.position.x);
    EXPECT_FLOAT_EQ(once.position.y, twice.position.y);
}

TEST(GrazeTest, NeighboursInTheListDoNotTurnTheSameWay)
{
    // Se todas curvassem para o mesmo lado, a deriva viraria uma correnteza — o
    // rebanho inteiro migrando junto para um canto do pasto.
    const Sheep even = grazing({0.0f, 0.0f}, 2);
    const Sheep odd = grazing({0.0f, 0.0f}, 3);

    EXPECT_NE(even.wanderTurn, 0.0f);
    EXPECT_NE(odd.wanderTurn, 0.0f);
    EXPECT_LT(even.wanderTurn * odd.wanderTurn, 0.0f); // sinais opostos
}

// --- a regra que protege a promessa do degrau 02 ---

TEST(GrazeTest, AFleeingSheepDoesNOTAlsoGraze)
{
    // ESTE e o teste que protege a promessa do degrau 02.
    //
    // O jogo prometeu que o alcance e uma LINHA DURA: de um lado nada acontece, do
    // outro a ovelha vai embora a exatamente 70. Se a deriva se somasse a fuga, a
    // resposta a presenca passaria a depender de onde cada ovelha estava no
    // proprio ciclo — e o jogador perderia a unica coisa que consegue aprender com
    // precisao.
    //
    // O cao esta parado e a ovelha, dentro do alcance: ela deve andar EXATAMENTE a
    // velocidade de fuga, e nem um pingo a mais.
    Dog dog{{500.0f, 200.0f}};

    Pasture pasture(dog, {grazing({530.0f, 200.0f}, 0)});

    const Vec2 before = pasture.sheep(0).position;
    pasture.step(Command{});
    const float moved = length(pasture.sheep(0).position - before);

    EXPECT_NEAR(moved, kSheepFleeSpeed * kStep, 1e-4f);
    EXPECT_LT(moved, (kSheepFleeSpeed + kGrazeSpeed) * kStep - 1e-4f);
}

TEST(GrazeTest, ASheepLeftAloneInThePastureDrifts)
{
    // E a outra metade: fora do alcance, ela nao fica congelada.
    Pasture pasture(Dog{{100.0f, 200.0f}}, {grazing({900.0f, 300.0f}, 0)});

    const Vec2 before = pasture.sheep(0).position;
    for (int i = 0; i < 120; ++i)
    {
        pasture.step(Command{});
    }

    EXPECT_GT(length(pasture.sheep(0).position - before), 5.0f);
}

TEST(GrazeTest, ADEADSheepDoesNotGraze)
{
    Pasture pasture(Dog{{100.0f, 200.0f}}, {grazing({900.0f, 300.0f}, 0)});
    pasture.sheep(0).alive = false;

    const Vec2 before = pasture.sheep(0).position;
    for (int i = 0; i < 120; ++i)
    {
        pasture.step(Command{});
    }

    EXPECT_FLOAT_EQ(pasture.sheep(0).position.x, before.x);
    EXPECT_FLOAT_EQ(pasture.sheep(0).position.y, before.y);
}

TEST(GrazeTest, GrazingSheepStillRespectTheFenceAndEachOther)
{
    // A deriva passa pelas MESMAS passadas de sempre: ela nao e um atalho que
    // escapa da separacao nem da cerca.
    Pasture pasture(Dog{{600.0f, 200.0f}},
                    {grazing({20.0f, 20.0f}, 0), grazing({24.0f, 22.0f}, 1)});

    for (int i = 0; i < 600; ++i)
    {
        pasture.step(Command{});
    }

    const auto& flock = pasture.flock();
    EXPECT_GE(length(flock[1].position - flock[0].position), 2.0f * fold::domain::kSheepRadius - 0.5f);
    EXPECT_GE(flock[0].position.x, fold::domain::kSheepRadius - 1e-3f);
    EXPECT_GE(flock[0].position.y, fold::domain::kSheepRadius - 1e-3f);
}
