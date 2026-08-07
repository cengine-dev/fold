#include <gtest/gtest.h>

#include "fold/domain/Dog.h"

using fold::domain::stride;
using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::kDogRadius;
using fold::domain::kSheepRadius;
using fold::domain::Sheep;
using fold::domain::kMaxStamina;
using fold::domain::kRunSpeed;
using fold::domain::kStep;
using fold::domain::kWalkSpeed;
using fold::domain::kWindedUntil;
using fold::domain::length;
using fold::domain::running;

namespace {

// Roda N passos com a mesma ordem. E a unidade em que este dominio pensa: o
// passo e fixo, entao "um segundo" e sessenta passos, sempre.
void run(Dog& dog, const Command& command, int steps)
{
    for (int i = 0; i < steps; ++i)
    {
        dog.position += stride(dog, command);
    }
}

// Corre ate acabar o folego. Nao serve rodar "muitos passos": um cao sem folego
// PARA de correr, e por isso ja comeca a se recuperar — segurar a corrida produz
// um CICLO (ver `HoldingRunProducesADutyCycle`), e um numero fixo de passos
// cairia num ponto qualquer dele.
void untilWinded(Dog& dog, int cap = 10000)
{
    int steps = 0;
    while (!dog.winded && steps < cap)
    {
        dog.position += stride(dog, Command{{1.0f, 0.0f}, true});
        ++steps;
    }
}

} // namespace

TEST(DogTest, ADogWithNoOrderDoesNotMove)
{
    Dog dog{{100.0f, 100.0f}};

    dog.position += stride(dog, Command{});

    EXPECT_FLOAT_EQ(dog.position.x, 100.0f);
    EXPECT_FLOAT_EQ(dog.position.y, 100.0f);
}

TEST(DogTest, TheDogWalksInTheDirectionGiven)
{
    Dog dog;

    dog.position += stride(dog, Command{{1.0f, 0.0f}, false});

    EXPECT_FLOAT_EQ(dog.position.x, kWalkSpeed * kStep);
    EXPECT_FLOAT_EQ(dog.position.y, 0.0f);
}

TEST(DogTest, TheDiagonalIsNotFaster)
{
    // O bug mais antigo dos jogos de oito direcoes: somar duas teclas da um
    // vetor de comprimento 1,41, e a diagonal anda 41% mais rapido. A
    // normalizacao mora no DOMINIO para que isso deixe de ser possivel aqui
    // dentro, em vez de depender de a cena lembrar.
    Dog straight;
    Dog diagonal;

    straight.position += stride(straight, Command{{1.0f, 0.0f}, false});
    diagonal.position += stride(diagonal, Command{{1.0f, 1.0f}, false});

    EXPECT_NEAR(length(diagonal.position), length(straight.position), 1e-4f);
}

TEST(DogTest, ALongerOrderIsNotAFasterOne)
{
    Dog normal;
    Dog exaggerated;

    normal.position += stride(normal, Command{{1.0f, 0.0f}, false});
    exaggerated.position += stride(exaggerated, Command{{1000.0f, 0.0f}, false});

    EXPECT_FLOAT_EQ(exaggerated.position.x, normal.position.x);
}

TEST(DogTest, RunningIsFasterThanWalking)
{
    Dog walker;
    Dog runner;

    walker.position += stride(walker, Command{{1.0f, 0.0f}, false});
    runner.position += stride(runner, Command{{1.0f, 0.0f}, true});

    EXPECT_FLOAT_EQ(walker.position.x, kWalkSpeed * kStep);
    EXPECT_FLOAT_EQ(runner.position.x, kRunSpeed * kStep);
    EXPECT_GT(runner.position.x, walker.position.x);
}

TEST(DogTest, RunningDrainsStaminaAndWalkingPutsItBack)
{
    Dog dog;

    run(dog, Command{{1.0f, 0.0f}, true}, 60); // um segundo correndo
    const float afterRunning = dog.stamina;
    EXPECT_LT(afterRunning, kMaxStamina);

    run(dog, Command{{1.0f, 0.0f}, false}, 60); // um segundo andando
    EXPECT_GT(dog.stamina, afterRunning);
}

TEST(DogTest, StandingStillAlsoRecovers)
{
    // Repor folego nao exige andar: parar e uma decisao valida, e a mais barata.
    Dog dog;
    dog.stamina = 10.0f;

    run(dog, Command{}, 60);

    EXPECT_GT(dog.stamina, 10.0f);
}

TEST(DogTest, StaminaNeverGoesAboveTheMaximum)
{
    Dog dog;

    run(dog, Command{}, 600);

    EXPECT_FLOAT_EQ(dog.stamina, kMaxStamina);
}

TEST(DogTest, ADogWithoutBreathJustWalks)
{
    Dog dog;

    untilWinded(dog);

    EXPECT_TRUE(dog.winded);
    EXPECT_FALSE(running(dog, Command{{1.0f, 0.0f}, true}));

    const float before = dog.position.x;
    dog.position += stride(dog, Command{{1.0f, 0.0f}, true}); // ainda PEDINDO corrida

    // `NEAR` e nao `FLOAT_EQ`: a posicao ja passou de 250, e a diferenca de dois
    // floats grandes carrega o erro deles — nao o do passo.
    EXPECT_NEAR(dog.position.x - before, kWalkSpeed * kStep, 1e-3f);
}

TEST(DogTest, AWindedDogCannotRunUntilItHasRecoveredTheThreshold)
{
    // ESTE e o teste do limiar, e ele existe para impedir um bug de VERDADE.
    //
    // Sem `kWindedUntil`, o cao sem folego alterna correr/andar a cada quadro:
    // um quadro repoe um pingo, o quadro seguinte gasta. O resultado nao seria
    // "correr devagar" — seria um solavanco, e o jogador nao teria como saber
    // que acabou. O limiar transforma "acabou" num ESTADO.
    Dog dog;
    untilWinded(dog);
    ASSERT_TRUE(dog.winded);

    // Um pingo de descanso NAO devolve a corrida.
    run(dog, Command{}, 6);
    ASSERT_LT(dog.stamina, kWindedUntil);
    EXPECT_TRUE(dog.winded);
    EXPECT_FALSE(running(dog, Command{{1.0f, 0.0f}, true}));

    // Descansar ate o limiar, sim.
    while (dog.stamina < kWindedUntil)
    {
        dog.position += stride(dog, Command{});
    }
    EXPECT_FALSE(dog.winded);
    EXPECT_TRUE(running(dog, Command{{1.0f, 0.0f}, true}));
}

TEST(DogTest, WantingToRunIsNotRunning)
{
    // `running()` responde sobre ESTE passo, e a cena depende disso para
    // desenhar. Se ela recalculasse a regra, seriam duas descricoes do mesmo
    // fato — e uma delas ficaria para tras.
    Dog dog;
    dog.stamina = 0.0f;
    dog.winded = true;

    EXPECT_FALSE(running(dog, Command{{1.0f, 0.0f}, true}));
    EXPECT_FALSE(running(dog, Command{{1.0f, 0.0f}, false}));
}

TEST(DogTest, HoldingRunProducesADutyCycle)
{
    // Segurar a corrida NAO trava o cao andando para sempre: sem folego ele para
    // de correr, e parar de correr ja e se recuperar. Ao cruzar `kWindedUntil`
    // ele volta a correr, e o ciclo recomeca.
    //
    // Isso e desejavel, e nao um acidente: **quem segura a tecla ganha um ciclo
    // medíocre; quem administra o folego ganha muito mais**, porque recuperar
    // ate o TOPO da uma corrida inteira em vez de um terco dela. E o degrau de
    // habilidade do movimento, e ele existe sem nenhuma regra dizendo isso.
    Dog dog;

    untilWinded(dog);
    ASSERT_TRUE(dog.winded);

    // Segurando a corrida, ele volta a correr sozinho...
    int steps = 0;
    while (dog.winded && steps < 10000)
    {
        dog.position += stride(dog, Command{{1.0f, 0.0f}, true});
        ++steps;
    }
    ASSERT_FALSE(dog.winded);
    EXPECT_TRUE(running(dog, Command{{1.0f, 0.0f}, true}));

    // ...mas com um terco do folego, e nao com o tanque cheio.
    EXPECT_LT(dog.stamina, kMaxStamina * 0.5f);
}

// --- portados do `SeparationTest`, que morreu com o `Separation.h` ---
//
// O modulo generico de colisao deixou de existir no degrau 05h-c: nao havia mais
// quem o chamasse alem desta regra, e ela e do CAO. As afirmacoes que sobreviveram
// sao as que falavam dela.

TEST(DogTest, ASheepFarAwayDoesNotMoveHim)
{
    Dog dog{{500.0f, 300.0f}};
    fold::domain::giveWay(dog, Sheep{{900.0f, 300.0f}});

    EXPECT_FLOAT_EQ(dog.position.x, 500.0f);
    EXPECT_FLOAT_EQ(dog.position.y, 300.0f);
}

TEST(DogTest, HeYieldsWHOLE_AndTheSheepNeverMoves)
{
    // A fronteira-titulo do jogo, e agora ela e uma frase de UM arquivo em vez de
    // um argumento passado a uma funcao generica: o cao move o rebanho pela
    // presenca e NUNCA pelo contato.
    const Sheep sheep{{500.0f, 300.0f}};
    Dog         dog{{500.0f + kSheepRadius, 300.0f}}; // bem dentro dela

    fold::domain::giveWay(dog, sheep);

    EXPECT_FLOAT_EQ(sheep.position.x, 500.0f); // ela nao andou um milimetro
    EXPECT_GT(dog.position.x, 500.0f + kSheepRadius);
}

TEST(DogTest, HeStopsEXACTLYTouching_AndNoFarther)
{
    // O vetor MINIMO: tira de dentro e para. Um pingo a mais seria uma folga
    // inventada, e ela apareceria como o cao "pulando" para longe da ovelha.
    const Sheep sheep{{500.0f, 300.0f}};
    Dog         dog{{503.0f, 304.0f}};

    fold::domain::giveWay(dog, sheep);

    EXPECT_NEAR(fold::domain::length(dog.position - sheep.position), kDogRadius + kSheepRadius, 1e-4f);
}
