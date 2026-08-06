#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/Obstacle.h"
#include "fold/domain/Pasture.h"
#include "fold/domain/Presence.h"

using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::kSheepFleeSpeed;
using fold::domain::kSheepRadius;
using fold::domain::kTreeRadius;
using fold::domain::Obstacle;
using fold::domain::length;
using fold::domain::Pasture;
using fold::domain::Sheep;
using fold::domain::Vec2;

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

TEST(PastureTest, TheDogIsBLOCKEDByASheepAndNeverPassesThroughIt)
{
    // No degrau 02 este teste existia ao contrario: ele DOCUMENTAVA o buraco —
    // o cao corria mais rapido que a fuga, alcancava a ovelha, ATRAVESSAVA e a
    // mandava de volta pelo outro lado.
    //
    // O conserto nao foi o cao empurrar (isso mataria a fronteira-titulo): foi o
    // cao ser BLOQUEADO. Ser bloqueado nao e empurrar — a ovelha continua se
    // movendo so pela propria decisao de fugir, e o cao apenas nao atravessa.
    Pasture pasture(Dog{{0.0f, 0.0f}}, {Sheep{{30.0f, 0.0f}}});

    constexpr float kMinimum = 11.0f + kSheepRadius; // raio do cao + da ovelha

    for (int i = 0; i < 600; ++i)
    {
        pasture.step(Command{{1.0f, 0.0f}, true});
        ASSERT_GE(length(pasture.sheep(0).position - pasture.dog().position), kMinimum - 1e-3f)
            << "o cao entrou dentro da ovelha no passo " << i;
    }

    // E a ovelha continua a frente dele, e nao atras.
    EXPECT_GT(pasture.sheep(0).position.x, pasture.dog().position.x);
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
    Dog farDog{{50.0f, 150.0f}};   // ~56 de distancia, na beira do alcance
    Dog closeDog{{50.0f, 115.0f}}; // ~22, o mais perto que ele consegue chegar

    // 20 de distancia entre elas: mais que os 18 do contato, para que a
    // separacao do degrau 03 nao entre na conta e o teste meca so a GEOMETRIA
    // DA FUGA, que e o que ele afirma.
    constexpr float kSpread = 20.0f;

    Pasture fromFar(farDog, {Sheep{{40.0f, 95.0f}}, Sheep{{60.0f, 95.0f}}});
    Pasture fromClose(closeDog, {Sheep{{40.0f, 95.0f}}, Sheep{{60.0f, 95.0f}}});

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

TEST(PastureTest, AFleeingSheepPUSHESTheNeighbourItRunsInto)
{
    // No degrau 02 este teste afirmava o contrario, e dizia que MUDARIA aqui: a
    // vizinha fora do alcance do cao ficava parada enquanto a outra passava por
    // cima dela.
    //
    // Agora o rebanho TRANSMITE o empurrao, e isso e o que faz um rebanho
    // parecer um rebanho — sem nenhuma regra de coesao, e so pela geometria de
    // nao caber duas ovelhas no mesmo lugar.
    Dog     dog{{0.0f, 0.0f}};
    constexpr float kNeighbour = 70.0f; // fora dos 60 de alcance
    Pasture pasture(dog, {Sheep{{kNeighbour - 2.0f * kSheepRadius - 1.0f, 0.0f}}, Sheep{{kNeighbour, 0.0f}}});

    const float neighbourBefore = pasture.sheep(1).position.x;
    ASSERT_GT(neighbourBefore - dog.position.x, dog.presence); // fora do alcance

    run(pasture, Command{{1.0f, 0.0f}, true}, 60);

    EXPECT_GT(pasture.sheep(1).position.x, neighbourBefore);
}

TEST(PastureTest, UnderPressureTheFlockPACKSButDoesNotSTACK)
{
    // Uma passada por par, e nao em laco ate convergir. Com pressao CONTINUA — o
    // cao empurrando sem parar — sobra uma sobreposicao residual: a separacao
    // desfaz um pouco menos do que a fuga refaz.
    //
    // Isso nao e um defeito a corrigir com mais iteracoes. **E o que um rebanho
    // apertado parece**, e o limite importa mais que o zero: elas se comprimem,
    // e nao se empilham.
    std::vector<Sheep> flock;
    for (int i = 0; i < 8; ++i)
    {
        flock.push_back(Sheep{{300.0f + static_cast<float>(i) * 2.0f, 300.0f}}); // o pior caso
    }

    Pasture pasture(Dog{{200.0f, 300.0f}}, std::move(flock));
    run(pasture, Command{{1.0f, 0.0f}, true}, 240);

    const auto& packed = pasture.flock();
    for (std::size_t i = 0; i + 1 < packed.size(); ++i)
    {
        for (std::size_t j = i + 1; j < packed.size(); ++j)
        {
            // Comprimidas, sim; uma dentro da outra, nao.
            EXPECT_GE(length(packed[j].position - packed[i].position), kSheepRadius)
                << "as ovelhas " << i << " e " << j << " se empilharam";
        }
    }
}

TEST(PastureTest, WithoutPressureTheFlockSETTLESWithNoOverlapAtAll)
{
    // A outra metade: tirada a pressao, a sobreposicao vai a ZERO. E o que
    // garante que uma passada por par basta — quem faz o servico e o TEMPO.
    std::vector<Sheep> flock;
    for (int i = 0; i < 8; ++i)
    {
        flock.push_back(Sheep{{300.0f + static_cast<float>(i) * 2.0f, 300.0f}});
    }

    Pasture pasture(Dog{{200.0f, 300.0f}}, std::move(flock));
    run(pasture, Command{{1.0f, 0.0f}, true}, 240); // amontoa...
    run(pasture, Command{}, 600);                   // ...e larga

    const auto& settled = pasture.flock();
    for (std::size_t i = 0; i + 1 < settled.size(); ++i)
    {
        for (std::size_t j = i + 1; j < settled.size(); ++j)
        {
            EXPECT_GE(length(settled[j].position - settled[i].position), 2.0f * kSheepRadius - 0.5f)
                << "as ovelhas " << i << " e " << j << " ficaram sobrepostas";
        }
    }
}

TEST(PastureTest, ATreeBlocksTheDog)
{
    Pasture pasture(Dog{{0.0f, 0.0f}}, {}, {Obstacle{{200.0f, 0.0f}, kTreeRadius}});

    run(pasture, Command{{1.0f, 0.0f}, true}, 600);

    // Ele encostou na arvore e parou ali — sem atravessar, e sem empurra-la.
    EXPECT_NEAR(pasture.dog().position.x, 200.0f - kTreeRadius - 11.0f, 1.0f);
    EXPECT_FLOAT_EQ(pasture.obstacles()[0].position.x, 200.0f);
}

TEST(PastureTest, ATreeBlocksASheepToo)
{
    // O mesmo mecanismo, outra politica: a ovelha cede sozinha.
    Pasture pasture(Dog{{0.0f, 0.0f}}, {Sheep{{40.0f, 0.0f}}}, {Obstacle{{200.0f, 0.0f}, kTreeRadius}});

    run(pasture, Command{{1.0f, 0.0f}, true}, 600);

    EXPECT_LE(pasture.sheep(0).position.x, 200.0f - kTreeRadius - kSheepRadius + 1.0f);
}

TEST(PastureTest, ASheepCorneredAgainstATreeStopsRunning)
{
    // O achado do plano virando comportamento: **encalhar e o problema do
    // JOGADOR, e nao da IA.** A ovelha nao contorna a arvore — ela empurra a
    // arvore com o nariz e fica.
    //
    // O ecossistema vetou pathfinding com contra-evidencia (zelda e delve
    // recusaram por escrito, no proprio codigo), e este jogo e o TERCEIRO caso a
    // confirmar o veto — aqui encalhar nao e um defeito, e a coisa que da
    // habilidade ao jogo: quem quiser aquela ovelha tem de rodear.
    Pasture pasture(Dog{{0.0f, 0.0f}}, {Sheep{{40.0f, 0.0f}}}, {Obstacle{{200.0f, 0.0f}, kTreeRadius}});

    run(pasture, Command{{1.0f, 0.0f}, true}, 600);
    const Vec2 stuck = pasture.sheep(0).position;

    run(pasture, Command{{1.0f, 0.0f}, true}, 120);

    EXPECT_NEAR(pasture.sheep(0).position.x, stuck.x, 1.0f);
}
