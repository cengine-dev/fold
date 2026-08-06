#include <gtest/gtest.h>

#include "fold/domain/Pasture.h"
#include "fold/domain/Presence.h"

using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::kSheepFleeSpeed;
using fold::domain::length;
using fold::domain::Pasture;
using fold::domain::Sheep;

namespace {

void run(Pasture& pasture, const Command& command, int steps)
{
    for (int i = 0; i < steps; ++i)
    {
        pasture.step(command);
    }
}

} // namespace

TEST(PastureTest, ADogAloneJustWalks)
{
    Pasture pasture(Dog{{0.0f, 0.0f}}, {});

    run(pasture, Command{{1.0f, 0.0f}, false}, 60);

    EXPECT_GT(pasture.dog().position.x, 0.0f);
}

TEST(PastureTest, TheSheepReactsToWhereTheDogSTOPPED)
{
    // A razao de o cao andar ANTES das ovelhas, num teste.
    //
    // Se a ordem fosse invertida, a ovelha estaria fugindo da posicao do quadro
    // ANTERIOR — e num jogo cuja mecanica inteira e "onde eu estou", reagir ao
    // lugar errado por um quadro e a diferenca entre a regra ser legivel e ser
    // aproximada.
    //
    // Aqui o cao comeca FORA do alcance e entra nele com o proprio passo: se as
    // ovelhas fossem primeiro, esta ovelha nao se mexeria neste passo.
    Dog dog{{0.0f, 0.0f}};

    // A um passo de andar para dentro do alcance.
    const float justOutside = dog.presence + (fold::domain::kWalkSpeed * fold::domain::kStep * 0.5f);
    Pasture     pasture(dog, {Sheep{{justOutside, 0.0f}}});

    pasture.step(Command{{1.0f, 0.0f}, false});

    EXPECT_GT(pasture.sheep(0).position.x, justOutside);
}

TEST(PastureTest, AWalkingDogLOSESGroundOnASheep)
{
    // ESTE e o teste que explica por que a estamina existe.
    //
    // Andar (55) e mais lento que a fuga (70). Entao, com a ovelha ja em
    // alcance, andar atras dela AUMENTA a distancia — e o rebanho nunca chega ao
    // redil so andando. Nenhuma regra diz isso; ela sai da relacao entre dois
    // numeros.
    Dog     dog{{0.0f, 0.0f}};
    Pasture pasture(dog, {Sheep{{30.0f, 0.0f}}});

    const float before = pasture.sheep(0).position.x - pasture.dog().position.x;
    run(pasture, Command{{1.0f, 0.0f}, false}, 30);
    const float after = pasture.sheep(0).position.x - pasture.dog().position.x;

    EXPECT_GT(after, before);
}

TEST(PastureTest, ARunningDogGAINSOnIt)
{
    // A outra metade: correr (95) e mais rapido que a fuga (70). O rebanho so
    // anda de verdade com folego gasto — e e por isso que o folego e o recurso
    // central do jogo desde o primeiro segundo.
    Dog     dog{{0.0f, 0.0f}};
    Pasture pasture(dog, {Sheep{{30.0f, 0.0f}}});

    const float before = pasture.sheep(0).position.x - pasture.dog().position.x;
    run(pasture, Command{{1.0f, 0.0f}, true}, 30);
    const float after = pasture.sheep(0).position.x - pasture.dog().position.x;

    EXPECT_LT(after, before);
}

TEST(PastureTest, RunningKeepsTheSheepInREACH_ItDoesNotPushHarder)
{
    // Uma consequencia da fuga com velocidade CONSTANTE que so aparece medindo.
    //
    // Correr **nao empurra mais forte**: dentro do alcance a ovelha anda 70, seja
    // qual for a velocidade do cao. O que a corrida compra e TEMPO — andando, o
    // cao perde terreno, a ovelha sai do alcance e PARA; correndo, ela nao sai.
    //
    // Este teste custou TRES versoes, e cada erro ensinou uma coisa:
    //
    // - 60 passos com a ovelha perto: EMPATE EXATO — ela estava em alcance nos
    //   dois casos, e a fuga tem velocidade constante;
    // - 300 passos: INVERTIDO — a essa altura o cao que corre ja tinha
    //   ULTRAPASSADO a ovelha e a mandado de volta (ver o teste seguinte);
    // - e o terceiro erro foi de MODELO, e mudou uma constante do jogo: andando,
    //   a ovelha nao "escapa e para" — ela cavalga a BORDA do alcance e vai sendo
    //   empurrada na velocidade do cao. Ver `kWalkSpeed`.
    Pasture walking(Dog{{0.0f, 0.0f}}, {Sheep{{55.0f, 0.0f}}});
    Pasture sprinting(Dog{{0.0f, 0.0f}}, {Sheep{{55.0f, 0.0f}}});

    run(walking, Command{{1.0f, 0.0f}, false}, 60);
    run(sprinting, Command{{1.0f, 0.0f}, true}, 60);

    EXPECT_GT(sprinting.sheep(0).position.x, walking.sheep(0).position.x + 20.0f);
}

TEST(PastureTest, ADogThatRunsTOOFARSendsTheSheepBACK)
{
    // O outro lado da mesma moeda, e um erro que o jogador vai cometer: o cao
    // corre mais rapido do que a ovelha foge, entao ele ALCANCA. Passando dela, a
    // direcao "para longe do cao" inverte, e a ovelha volta por onde veio.
    //
    // Isso e comportamento, e nao bug — mas ele expoe um buraco que o degrau 03
    // vai fechar: hoje o cao ATRAVESSA a ovelha, porque nao ha contato entre os
    // dois. A correcao certa nao e o cao empurrar (isso mataria a
    // fronteira-titulo): e o cao ser BLOQUEADO por ela. Ser bloqueado nao e
    // empurrar — e vai reforcar a licao do teste seguinte, porque impede
    // atravessar o rebanho em linha reta.
    Pasture pasture(Dog{{0.0f, 0.0f}}, {Sheep{{30.0f, 0.0f}}});

    // O ponto mais distante acontece no meio do caminho, e nao no fim — medir so
    // as pontas nao veria a volta.
    float farthest = pasture.sheep(0).position.x;
    for (int i = 0; i < 240; ++i)
    {
        pasture.step(Command{{1.0f, 0.0f}, true});
        farthest = pasture.sheep(0).position.x > farthest ? pasture.sheep(0).position.x : farthest;
    }

    EXPECT_LT(pasture.sheep(0).position.x, farthest - 10.0f); // voltou, e nao pouco
}

TEST(PastureTest, TheFlockHoldsTOGETHERWhenThePressureComesFromFAR)
{
    // ESTE e o achado do degrau, e ele CORRIGE uma afirmacao que o plano deste
    // jogo fazia antes da primeira linha.
    //
    // O plano dizia que a coesao "cai de graca" — que ovelhas empurradas pelo
    // mesmo cao vao para o mesmo lado, e por isso a terceira regra dos boids nao
    // precisaria existir. **Isso e verdade so a DISTANCIA.**
    //
    // A razao e geometrica: as ovelhas fogem cada uma pela SUA linha ate o cao. De
    // longe essas linhas sao quase paralelas e o rebanho anda junto; de perto elas
    // se abrem em leque, e o rebanho se rasga. Nenhuma quantidade de presenca
    // conserta isso.
    //
    // > **A coesao nao e de graca: ela e comprada com DISTANCIA.** E por isso que
    // > pastoreio de verdade se faz de longe, em arcos largos — e e o jogador quem
    // > fornece a coesao, com a propria posicao. A fronteira-titulo fazendo
    // > exatamente o que promete.
    //
    // Aqui o teste isola so a geometria: UM passo, o mesmo par de ovelhas, o cao
    // longe e o cao perto.
    Dog farDog{{50.0f, 150.0f}};  // ~55 de distancia, na beira do alcance
    Dog closeDog{{50.0f, 110.0f}}; // ~16 de distancia

    Pasture fromFar(farDog, {Sheep{{44.0f, 95.0f}}, Sheep{{56.0f, 95.0f}}});
    Pasture fromClose(closeDog, {Sheep{{44.0f, 95.0f}}, Sheep{{56.0f, 95.0f}}});

    constexpr float kSpread = 12.0f;

    fromFar.step(Command{});
    fromClose.step(Command{});

    const float openedFar = length(fromFar.sheep(1).position - fromFar.sheep(0).position) - kSpread;
    const float openedClose = length(fromClose.sheep(1).position - fromClose.sheep(0).position) - kSpread;

    EXPECT_GT(openedClose, openedFar * 2.0f);
}

TEST(PastureTest, StandingINTHEMIDDLETearsTheFlockApart)
{
    // ESTE e o achado do degrau, e ele DERRUBA uma afirmacao que o plano deste
    // jogo fazia antes da primeira linha.
    //
    // O caso extremo do teste anterior: com o cao ENTRE as duas, as direcoes de
    // fuga apontam para lados opostos, e o rebanho se rasga ao meio.
    //
    // E o erro que o jogador vai cometer, e o que ele tem de desaprender.
    Dog     dog{{50.0f, 100.0f}};
    Pasture pasture(dog, {Sheep{{35.0f, 90.0f}}, Sheep{{65.0f, 90.0f}}});

    const float before = length(pasture.sheep(1).position - pasture.sheep(0).position);
    run(pasture, Command{}, 45); // parado no meio delas
    const float after = length(pasture.sheep(1).position - pasture.sheep(0).position);

    EXPECT_GT(after, before * 2.0f);
}

TEST(PastureTest, ASheepOutOfReachIsNotDisturbedByTheOthersFleeing)
{
    // Ainda nao ha separacao entre ovelhas (degrau 03): quem esta fora do
    // alcance do cao nao se mexe, nem que a vizinha passe por cima dela. Este
    // teste vai MUDAR no degrau 03, e e bom que ele exista para mostrar o que
    // mudou.
    Dog     dog{{0.0f, 0.0f}};
    Pasture pasture(dog, {Sheep{{30.0f, 0.0f}}, Sheep{{400.0f, 0.0f}}});

    run(pasture, Command{{1.0f, 0.0f}, true}, 60);

    EXPECT_FLOAT_EQ(pasture.sheep(1).position.x, 400.0f);
}
