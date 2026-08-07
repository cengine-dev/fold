#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/SheepSight.h"

using fold::domain::Dog;
using fold::domain::kSheepSight;
using fold::domain::kTreeRadius;
using fold::domain::kWolfMenace;
using fold::domain::Obstacle;
using fold::domain::Role;
using fold::domain::Seen;
using fold::domain::Sheep;
using fold::domain::World;
using fold::domain::Wolf;

namespace {

std::vector<Seen> seenBy(const Sheep& sheep, const World& world)
{
    std::vector<Seen> into;
    fold::domain::look(sheep, world, into);
    return into;
}

} // namespace

// --- o piso da vista, e ele nao e opcional ---

TEST(SheepSightTest, HerSIGHTMustReachFartherThanTheWorstThreat)
{
    // ESTE e o teste que o degrau 05e existe para escrever, porque o desenho
    // criou um segundo portao onde havia um.
    //
    // Antes, uma ameaca contava se estivesse dentro do ALCANCE dela (60 do cao, 82
    // do lobo). Agora ela precisa, antes disso, estar dentro da VISTA da ovelha. Se
    // a vista fosse menor, o lobo entraria no alcance dele **sem nunca entrar no
    // campo de visao dela** — e ela nao fugiria, sem que nada acusasse o erro.
    //
    // Um portao novo na frente de um portao antigo e a forma classica de anular
    // uma regra sem tocar nela.
    EXPECT_GT(kSheepSight, kWolfMenace);
}

TEST(SheepSightTest, WhatIsBeyondHerSightSimplyIsNotThere)
{
    const Sheep sheep{{500.0f, 300.0f}};
    const Dog   faraway{{500.0f + kSheepSight + 50.0f, 300.0f}};

    const World world{&faraway};

    EXPECT_TRUE(seenBy(sheep, world).empty());
}

TEST(SheepSightTest, SightIsMeasuredEDGEToEdge_NotCentreToCentre)
{
    // Uma arvore larga logo ali esta PERTO dela, mesmo com o tronco longe. Sem
    // isso, o que ela enxerga dependeria do tamanho da coisa vista — e uma pedra e
    // uma arvore na mesma posicao apareceriam ou nao conforme o raio.
    const Sheep sheep{{0.0f, 0.0f}};

    // O centro esta 10 unidades ALEM da vista; a borda esta bem dentro dela.
    const Obstacle wide{{kSheepSight + 10.0f, 0.0f}, kTreeRadius};
    const World    world{nullptr, nullptr, 0, nullptr, 0, &wide, 1};

    ASSERT_EQ(seenBy(sheep, world).size(), 1u);
}

TEST(SheepSightTest, ATameSheepStillSEESWhatSheDoesNotFearYet)
{
    // Vista e temperamento sao portoes DIFERENTES, e vale que sejam: ela enxerga o
    // cao muito antes de se importar com ele. Fundir os dois faria "mansa"
    // significar "cega", e a ovelha mansa deixaria de reagir ao lobo tambem.
    Sheep tame{{500.0f, 300.0f}};
    tame.temperament.alertness = 0.1f;

    const Dog   nearby{{560.0f, 300.0f}};
    const World world{&nearby};

    EXPECT_EQ(seenBy(tame, world).size(), 1u);
}

// --- especie vira PAPEL, e e aqui que isso acontece ---

TEST(SheepSightTest, TheDogAndTheWolfArriveAsTheSAMEROLE)
{
    // O cerebro nao sabe qual e qual, e nao precisa: medo e medo. O que os separa
    // e o alcance, que vem junto.
    const Sheep sheep{{500.0f, 300.0f}};
    const Dog   dog{{540.0f, 300.0f}};
    const Wolf  wolf{{460.0f, 300.0f}};

    const World       world{&dog, &wolf, 1};
    const std::vector seen = seenBy(sheep, world);

    ASSERT_EQ(seen.size(), 2u);
    EXPECT_EQ(seen[0].role, Role::Threat);
    EXPECT_EQ(seen[1].role, Role::Threat);

    // E o que os distingue e um NUMERO, nao um tipo.
    EXPECT_FLOAT_EQ(seen[0].radius, dog.presence);
    EXPECT_FLOAT_EQ(seen[1].radius, kWolfMenace);
}

TEST(SheepSightTest, TheDogsRangeComesFromTHEDOG_NotFromThisFile)
{
    // O alcance e ATRIBUTO dele, e cresce com os aprimoramentos do degrau 07. Se
    // este arquivo tivesse um 60 escrito, a melhoria nao chegaria a ovelha e
    // ninguem descobriria — seria o `kDogRadius` duplicado de novo, so que pior,
    // porque nao ha nada na tela que denuncie.
    const Sheep sheep{{500.0f, 300.0f}};

    Dog upgraded{{540.0f, 300.0f}};
    upgraded.presence = 175.0f;

    const World world{&upgraded};

    EXPECT_FLOAT_EQ(seenBy(sheep, world)[0].radius, 175.0f);
}

TEST(SheepSightTest, TreesRocksAndPostsAllArriveAsSOLID)
{
    // Nada aqui distingue um mourao de uma arvore: um redil que precisasse de
    // codigo proprio para bloquear seria um segundo mecanismo fazendo o trabalho
    // do primeiro.
    const Sheep    sheep{{500.0f, 300.0f}};
    const Obstacle around[] = {Obstacle{{520.0f, 300.0f}, kTreeRadius},
                               Obstacle{{480.0f, 300.0f}, 10.0f},
                               Obstacle{{500.0f, 320.0f}, 6.0f}};

    const World world{nullptr, nullptr, 0, nullptr, 0, around, 3};

    for (const Seen& thing : seenBy(sheep, world))
    {
        EXPECT_EQ(thing.role, Role::Solid);
    }
}

TEST(SheepSightTest, AnotherSheepArrivesAsKIN)
{
    // Chegou no degrau 05h, junto com o comportamento que o le — e por enquanto
    // esse comportamento e um so: nao passar por dentro dela.
    const std::vector<Sheep> flock{Sheep{{500.0f, 300.0f}}, Sheep{{520.0f, 300.0f}}};
    const World              world{nullptr, nullptr, 0, flock.data(), flock.size()};

    const auto seen = seenBy(flock[0], world);

    ASSERT_EQ(seen.size(), 1u);
    EXPECT_EQ(seen[0].role, fold::domain::Role::Kin);
    EXPECT_FLOAT_EQ(seen[0].position.x, 520.0f);
}

TEST(SheepSightTest, SheDoesNotSeeHERSELF)
{
    // A comparacao e de ENDERECO, e nao de posicao: duas ovelhas exatamente
    // sobrepostas dariam falso positivo — e esse e justamente o caso em que a
    // exclusao importa, porque ela se veria como um obstaculo em cima de si.
    const std::vector<Sheep> alone{Sheep{{500.0f, 300.0f}}};
    const World              world{nullptr, nullptr, 0, alone.data(), alone.size()};

    EXPECT_TRUE(seenBy(alone[0], world).empty());
}

TEST(SheepSightTest, ADEADNeighbourIsNotInTheWay)
{
    // Ela sai do caminho do rebanho no mesmo instante em que sai da contagem do
    // redil. Uma carcaca que bloqueasse seria um obstaculo que o jogador nao pode
    // remover — e ele ja pagou o preco de perde-la.
    std::vector<Sheep> flock{Sheep{{500.0f, 300.0f}}, Sheep{{520.0f, 300.0f}}};
    flock[1].alive = false;

    const World world{nullptr, nullptr, 0, flock.data(), flock.size()};

    EXPECT_TRUE(seenBy(flock[0], world).empty());
}
