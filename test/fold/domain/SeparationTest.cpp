#include <gtest/gtest.h>

#include "fold/domain/Separation.h"
#include "fold/domain/Sheep.h" // kSheepRadius: o raio de quem se separa

using fold::domain::Circle;
using fold::domain::kSheepRadius;
using fold::domain::length;
using fold::domain::pushOut;
using fold::domain::separate;
using fold::domain::Vec2;

TEST(SeparationTest, SheepThatDoNotTouchAreLeftAlone)
{
    Vec2 a{0.0f, 0.0f};
    Vec2 b{200.0f, 0.0f};

    EXPECT_FALSE(separate(a, b, kSheepRadius));
    EXPECT_FLOAT_EQ(a.x, 0.0f);
    EXPECT_FLOAT_EQ(b.x, 200.0f);
}

TEST(SeparationTest, TheOverlapIsSplitEVENLYBetweenTwoSheep)
{
    // Metade para cada, porque elas sao iguais — nao ha razao para uma ceder
    // mais que a outra.
    Vec2 a{0.0f, 0.0f};
    Vec2 b{2.0f * kSheepRadius - 4.0f, 0.0f};

    ASSERT_TRUE(separate(a, b, kSheepRadius));

    EXPECT_FLOAT_EQ(a.x, -2.0f);
    EXPECT_FLOAT_EQ(b.x, 2.0f * kSheepRadius - 2.0f);
    EXPECT_NEAR(length(b - a), 2.0f * kSheepRadius, 1e-4f);
}

TEST(SeparationTest, SeparatingRestingSheepDoesNotSetThemMoving)
{
    // A separacao mexe em POSICAO, e nunca em velocidade — e a ovelha nem tem
    // velocidade. Se ela tivesse, um rebanho parado se espalharia sozinho.
    //
    // O teste guarda o que a estrutura ja garante: `separate` recebe posicoes, e
    // so.
    Vec2 a{0.0f, 0.0f};
    Vec2 b{5.0f, 0.0f};

    separate(a, b, kSheepRadius);

    EXPECT_NEAR(length(b - a), 2.0f * kSheepRadius, 1e-4f);
}

TEST(SeparationTest, PushOutMovesONLYTheOneGivenToIt)
{
    // A politica do obstaculo: a arvore nao anda. E a mesma funcao serve para o
    // cao bloqueado por uma ovelha — o que muda e quem esta em cada lado.
    const Circle tree{{0.0f, 0.0f}, 17.0f};
    Vec2         sheep{10.0f, 0.0f};

    ASSERT_TRUE(pushOut(sheep, kSheepRadius, tree));

    EXPECT_NEAR(sheep.x, 17.0f + kSheepRadius, 1e-4f);
    EXPECT_FLOAT_EQ(sheep.y, 0.0f);
    EXPECT_FLOAT_EQ(tree.center.x, 0.0f); // a arvore nao se mexeu
}

TEST(SeparationTest, PushOutLeavesItExactlyTOUCHINGAndNoFarther)
{
    // O vetor MINIMO: tira de dentro e para. Empurrar um pingo a mais seria uma
    // folga inventada, e ela apareceria como a ovelha "pulando" para fora.
    const Circle rock{{100.0f, 100.0f}, 10.0f};
    Vec2         sheep{103.0f, 104.0f};

    pushOut(sheep, kSheepRadius, rock);

    EXPECT_NEAR(length(sheep - rock.center), 10.0f + kSheepRadius, 1e-4f);
}

TEST(SeparationTest, SomethingAlreadyOutsideIsNotNudged)
{
    const Circle tree{{0.0f, 0.0f}, 17.0f};
    Vec2         sheep{500.0f, 0.0f};

    EXPECT_FALSE(pushOut(sheep, kSheepRadius, tree));
    EXPECT_FLOAT_EQ(sheep.x, 500.0f);
}
