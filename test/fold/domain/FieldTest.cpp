#include <gtest/gtest.h>

#include "fold/domain/Dog.h" // kDogRadius
#include "fold/domain/Field.h"
#include "fold/domain/Sheep.h"

using fold::domain::kDogRadius;
using fold::domain::heldInside;
using fold::domain::kFence;
using fold::domain::kFieldHeight;
using fold::domain::kFieldWidth;
using fold::domain::kSheepRadius;
using fold::domain::Vec2;

TEST(FieldTest, SomethingInsideIsNotMoved)
{
    Vec2 position{600.0f, 200.0f};

    position = heldInside(position, kSheepRadius, kFence);

    EXPECT_FLOAT_EQ(position.x, 600.0f);
    EXPECT_FLOAT_EQ(position.y, 200.0f);
}

TEST(FieldTest, EachFenceHoldsItsOwnSide)
{
    Vec2 left{-500.0f, 200.0f};
    Vec2 right{5000.0f, 200.0f};
    Vec2 top{600.0f, -500.0f};
    Vec2 bottom{600.0f, 5000.0f};

    left = heldInside(left, kSheepRadius, kFence);
    right = heldInside(right, kSheepRadius, kFence);
    top = heldInside(top, kSheepRadius, kFence);
    bottom = heldInside(bottom, kSheepRadius, kFence);

    EXPECT_FLOAT_EQ(left.x, kSheepRadius);
    EXPECT_FLOAT_EQ(right.x, kFieldWidth - kSheepRadius);
    EXPECT_FLOAT_EQ(top.y, kSheepRadius);
    EXPECT_FLOAT_EQ(bottom.y, kFieldHeight - kSheepRadius);
}

TEST(FieldTest, TheCornerIsTwoFencesAndTheOrderDoesNotMatter)
{
    // A razao de resolver EIXO A EIXO ser certo aqui, escrita como teste. O Cue
    // deixou a frase: "o erro nunca foi usar os eixos — foi usa-los quando a
    // normal nao e um deles". Quatro cercas perpendiculares tem normais que SAO
    // os eixos, e por isso as duas restricoes nao se falam.
    Vec2 together{-100.0f, -100.0f};
    Vec2 onlyX{-100.0f, 200.0f};
    Vec2 onlyY{600.0f, -100.0f};

    together = heldInside(together, kSheepRadius, kFence);
    onlyX = heldInside(onlyX, kSheepRadius, kFence);
    onlyY = heldInside(onlyY, kSheepRadius, kFence);

    EXPECT_FLOAT_EQ(together.x, onlyX.x);
    EXPECT_FLOAT_EQ(together.y, onlyY.y);
}

TEST(FieldTest, TheFenceHOLDS_ItDoesNotBounce)
{
    // A cerca nao devolve ninguem: ela segura. Uma ovelha prensada contra ela
    // PARA — e usar isso a favor e a primeira tatica que o jogo ensina.
    Vec2 position{-500.0f, 200.0f};

    position = heldInside(position, kSheepRadius, kFence);
    const float first = position.x;

    position = heldInside(position, kSheepRadius, kFence);

    EXPECT_FLOAT_EQ(position.x, first);
}

TEST(FieldTest, ABiggerBodyStopsFartherFromTheFence)
{
    Vec2 sheep{-500.0f, 200.0f};
    Vec2 dog{-500.0f, 200.0f};

    sheep = heldInside(sheep, kSheepRadius, kFence);
    dog = heldInside(dog, kDogRadius, kFence);

    EXPECT_LT(sheep.x, dog.x);
}
