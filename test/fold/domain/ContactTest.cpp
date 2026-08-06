#include <gtest/gtest.h>

#include "fold/domain/Contact.h"

using fold::domain::Circle;
using fold::domain::contact;
using fold::domain::length;

TEST(ContactTest, CirclesApartDoNotTouch)
{
    const auto hit = contact(Circle{{0.0f, 0.0f}, 10.0f}, Circle{{100.0f, 0.0f}, 10.0f});

    EXPECT_FALSE(hit.touching);
    EXPECT_FLOAT_EQ(hit.depth, 0.0f);
}

TEST(ContactTest, TOUCHINGIsNotOverlapping)
{
    // Exatamente a soma dos raios: nao conta. Sem isso, duas ovelhas paradas lado
    // a lado virariam um contato por quadro, para sempre — a mesma escolha que o
    // alcance da presenca fez.
    const auto hit = contact(Circle{{0.0f, 0.0f}, 10.0f}, Circle{{20.0f, 0.0f}, 10.0f});

    EXPECT_FALSE(hit.touching);
}

TEST(ContactTest, TheNormalPointsFromAToB)
{
    const auto hit = contact(Circle{{0.0f, 0.0f}, 10.0f}, Circle{{15.0f, 0.0f}, 10.0f});

    ASSERT_TRUE(hit.touching);
    EXPECT_FLOAT_EQ(hit.normal.x, 1.0f);
    EXPECT_FLOAT_EQ(hit.normal.y, 0.0f);
}

TEST(ContactTest, TheNormalIsAlwaysUnitLength)
{
    const auto hit = contact(Circle{{100.0f, 100.0f}, 10.0f}, Circle{{106.0f, 108.0f}, 10.0f});

    ASSERT_TRUE(hit.touching);
    EXPECT_NEAR(length(hit.normal), 1.0f, 1e-5f);
}

TEST(ContactTest, TheDepthIsHowMuchTheyOverlap)
{
    // 3:4:5 — os centros a 10 de distancia, raios somando 25: penetram 15.
    const auto hit = contact(Circle{{0.0f, 0.0f}, 15.0f}, Circle{{6.0f, 8.0f}, 10.0f});

    ASSERT_TRUE(hit.touching);
    EXPECT_NEAR(hit.depth, 15.0f, 1e-4f);
}

TEST(ContactTest, DifferentRadiiWorkTheSameWay)
{
    // O caso que este jogo tem e o Cue nao tinha: ovelha (9) contra arvore (17).
    // Uma API que so soubesse de circulos IGUAIS nao serviria aqui — e por isso a
    // assinatura leva dois `Circle`, e nao um raio comum.
    const auto hit = contact(Circle{{0.0f, 0.0f}, 17.0f}, Circle{{20.0f, 0.0f}, 9.0f});

    ASSERT_TRUE(hit.touching);
    EXPECT_NEAR(hit.depth, 6.0f, 1e-4f);
}

TEST(ContactTest, CoincidentCentresDoNotProduceAnInvalidNormal)
{
    // Nao ha direcao, entao nao ha resposta certa. Quem chama so precisa nao
    // receber um vetor invalido.
    const auto hit = contact(Circle{{50.0f, 50.0f}, 10.0f}, Circle{{50.0f, 50.0f}, 10.0f});

    EXPECT_FALSE(hit.touching);
    EXPECT_FLOAT_EQ(hit.normal.x, 0.0f);
    EXPECT_FLOAT_EQ(hit.normal.y, 0.0f);
}

TEST(ContactTest, SwappingTheArgumentsFlipsTheNormalAndKeepsTheDepth)
{
    const auto forward = contact(Circle{{0.0f, 0.0f}, 10.0f}, Circle{{15.0f, 0.0f}, 10.0f});
    const auto backward = contact(Circle{{15.0f, 0.0f}, 10.0f}, Circle{{0.0f, 0.0f}, 10.0f});

    EXPECT_FLOAT_EQ(forward.normal.x, -backward.normal.x);
    EXPECT_FLOAT_EQ(forward.depth, backward.depth);
}
