#include <gtest/gtest.h>

#include "fold/domain/Dog.h"   // kDogYieldsToSheep
#include "fold/domain/Separation.h"
#include "fold/domain/Sheep.h" // kSheepRadius, kSheepYields*

using fold::domain::Circle;
using fold::domain::kDogRadius;
using fold::domain::kDogYieldsToSheep;
using fold::domain::kDogYieldsToSolid;
using fold::domain::kSheepRadius;
using fold::domain::length;
using fold::domain::nudgeOut;
using fold::domain::Vec2;

// --- o mecanismo ---

TEST(SeparationTest, SheepThatDoNotTouchAreLeftAlone)
{
    const Vec2 sheep{0.0f, 0.0f};
    const Vec2 far{200.0f, 0.0f};

    const Vec2 nudge = nudgeOut(sheep, kSheepRadius, Circle{far, kSheepRadius}, 0.5f);

    EXPECT_FLOAT_EQ(nudge.x, 0.0f);
    EXPECT_FLOAT_EQ(nudge.y, 0.0f);
}

TEST(SeparationTest, ItReturnsTheDisplacementAndMovesNOTHING)
{
    // A mudanca do degrau 05d, num teste: antes esta funcao escrevia na posicao
    // que recebia, e por isso conseguia dirigir a ovelha sem que ninguem tivesse
    // decidido isso. Agora ela responde, e quem escreve e o passo.
    const Vec2   sheep{10.0f, 0.0f};
    const Circle tree{{0.0f, 0.0f}, 17.0f};

    const Vec2 nudge = nudgeOut(sheep, kSheepRadius, tree, kDogYieldsToSolid);

    EXPECT_FLOAT_EQ(sheep.x, 10.0f);      // a ovelha nao andou
    EXPECT_FLOAT_EQ(tree.center.x, 0.0f); // a arvore tampouco
    EXPECT_NEAR(nudge.x, 17.0f + kSheepRadius - 10.0f, 1e-4f);
}

TEST(SeparationTest, ItIsTheMINIMUMVectorAndNoFarther)
{
    // Tira de dentro e para. Um pingo a mais seria uma folga inventada, e ela
    // apareceria como a ovelha "pulando" para fora.
    const Circle rock{{100.0f, 100.0f}, 10.0f};
    const Vec2   sheep{103.0f, 104.0f};

    const Vec2 settled = sheep + nudgeOut(sheep, kSheepRadius, rock, kDogYieldsToSolid);

    EXPECT_NEAR(length(settled - rock.center), 10.0f + kSheepRadius, 1e-4f);
}

// --- a POLITICA, que agora tem numero e dono ---

TEST(SeparationTest, HALFEachIsStillTheMechanism_EvenWithNoCallerLeft)
{
    // A politica de "metade cada" nao existe mais no jogo: a ovelha passou a evitar
    // a vizinha no degrau 05h, e a separacao morreu com o `kSheepYieldsToSheep`.
    //
    // O MECANISMO continua correto e continua testado, porque ele nao e da ovelha:
    // e a conta que responde "quanto ando para sair de dentro, se eu absorver esta
    // fracao". Quem a usa hoje e o cao; quem a usar amanha vai encontrar a mesma
    // resposta.
    const Vec2 a{0.0f, 0.0f};
    const Vec2 b{2.0f * kSheepRadius - 4.0f, 0.0f};

    const Vec2 pushA = nudgeOut(a, kSheepRadius, Circle{b, kSheepRadius}, 0.5f);
    const Vec2 pushB = nudgeOut(b, kSheepRadius, Circle{a, kSheepRadius}, 0.5f);

    EXPECT_FLOAT_EQ(pushA.x, -2.0f);
    EXPECT_FLOAT_EQ(pushB.x, 2.0f);
    EXPECT_NEAR(length((b + pushB) - (a + pushA)), 2.0f * kSheepRadius, 1e-4f);
}

TEST(SeparationTest, WHOLEAgainstASolid)
{
    // A arvore nao e um ator: ela nao cede nada, e quem sai inteiro e quem chegou.
    ASSERT_FLOAT_EQ(kDogYieldsToSolid, 1.0f);

    const Circle tree{{0.0f, 0.0f}, 17.0f};
    const Vec2   sheep{10.0f, 0.0f};

    const Vec2 settled = sheep + nudgeOut(sheep, kSheepRadius, tree, kDogYieldsToSolid);

    EXPECT_NEAR(settled.x, 17.0f + kSheepRadius, 1e-4f);
}

TEST(SeparationTest, TheDogYieldsWHOLEToASheep_ItNeverPushesHer)
{
    // A fronteira-titulo do jogo, agora como NUMERO em vez de como escolha de
    // argumentos dentro do `Pasture`. O cao move o rebanho pela presenca e nunca
    // pelo contato — e nao existe `kSheepYieldsToDog` nenhum para ela ceder.
    ASSERT_FLOAT_EQ(kDogYieldsToSheep, 1.0f);
}

TEST(SeparationTest, TheShareScalesTheDisplacementAndNothingElse)
{
    // A propriedade que torna o parametro seguro: ele muda QUANTO, e nunca PARA
    // ONDE. Meia cessao e exatamente meio caminho da cessao inteira, na mesma
    // direcao — senao "metade cada" nao seria metade de coisa nenhuma.
    const Circle tree{{0.0f, 0.0f}, 17.0f};
    const Vec2   sheep{8.0f, 6.0f};

    const Vec2 whole = nudgeOut(sheep, kSheepRadius, tree, 1.0f);
    const Vec2 half = nudgeOut(sheep, kSheepRadius, tree, 0.5f);

    EXPECT_NEAR(half.x, whole.x * 0.5f, 1e-4f);
    EXPECT_NEAR(half.y, whole.y * 0.5f, 1e-4f);
}
