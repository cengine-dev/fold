#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/Hunt.h"

using fold::domain::chooseTarget;
using fold::domain::Dog;
using fold::domain::kWolfDistraction;
using fold::domain::Sheep;
using fold::domain::Wolf;

TEST(HuntTest, AWolfWithNothingToChaseFindsNothing)
{
    const Wolf wolf{{500.0f, 200.0f}};
    const Dog  dog{{5000.0f, 200.0f}};

    EXPECT_FALSE(chooseTarget(wolf, dog, {}).found);
}

TEST(HuntTest, ItGoesForTheNEARESTSheep)
{
    const Wolf                wolf{{500.0f, 200.0f}};
    const Dog                 dog{{5000.0f, 200.0f}};
    const std::vector<Sheep>  flock{Sheep{{900.0f, 200.0f}}, Sheep{{560.0f, 200.0f}},
                                   Sheep{{700.0f, 200.0f}}};

    const auto prey = chooseTarget(wolf, dog, flock);

    ASSERT_TRUE(prey.found);
    EXPECT_FALSE(prey.isDog);
    EXPECT_EQ(prey.sheep, 1u);
}

TEST(HuntTest, ADEADSheepIsNotPrey)
{
    // A mais proxima esta morta: ele passa por cima dela e vai na seguinte. Sem
    // isso, um lobo ficaria mastigando um cadaver enquanto o rebanho pasta ao
    // lado.
    const Wolf         wolf{{500.0f, 200.0f}};
    const Dog          dog{{5000.0f, 200.0f}};
    std::vector<Sheep> flock{Sheep{{560.0f, 200.0f}}, Sheep{{700.0f, 200.0f}}};
    flock[0].alive = false;

    const auto prey = chooseTarget(wolf, dog, flock);

    ASSERT_TRUE(prey.found);
    EXPECT_EQ(prey.sheep, 1u);
}

TEST(HuntTest, ADogCloseEnoughSTEALSTheWolfsAttention)
{
    // ESTA e a decisao de desenho do degrau.
    //
    // O lobo nao foge do cao (viraria decoracao) e nao o ignora (o jogador nao
    // teria ferramenta nenhuma antes das habilidades). Ele **troca de alvo** — e
    // com isso o cao continua tendo uma ferramenta so, a POSICAO.
    const Wolf               wolf{{500.0f, 200.0f}};
    const Dog                dog{{500.0f + kWolfDistraction - 5.0f, 200.0f}};
    const std::vector<Sheep> flock{Sheep{{520.0f, 200.0f}}}; // MAIS perto que o cao

    const auto prey = chooseTarget(wolf, dog, flock);

    ASSERT_TRUE(prey.found);
    EXPECT_TRUE(prey.isDog) << "a ovelha estava mais perto, e mesmo assim o cao tem prioridade";
}

TEST(HuntTest, ADogTooFarDoesNotDistractIt)
{
    const Wolf               wolf{{500.0f, 200.0f}};
    const Dog                dog{{500.0f + kWolfDistraction + 5.0f, 200.0f}};
    const std::vector<Sheep> flock{Sheep{{900.0f, 200.0f}}};

    const auto prey = chooseTarget(wolf, dog, flock);

    ASSERT_TRUE(prey.found);
    EXPECT_FALSE(prey.isDog);
}

TEST(HuntTest, TheEDGEOfTheDistractionIsNotInsideIt)
{
    // Mesma escolha de sempre: encostar no limite nao conta.
    const Wolf               wolf{{500.0f, 200.0f}};
    const Dog                dog{{500.0f + kWolfDistraction, 200.0f}};
    const std::vector<Sheep> flock{Sheep{{900.0f, 200.0f}}};

    EXPECT_FALSE(chooseTarget(wolf, dog, flock).isDog);
}

TEST(HuntTest, WithEveryoneDeadItComesForTheDogAnyway)
{
    // Sem ovelha viva e com o cao longe, nao ha presa — e o lobo fica onde esta.
    // Nao e um caso do jogo (uma fase sem ovelhas viva acaba), mas o dominio
    // precisa nao inventar um alvo.
    const Wolf         wolf{{500.0f, 200.0f}};
    const Dog          dog{{5000.0f, 200.0f}};
    std::vector<Sheep> flock{Sheep{{560.0f, 200.0f}}};
    flock[0].alive = false;

    EXPECT_FALSE(chooseTarget(wolf, dog, flock).found);
}

TEST(HuntTest, TheChoiceHasNoMEMORY)
{
    // O lobo nao tem maquina de estados: a mesma situacao devolve a mesma
    // escolha, sempre. Um inimigo que decide pelo que aconteceu ANTES e um
    // inimigo que o jogador nao consegue prever — e e a mesma razao que recusou
    // boids na ovelha.
    const Wolf               wolf{{500.0f, 200.0f}};
    const Dog                near{{540.0f, 200.0f}};
    const Dog                far{{5000.0f, 200.0f}};
    const std::vector<Sheep> flock{Sheep{{900.0f, 200.0f}}};

    EXPECT_TRUE(chooseTarget(wolf, near, flock).isDog);
    EXPECT_FALSE(chooseTarget(wolf, far, flock).isDog);
    EXPECT_TRUE(chooseTarget(wolf, near, flock).isDog); // e volta atras sem hesitar
}
