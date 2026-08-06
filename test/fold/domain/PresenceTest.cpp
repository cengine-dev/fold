#include <gtest/gtest.h>

#include "fold/domain/Presence.h"
#include "fold/domain/Wolf.h"

using fold::domain::Dog;
using fold::domain::flee;
using fold::domain::kSheepFleeSpeed;
using fold::domain::kStep;
using fold::domain::length;
using fold::domain::Sheep;
using fold::domain::Vec2;

TEST(PresenceTest, ASheepFarFromTheDogDoesNotMove)
{
    Dog   dog{{0.0f, 0.0f}};
    Sheep sheep{{500.0f, 0.0f}};

    flee(sheep, dog.position, dog.presence);

    EXPECT_FLOAT_EQ(sheep.position.x, 500.0f);
    EXPECT_FLOAT_EQ(sheep.position.y, 0.0f);
}

TEST(PresenceTest, TheEDGEOfThePresenceIsNotInsideIt)
{
    // Exatamente no alcance: nao se mexe. Sem isso, uma ovelha parada no limite
    // fugiria um pingo por quadro, para sempre — e a mesma escolha que a tabela,
    // a cacapa e o contato entre bolas do Cue fizeram.
    Dog   dog{{0.0f, 0.0f}};
    Sheep onTheEdge{{dog.presence, 0.0f}};

    flee(onTheEdge, dog.position, dog.presence);
    EXPECT_FLOAT_EQ(onTheEdge.position.x, dog.presence);

    Sheep justInside{{dog.presence - 0.01f, 0.0f}};
    flee(justInside, dog.position, dog.presence);
    EXPECT_GT(justInside.position.x, dog.presence - 0.01f);
}

TEST(PresenceTest, TheSheepFleesDirectlyAWAYFromTheDog)
{
    Dog   dog{{100.0f, 100.0f}};
    Sheep sheep{{130.0f, 140.0f}}; // 30, 40 -> distancia 50, dentro dos 60

    const Vec2 before = sheep.position;
    flee(sheep, dog.position, dog.presence);

    const Vec2 moved = sheep.position - before;

    // Andou na direcao 3:4, que e a linha que liga o cao a ovelha.
    EXPECT_NEAR(moved.y / moved.x, 40.0f / 30.0f, 1e-4f);
    EXPECT_GT(moved.x, 0.0f);
    EXPECT_GT(moved.y, 0.0f);
}

TEST(PresenceTest, TheSheepFleesAtTheSameSpeedNearOrFar)
{
    // A decisao contra a resposta gradual, escrita como teste.
    //
    // Fugir mais rapido quanto mais perto e a escolha comum, e foi recusada pelo
    // mesmo motivo que os boids: o jogador tem de conseguir PREVER o rebanho.
    // Com velocidade constante, o alcance e uma LINHA dura, e ele aprende
    // exatamente onde ela esta.
    Dog dog{{0.0f, 0.0f}};

    Sheep close{{5.0f, 0.0f}};
    Sheep almostOut{{dog.presence - 0.5f, 0.0f}};

    const float closeBefore = close.position.x;
    const float farBefore = almostOut.position.x;

    flee(close, dog.position, dog.presence);
    flee(almostOut, dog.position, dog.presence);

    EXPECT_NEAR(close.position.x - closeBefore, kSheepFleeSpeed * kStep, 1e-4f);
    EXPECT_NEAR(almostOut.position.x - farBefore, kSheepFleeSpeed * kStep, 1e-4f);
}

TEST(PresenceTest, TheSameRuleServesTheWolf)
{
    // A `flee` recebe um PONTO e um RAIO, e nao um `Dog`: o lobo espanta com o
    // mesmo mecanismo e outro alcance (`kWolfMenace`, maior que o do cao).
    //
    // Uma segunda funcao de fuga com o mesmo corpo seria a duplicacao que este
    // ecossistema mais persegue — e a generalizacao custou trocar dois
    // parametros.
    const Vec2 wolf{0.0f, 0.0f};

    Sheep outOfDogReach{{70.0f, 0.0f}}; // 70 > 60, longe do cao...
    Sheep sameSheep = outOfDogReach;

    flee(outOfDogReach, wolf, Dog{}.presence);              // ...com alcance de cao, nada
    flee(sameSheep, wolf, fold::domain::kWolfMenace);       // ...com alcance de lobo, corre

    EXPECT_FLOAT_EQ(outOfDogReach.position.x, 70.0f);
    EXPECT_GT(sameSheep.position.x, 70.0f);
}

TEST(PresenceTest, ABiggerPresenceReachesFarther)
{
    // O `presence` e ATRIBUTO do cao, e nao constante do jogo, porque ele e o
    // primeiro aprimoramento da lista (degrau 07).
    Dog   small{{0.0f, 0.0f}};
    Dog   big{{0.0f, 0.0f}};
    big.presence = 200.0f;

    Sheep outOfReach{{120.0f, 0.0f}};
    Sheep inReach = outOfReach;

    flee(outOfReach, small.position, small.presence);
    flee(inReach, big.position, big.presence);

    EXPECT_FLOAT_EQ(outOfReach.position.x, 120.0f);
    EXPECT_GT(inReach.position.x, 120.0f);
}

TEST(PresenceTest, ASheepStandingOnTheDogDoesNotExplode)
{
    // Nao ha direcao para fugir, e o jogo nao alcanca este estado (o cao nunca
    // encosta na ovelha). Ele so precisa nao produzir um vetor invalido.
    Dog   dog{{50.0f, 50.0f}};
    Sheep sheep{{50.0f, 50.0f}};

    flee(sheep, dog.position, dog.presence);

    EXPECT_FLOAT_EQ(sheep.position.x, 50.0f);
    EXPECT_FLOAT_EQ(sheep.position.y, 50.0f);
}
