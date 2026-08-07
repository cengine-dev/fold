#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/Graze.h" // grazing()
#include "fold/domain/Obstacle.h"
#include "fold/domain/Pen.h"
#include "fold/domain/Wolf.h"
#include "fold/domain/Pasture.h"

using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::kDogRadius;
using fold::domain::kSheepFleeSpeed;
using fold::domain::kSheepRadius;
using fold::domain::kTreeRadius;
using fold::domain::Obstacle;
using fold::domain::Pen;
using fold::domain::posts;
using fold::domain::Wolf;
using fold::domain::kMaxHealth;
using fold::domain::dead;
using fold::domain::length;
using fold::domain::Pasture;
using fold::domain::Sheep;
using fold::domain::Vec2;

namespace {

// Todo o cenario destes testes mora no MEIO do pasto, e nao na origem.
//
// Ate o degrau 03 a origem era um lugar como outro qualquer; a partir do 04 ela e
// a QUINA DA CERCA, e montar um teste ali faria a cerca entrar em toda medicao
// sem ninguem pedir. Tres testes falharam exatamente assim quando a cerca chegou
// — e o defeito estava no cenario, e nao na regra.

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
    Pasture pasture(Dog{{100.0f, 200.0f}}, {});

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
    Dog dog{{100.0f, 200.0f}};

    // A um passo de andar para dentro do alcance.
    const float justOutside =
        dog.position.x + dog.presence + (fold::domain::kWalkSpeed * fold::domain::kStep * 0.5f);
    Pasture     pasture(dog, {Sheep{{justOutside, 200.0f}}});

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
    Dog     dog{{100.0f, 200.0f}};
    Pasture pasture(dog, {Sheep{{130.0f, 200.0f}}});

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
    Dog     dog{{100.0f, 200.0f}};
    Pasture pasture(dog, {Sheep{{130.0f, 200.0f}}});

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
    Pasture walking(Dog{{100.0f, 200.0f}}, {Sheep{{155.0f, 200.0f}}});
    Pasture sprinting(Dog{{100.0f, 200.0f}}, {Sheep{{155.0f, 200.0f}}});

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
    Pasture pasture(Dog{{100.0f, 200.0f}}, {Sheep{{130.0f, 200.0f}}});

    constexpr float kMinimum = kDogRadius + kSheepRadius;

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
    Dog farDog{{150.0f, 300.0f}};   // ~56 de distancia, na beira do alcance
    Dog closeDog{{150.0f, 265.0f}}; // ~22, o mais perto que ele consegue chegar

    // 20 de distancia entre elas: mais que os 18 do contato, para que a
    // separacao do degrau 03 nao entre na conta e o teste meca so a GEOMETRIA
    // DA FUGA, que e o que ele afirma.
    constexpr float kSpread = 20.0f;

    Pasture fromFar(farDog, {Sheep{{140.0f, 245.0f}}, Sheep{{160.0f, 245.0f}}});
    Pasture fromClose(closeDog, {Sheep{{140.0f, 245.0f}}, Sheep{{160.0f, 245.0f}}});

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
    Dog     dog{{150.0f, 250.0f}};
    Pasture pasture(dog, {Sheep{{135.0f, 240.0f}}, Sheep{{165.0f, 240.0f}}});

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
    Dog             dog{{100.0f, 200.0f}};
    constexpr float kNeighbour = 170.0f; // fora dos 60 de alcance
    Pasture         pasture(
        dog, {Sheep{{kNeighbour - 2.0f * kSheepRadius - 1.0f, 200.0f}}, Sheep{{kNeighbour, 200.0f}}});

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
    Pasture pasture(Dog{{100.0f, 200.0f}}, {}, {Obstacle{{300.0f, 200.0f}, kTreeRadius}});

    run(pasture, Command{{1.0f, 0.0f}, true}, 600);

    // Ele encostou na arvore e parou ali — sem atravessar, e sem empurra-la.
    EXPECT_NEAR(pasture.dog().position.x, 300.0f - kTreeRadius - kDogRadius, 1.0f);
    EXPECT_FLOAT_EQ(pasture.obstacles()[0].position.x, 300.0f);
}

TEST(PastureTest, ASheepNEVEREndsAStepInsideATree)
{
    // O que a arvore de fato garante — e o unico invariante que sobreviveu a
    // medicao do degrau 05e (ver o teste seguinte).
    //
    // Repara que o cenario esta FORA do eixo (`y` da ovelha diferente do `y` da
    // arvore), e isso e deliberado: alinhado, ele testaria a simetria.
    Pasture pasture(Dog{{100.0f, 200.0f}}, {Sheep{{140.0f, 203.0f}}},
                    {Obstacle{{300.0f, 200.0f}, kTreeRadius}});

    for (int i = 0; i < 900; ++i)
    {
        pasture.step(Command{{1.0f, 0.0f}, true});

        const float gap = length(pasture.sheep(0).position - Vec2{300.0f, 200.0f});
        ASSERT_GE(gap, kTreeRadius + kSheepRadius - 1e-3f) << "ela entrou no tronco no passo " << i;
    }
}

TEST(PastureTest, SheGoesAROUNDTheTree_AndTheOldClaimWasAnARTEFACT)
{
    // # Uma afirmacao que este arquivo sustentou por tres degraus, e era falsa
    //
    // Ate o degrau 05e havia aqui um teste chamado
    // `ASheepCorneredAgainstATreeStopsRunning`, que afirmava:
    //
    // > A ovelha nao contorna a arvore — ela empurra a arvore com o nariz e fica.
    // > O ecossistema vetou pathfinding com contra-evidencia (zelda e delve
    // > recusaram por escrito), e este jogo e o TERCEIRO caso a confirmar o veto.
    //
    // Ele passava. E passava por um motivo so: estava montado com o cao, a ovelha
    // e a arvore **todos em `y = 200`** — exatamente no eixo de simetria, a unica
    // configuracao em que a componente tangencial da fuga e zero.
    //
    // Medido, com a percepcao da arvore ainda DESLIGADA:
    //
    // | desalinhamento | onde ela parou | andou depois |
    // |---|---|---|
    // | 0,0 (exato) | x=274, antes da arvore | **0,00** |
    // | 0,5 | x=307, **passou** dela | 70,00 |
    // | 2,0 | x=283 | 70,00 |
    // | 6,0 | x=277 | 70,00 |
    //
    // Meio grau fora do eixo e o comportamento e o oposto. **A ovelha sempre
    // contornou**, desde o degrau 03 — o desvio vinha do `pushOut`, que tirava a
    // penetracao pela normal e deixava a tangencial passar.
    //
    // > Um teste montado no eixo de simetria testa a simetria.
    //
    // A mesma familia do "um teste montado na borda testa a borda", do degrau 04.
    // E o custo foi maior que o teste: o Fold nunca confirmou o veto, e o
    // comentario acima afirmava que sim. **O veto ao pathfinding continua de pe** —
    // ninguem aqui planeja rota, e sair rente a uma superficie e uma reacao local
    // e sem memoria. O que era falso era este jogo ser prova dele.
    Pasture pasture(Dog{{100.0f, 200.0f}}, {Sheep{{140.0f, 203.0f}}},
                    {Obstacle{{300.0f, 200.0f}, kTreeRadius}});

    run(pasture, Command{{1.0f, 0.0f}, true}, 1200);

    // Ela passou do outro lado, em vez de encalhar antes.
    EXPECT_GT(pasture.sheep(0).position.x, 300.0f);

    // E o arco e MAIS LARGO que o de antes do 05e: evitar antes de encostar leva
    // a `y = 260`, enquanto a correcao pelo `pushOut` a fazia raspar o tronco.
    // Faz sentido — ela nunca chega perto o bastante para raspar.
    EXPECT_GT(pasture.sheep(0).position.y, 240.0f);
}

// --- a pergunta do GRUPO (degrau 04) ---

namespace {

// O redil do jogo, e as estacas dele como obstaculos — exatamente o que a cena
// monta. As estacas nao sao um tipo especial: entram na mesma lista das arvores.
constexpr Pen kPen{{80.0f, 170.0f}, {230.0f, 290.0f}, 200.0f, 260.0f};

[[nodiscard]] Vec2 middleOfThePen()
{
    return {(kPen.min.x + kPen.max.x) * 0.5f, (kPen.min.y + kPen.max.y) * 0.5f};
}

} // namespace

TEST(PastureTest, AnEmptyFlockIsAlreadyPenned)
{
    // Nao e caso de canto por acaso: "todas dentro" e verdade quando nao ha
    // nenhuma, e a alternativa travaria uma fase sem ovelhas para sempre. Mesma
    // escolha que a mesa vazia do Cue.
    const Pasture pasture(Dog{{600.0f, 200.0f}}, {}, posts(kPen), kPen);

    EXPECT_TRUE(pasture.allPenned());
    EXPECT_EQ(pasture.penned(), 0u);
}

TEST(PastureTest, ONESheepOutIsEnoughToNotBeDone)
{
    // A pergunta e sobre o GRUPO, e nao sobre a maioria.
    const Vec2    centre = middleOfThePen();
    const Pasture pasture(Dog{{600.0f, 200.0f}},
                          {Sheep{centre}, Sheep{{centre.x + 25.0f, centre.y}}, Sheep{{700.0f, 300.0f}}},
                          posts(kPen), kPen);

    EXPECT_EQ(pasture.penned(), 2u);
    EXPECT_FALSE(pasture.allPenned());
}

TEST(PastureTest, AllInsideAtTheSameTimeIsDone)
{
    const Vec2    centre = middleOfThePen();
    const Pasture pasture(Dog{{600.0f, 200.0f}},
                          {Sheep{centre}, Sheep{{centre.x + 25.0f, centre.y}}}, posts(kPen), kPen);

    EXPECT_TRUE(pasture.allPenned());
}

TEST(PastureTest, ThePenDoesNotRETAIN_AndThatIsTheWholeTension)
{
    // ESTE e o teste da fronteira deste degrau.
    //
    // Nao ha porteira (ela e um aprimoramento, do degrau 07). Uma ovelha que
    // entrou pode sair pelo mesmo vao — e a resposta de `allPenned()` VOLTA a ser
    // falsa.
    //
    // > **Empurrar a ultima para dentro pode empurrar a primeira para fora.**
    //
    // Sem isso o jogo seria monotonico: cada ovelha entregue ficaria entregue, e
    // a unica dificuldade seria caminhar.
    const Vec2 centre = middleOfThePen();

    // Uma ovelha dentro, perto do vao; o cao chegando por dentro para expulsa-la.
    Pasture pasture(Dog{{kPen.min.x + 20.0f, centre.y}}, {Sheep{{kPen.max.x - 20.0f, centre.y}}},
                    posts(kPen), kPen);

    ASSERT_TRUE(pasture.allPenned());

    run(pasture, Command{{1.0f, 0.0f}, true}, 120);

    EXPECT_FALSE(pasture.allPenned());
}

TEST(PastureTest, TheWALLSOfThePenActuallyHold)
{
    // As estacas sao circulos, e a parede EMERGE do espacamento. Uma ovelha
    // prensada contra o fundo do redil nao passa por entre elas.
    const Vec2 centre = middleOfThePen();

    Pasture pasture(Dog{{kPen.max.x + 40.0f, centre.y}}, {Sheep{{centre.x, centre.y}}}, posts(kPen), kPen);

    run(pasture, Command{{-1.0f, 0.0f}, true}, 300);

    // Continua dentro: a parede segurou, e o cao nao a atravessou tambem.
    EXPECT_TRUE(pasture.allPenned());
}

TEST(PastureTest, ASheepPushedThroughTheOPENINGGoesIn)
{
    // E o caminho feliz: entrar so acontece pelo vao, e o cao empurrando de fora
    // consegue.
    const float mouthY = (kPen.openingFrom + kPen.openingTo) * 0.5f;

    Pasture pasture(Dog{{kPen.max.x + 130.0f, mouthY}}, {Sheep{{kPen.max.x + 60.0f, mouthY}}},
                    posts(kPen), kPen);

    ASSERT_FALSE(pasture.allPenned());

    run(pasture, Command{{-1.0f, 0.0f}, true}, 240);

    EXPECT_TRUE(pasture.allPenned());
}

// --- o lobo (degrau 05) ---

TEST(PastureTest, AWolfKillsTheSheepItReaches)
{
    // A penalidade do jogo, e ela NAO e o fim: perder uma ovelha custa o XP dela.
    //
    // A caçada e LENTA de proposito — o lobo (86) so ganha 16 por segundo de uma
    // ovelha que foge (70), e a diferenca e o tempo que o jogador tem para
    // reagir. A primeira versao deste teste rodava 300 passos e falhava por isso:
    // ela media a coisa certa num prazo curto demais.
    //
    // E o desfecho tem uma forma: **o lobo nao alcanca a ovelha, ele a ENCURRALA
    // na cerca.** Ninguem escreveu isso; sai da fuga em linha reta encontrando um
    // limite.
    Pasture pasture(Dog{{2000.0f, 200.0f}}, {Sheep{{600.0f, 200.0f}}}, {}, Pen{},
                    {Wolf{{500.0f, 200.0f}}});

    int lost = 0;
    for (int i = 0; i < 900; ++i)
    {
        lost += pasture.step(Command{}).sheepLost;
    }

    EXPECT_EQ(lost, 1);
    EXPECT_FALSE(pasture.sheep(0).alive);
    EXPECT_EQ(pasture.alive(), 0u);
}

TEST(PastureTest, ASheepIsOnlyReportedLostONCE)
{
    // Ela sai do jogo: o lobo nao a mata de novo a cada quadro em que encosta.
    Pasture pasture(Dog{{2000.0f, 200.0f}}, {Sheep{{600.0f, 200.0f}}}, {}, Pen{},
                    {Wolf{{500.0f, 200.0f}}});

    int lost = 0;
    for (int i = 0; i < 1200; ++i)
    {
        lost += pasture.step(Command{}).sheepLost;
    }

    EXPECT_EQ(lost, 1);
}

TEST(PastureTest, ADeadSheepDoesNotHOLDThePhase)
{
    // **A punicao e economica, e nunca um impasse.** Uma ovelha morta nao esta em
    // lugar nenhum, e por isso nao segura o "todas no redil" — senao um lobo
    // sortudo tornaria a fase impossivel de terminar.
    std::vector<Sheep> flock{Sheep{middleOfThePen()}, Sheep{{900.0f, 400.0f}}};
    flock[1].alive = false;

    const Pasture pasture(Dog{{600.0f, 200.0f}}, std::move(flock), posts(kPen), kPen);

    EXPECT_TRUE(pasture.allPenned());
}

TEST(PastureTest, TheWolfBITESTheDogItTouches)
{
    Pasture pasture(Dog{{520.0f, 200.0f}}, {}, {}, Pen{}, {Wolf{{500.0f, 200.0f}}});

    float taken = 0.0f;
    for (int i = 0; i < 60; ++i)
    {
        taken += pasture.step(Command{}).damageTaken;
    }

    EXPECT_GT(taken, 0.0f);
    EXPECT_LT(pasture.dog().health, kMaxHealth);
}

TEST(PastureTest, LEATHERReducesWhatGetsThrough)
{
    // A defesa e a FRACAO absorvida, e o relatorio carrega o dano que de fato
    // entrou — nao o bruto. O jogador precisa ver o efeito do couro.
    Dog thin{{520.0f, 200.0f}};
    Dog thick{{520.0f, 200.0f}};
    thick.defense = 0.5f;

    Pasture soft(thin, {}, {}, Pen{}, {Wolf{{500.0f, 200.0f}}});
    Pasture tough(thick, {}, {}, Pen{}, {Wolf{{500.0f, 200.0f}}});

    float softTaken = 0.0f;
    float toughTaken = 0.0f;
    for (int i = 0; i < 60; ++i)
    {
        softTaken += soft.step(Command{}).damageTaken;
        toughTaken += tough.step(Command{}).damageTaken;
    }

    EXPECT_NEAR(toughTaken, softTaken * 0.5f, softTaken * 0.05f);
}

TEST(PastureTest, AWolfNeverReachesADogThatKeepsRunning)
{
    // A jogada que o desenho compra: chegue perto e o lobo vem atras de VOCE; e
    // como o cao corre mais que ele (95 contra 78), da para leva-lo embora.
    //
    // O preco e a fronteira-titulo cobrando de novo: enquanto voce leva o lobo,
    // ninguem esta empurrando o rebanho.
    Pasture pasture(Dog{{300.0f, 200.0f}}, {Sheep{{1100.0f, 400.0f}}}, {}, Pen{},
                    {Wolf{{260.0f, 200.0f}}});

    float taken = 0.0f;
    for (int i = 0; i < 200; ++i)
    {
        taken += pasture.step(Command{{1.0f, 0.0f}, true}).damageTaken;
    }

    EXPECT_FLOAT_EQ(taken, 0.0f);
    EXPECT_TRUE(pasture.sheep(0).alive) << "e o lobo veio atras do cao, e nao da ovelha";
}

TEST(PastureTest, ADogThatOnlyWALKSCannotEscapeAWolf)
{
    // A outra metade: andar (40) e mais lento que o lobo (78). Fugir custa
    // FOLEGO, e e por isso que o lobo pressiona o mesmo recurso que o pastoreio.
    Pasture pasture(Dog{{300.0f, 200.0f}}, {}, {}, Pen{}, {Wolf{{260.0f, 200.0f}}});

    float taken = 0.0f;
    for (int i = 0; i < 200; ++i)
    {
        taken += pasture.step(Command{{1.0f, 0.0f}, false}).damageTaken;
    }

    EXPECT_GT(taken, 0.0f);
}

TEST(PastureTest, ATreeDoesNotSTOPAWolf_ItRoundsIt)
{
    // # A SEGUNDA afirmacao falsa do mesmo tipo neste arquivo
    //
    // Ate o degrau 05f-b havia aqui um `ATreeStopsAWolfToo` dizendo:
    //
    // > O QUARTO caso do veto ao pathfinding: o lobo anda em linha reta e encalha,
    // > como todo mundo (…) um lobo pode ser enganado por uma arvore, o que e uma
    // > tatica e nao um defeito.
    //
    // Ele passava — e passava porque o lobo, a arvore e a ovelha estavam TODOS em
    // `y = 200`. O mesmo eixo de simetria que tornou falso o teste da ovelha no
    // 05e, no mesmo arquivo, com o mesmo formato.
    //
    // Medido com o codigo antigo (o lobo ainda sem perceber solidos):
    //
    // | desalinhamento | onde o lobo parou | a ovelha |
    // |---|---|---|
    // | 0,0 (exato) | x=471, encalhado | **VIVA** |
    // | 0,5 | x=1039, passou | **morta** |
    // | 3,0 | x=1096 | **morta** |
    //
    // Meia unidade fora do eixo e a "tatica" nunca existiu. **Enganar um lobo com
    // uma arvore nunca funcionou no jogo** — funcionava numa configuracao de medida
    // nula que ninguem alcanca jogando.
    //
    // Este jogo nao era o terceiro caso a confirmar o veto (ver o teste da ovelha),
    // e tampouco o quarto. **Nao era nenhum dos dois.** O veto em si continua de
    // pe — sair rente a uma superficie e reacao local e sem memoria, e ninguem aqui
    // planeja rota —, mas as duas evidencias que este repo oferecia eram artefatos
    // de cenario.
    Pasture pasture(Dog{{2000.0f, 200.0f}}, {Sheep{{700.0f, 203.0f}}},
                    {Obstacle{{500.0f, 200.0f}, kTreeRadius}}, Pen{},
                    {fold::domain::stalking({300.0f, 203.0f}, 0)});

    for (int i = 0; i < 600; ++i)
    {
        pasture.step(Command{});

        const float gap = length(pasture.wolves()[0].position - Vec2{500.0f, 200.0f});
        ASSERT_GE(gap, kTreeRadius + fold::domain::kWolfRadius - 1e-3f)
            << "o lobo entrou no tronco no passo " << i;
    }

    // Ele contornou e chegou na ovelha. A arvore atrasa; nao protege.
    EXPECT_GT(pasture.wolves()[0].position.x, 500.0f);
    EXPECT_FALSE(pasture.sheep(0).alive);
}

TEST(PastureTest, TheDogCanDIE)
{
    // O unico fim de corrida que existe.
    Pasture pasture(Dog{{520.0f, 200.0f}}, {}, {}, Pen{}, {Wolf{{500.0f, 200.0f}}});

    for (int i = 0; i < 600; ++i)
    {
        pasture.step(Command{});
    }

    EXPECT_TRUE(dead(pasture.dog()));
    EXPECT_FLOAT_EQ(pasture.dog().health, 0.0f);
}

TEST(PastureTest, ASLEEPINGPastureReportsNothing)
{
    // Um passo sem nada acontecendo tem de vir vazio em TODOS os campos — senao a
    // tela pisca e o som (degrau 12) estala sozinho.
    Pasture pasture(Dog{{600.0f, 200.0f}}, {Sheep{{900.0f, 300.0f}}}, {}, Pen{});

    const Pasture::Report report = pasture.step(Command{});

    EXPECT_EQ(report.sheepLost, 0);
    EXPECT_FLOAT_EQ(report.damageTaken, 0.0f);
}

// --- o invariante que substituiu as guardas do lobo (degrau 05f-b) ---

TEST(PastureTest, NOBODYEverEndsAStepInsideAnything)
{
    // ESTE teste e o que tornou seguro apagar as correcoes externas do lobo.
    //
    // Ate o 05f-b o passo tinha, depois de cada bicho se mover, um empurrao que o
    // tirava das arvores e um grampeamento que o segurava na cerca. Eles pareciam
    // rede de seguranca; medidos depois de o evitar ficar estrito, **nunca
    // disparavam** — e o lobo nao tem mais quem o empurre, entao para ele nao eram
    // rede de coisa nenhuma: eram codigo morto que parecia vivo.
    //
    // O que os substitui e a afirmacao que eles garantiam, feita direto: ninguem
    // termina um passo dentro de nada. Se um dia o evitar tiver um buraco, e este
    // teste que aponta para ele — e nao um empurrao mudo consertando por baixo.
    //
    // A cena e APERTADA de proposito: rebanho junto, quatro solidos no caminho,
    // dois lobos, e o cao empurrando o tempo todo contra a cerca.
    std::vector<Sheep> flock;
    for (std::size_t i = 0; i < 7; ++i)
    {
        flock.push_back(fold::domain::grazing(
            {260.0f + static_cast<float>(i % 3) * 22.0f, 60.0f + static_cast<float>(i / 3) * 22.0f}, i));
    }

    const std::vector<Obstacle> solids{Obstacle{{420.0f, 60.0f}, kTreeRadius},
                                       Obstacle{{520.0f, 100.0f}, kTreeRadius},
                                       Obstacle{{620.0f, 30.0f}, fold::domain::kRockRadius},
                                       Obstacle{{700.0f, 90.0f}, fold::domain::kRockRadius}};

    Pasture pasture(Dog{{180.0f, 70.0f}}, flock, solids, Pen{},
                    {fold::domain::stalking({900.0f, 120.0f}, 0),
                     fold::domain::stalking({900.0f, 20.0f}, 1)});

    for (int i = 0; i < 60 * 40; ++i)
    {
        pasture.step(Command{{1.0f, -1.0f}, true}); // empurrando na diagonal, contra a cerca

        // A CERCA, que ate o degrau 05h-c era garantida por um `keepInside()` no
        // fim do passo. Ele morreu porque os tres passaram a enxerga-la e a
        // decidir sabendo dela — medido, zero disparos em 3600 passos com o cao
        // empurrando na diagonal contra ela o tempo todo.
        //
        // O que garantia virou esta afirmacao. Se um dia alguem sair do pasto, e
        // aqui que aparece, e nao num grampeamento mudo.
        const auto insideTheFence = [&](const Vec2& who, const float radius, const char* name) {
            ASSERT_GE(who.x, radius - 1e-3f) << name << " passou a cerca oeste no passo " << i;
            ASSERT_LE(who.x, fold::domain::kFieldWidth - radius + 1e-3f) << name << " a leste, passo " << i;
            ASSERT_GE(who.y, radius - 1e-3f) << name << " ao sul, passo " << i;
            ASSERT_LE(who.y, fold::domain::kFieldHeight - radius + 1e-3f) << name << " ao norte, passo " << i;
        };

        insideTheFence(pasture.dog().position, kDogRadius, "o cao");

        for (const Wolf& wolf : pasture.wolves())
        {
            insideTheFence(wolf.position, fold::domain::kWolfRadius, "um lobo");

            for (const Obstacle& solid : solids)
            {
                ASSERT_GE(length(wolf.position - solid.position),
                          solid.radius + fold::domain::kWolfRadius - 1e-3f)
                    << "lobo dentro de um solido no passo " << i;
            }
        }

        for (const Sheep& sheep : pasture.flock())
        {
            if (!sheep.alive)
            {
                continue;
            }

            insideTheFence(sheep.position, kSheepRadius, "uma ovelha");

            for (const Obstacle& solid : solids)
            {
                ASSERT_GE(length(sheep.position - solid.position), solid.radius + kSheepRadius - 1e-3f)
                    << "ovelha dentro de um solido no passo " << i;
            }
        }

        // E UMA DENTRO DA OUTRA, desde o degrau 05h. Ate ali havia a separacao
        // para desfazer isso depois; agora nao ha — a vizinha entrou na percepcao
        // e a ovelha desvia dela como desvia de um tronco.
        for (std::size_t a = 0; a + 1 < pasture.flock().size(); ++a)
        {
            if (!pasture.sheep(a).alive)
            {
                continue;
            }
            for (std::size_t b = a + 1; b < pasture.flock().size(); ++b)
            {
                if (!pasture.sheep(b).alive)
                {
                    continue;
                }
                ASSERT_GE(length(pasture.sheep(a).position - pasture.sheep(b).position),
                          2.0f * kSheepRadius - 1e-3f)
                    << "duas ovelhas se sobrepondo no passo " << i;
            }
        }
    }
}

TEST(PastureTest, TheDOGNoLongerHelpsTheWolfKillHer)
{
    // O degrau 05g medido no jogo inteiro, e nao no cerebro sozinho.
    //
    // Antes do posto, a ovelha entre o cao e o lobo tinha os dois medos cancelados
    // e congelava: **0,52 s de vida contra 3,05 s** com o mesmo lobo e o cao longe.
    // Quem a matava era a ferramenta do jogador, e nada na tela explicava por que.
    //
    // Agora os dois cenarios sao iguais — o cao deixou de ser cumplice.
    const Sheep sheep{{500.0f, 300.0f}};
    const Wolf  wolf = fold::domain::stalking({570.0f, 300.0f}, 0);

    const auto livesFor = [&](const Dog& dog) {
        Pasture pasture(dog, {sheep}, {}, Pen{}, {wolf});
        for (int i = 0; i < 60 * 20; ++i)
        {
            if (pasture.step(Command{}).sheepLost > 0)
            {
                return i;
            }
        }
        return -1;
    };

    const int pinned = livesFor(Dog{{450.0f, 300.0f}}); // o cao do outro lado dela
    const int alone = livesFor(Dog{{100.0f, 300.0f}});  // longe demais para assustar

    ASSERT_GT(pinned, 0);
    EXPECT_EQ(pinned, alone) << "o cao ainda esta atrapalhando a fuga dela";
}

TEST(PastureTest, ASheepBornOnTopOfAnotherUNTANGLESItself)
{
    // A pergunta que a morte da separacao deixou em aberto, e ela nao e teorica: o
    // degrau 06 recoloca o rebanho a CADA fase, e nada garante que os lugares
    // escolhidos nao se sobreponham.
    //
    // Evitar impede ENTRAR, e nao sabe SAIR — era esse o meu argumento para manter
    // a separacao. Medindo, ele nao se sustenta: a deriva do pasto desfaz o no
    // sozinha, porque afastar-se sempre e um movimento permitido (o criterio e
    // piorar, e nao tocar).
    //
    // | passos | par mais proximo |
    // |---|---|
    // | 0 | 3,16 |
    // | 60 | 10,25 |
    // | 300 | **39,05** |
    //
    // O que fica registrado e o transiente: elas passam **cerca de dois segundos
    // embaralhadas** antes de se soltarem. Nao e invisivel, e se um dia incomodar,
    // o conserto e a COLOCACAO — nao um empurrao de volta no passo.
    Pasture pasture(Dog{{2000.0f, 300.0f}}, {fold::domain::grazing({500.0f, 300.0f}, 0),
                                             fold::domain::grazing({503.0f, 301.0f}, 1),
                                             fold::domain::grazing({498.0f, 304.0f}, 2)});

    run(pasture, Command{}, 300);

    for (std::size_t a = 0; a + 1 < 3; ++a)
    {
        for (std::size_t b = a + 1; b < 3; ++b)
        {
            EXPECT_GE(length(pasture.sheep(a).position - pasture.sheep(b).position),
                      2.0f * kSheepRadius)
                << "as ovelhas " << a << " e " << b << " continuam embaralhadas";
        }
    }
}

TEST(PastureTest, ASheepWalkingIntoAStandingDogPUSHESHim)
{
    // A outra metade de "o cao nunca move nada": quando ela anda para cima DELE,
    // quem sai da frente e ele.
    //
    // O desvio que o cao ganhou no degrau 05h-b so protege enquanto ELE se move —
    // e uma ovelha fugindo nao tem obrigacao nenhuma de desviar dele, porque ele
    // nao e solido para ela. Essa ausencia e a fronteira-titulo do jogo.
    //
    // Apagar isto junto com as outras correcoes teve um efeito que so a suite
    // mostrou: a ovelha atravessava o cao, o lobo chegava ate ele, a distracao
    // tomava conta e a ovelha sobrevivia os 20 segundos inteiros. Uma regra de
    // colisao sumindo virou um jogo mais facil, em silencio.
    const Vec2 where{450.0f, 300.0f};

    // Ela foge do lobo na direcao dele, e ele esta PARADO (comando vazio).
    Pasture pasture(Dog{where}, {Sheep{{500.0f, 300.0f}}}, {}, Pen{},
                    {fold::domain::stalking({570.0f, 300.0f}, 0)});

    run(pasture, Command{}, 180);

    // Ele foi empurrado para longe do lobo, junto com ela.
    EXPECT_LT(pasture.dog().position.x, where.x - 20.0f);

    // E nunca ficou dentro dela em nenhum momento.
    for (int i = 0; i < 180; ++i)
    {
        pasture.step(Command{});
        if (pasture.sheep(0).alive)
        {
            ASSERT_GE(length(pasture.dog().position - pasture.sheep(0).position),
                      kDogRadius + kSheepRadius - 1e-3f)
                << "o cao dentro da ovelha no passo " << i;
        }
    }
}

// --- degrau 05i: o susto anda, e PARA ---

TEST(PastureTest, ThePanicDIESOut_ItDoesNotFeedItself)
{
    // ESTE e o teste que o degrau 05i existe para escrever, e ele mede a coisa que
    // um contagio de susto erra por padrao.
    //
    // Se quem dispara por contagio contagiasse tambem, duas ovelhas se assustariam
    // uma a outra para sempre: A corre porque B corre, B corre porque A corre, e
    // nao ha ameaca nenhuma no campo. O panico vira um estado ABSORVENTE, e o
    // rebanho nunca mais pasta.
    //
    // Aqui nao ha cao no alcance nem lobo nenhum: so uma ovelha que comeca
    // disparando, do nada. Em pouco tempo o pasto tem de voltar ao silencio.
    std::vector<Sheep> flock{fold::domain::grazing({500.0f, 300.0f}, 0),
                             fold::domain::grazing({530.0f, 300.0f}, 1),
                             fold::domain::grazing({560.0f, 300.0f}, 2),
                             fold::domain::grazing({590.0f, 300.0f}, 3)};

    flock[0].bolting = {0.0f, 1.0f}; // uma delas, sozinha, sai correndo

    Pasture pasture(Dog{{2000.0f, 300.0f}}, flock);

    // Um passo: o susto pega a vizinha (um salto), e ela NAO passa adiante.
    pasture.step(Command{});

    run(pasture, Command{}, 120);

    for (std::size_t i = 0; i < 4; ++i)
    {
        EXPECT_FLOAT_EQ(pasture.sheep(i).bolting.x, 0.0f) << "a ovelha " << i << " ainda alarma";
        EXPECT_FLOAT_EQ(pasture.sheep(i).bolting.y, 0.0f) << "a ovelha " << i << " ainda alarma";
    }
}

TEST(PastureTest, ANeighbourWhoNEVERSawTheWolfRunsToo)
{
    // O contagio no jogo inteiro: a que esta perto do lobo o ve e dispara; a
    // vizinha, longe demais para enxergar a ameaca, corre junto assim mesmo.
    //
    // O cenario tem de CONTER a distincao — a segunda ovelha esta fora do alcance
    // do lobo (82) e dentro do alcance do susto (55). Sem isso o teste mediria a
    // fuga comum, e passaria por nada.
    const float safe = 560.0f + kSheepFleeSpeed; // bem fora do alcance do lobo

    Pasture pasture(Dog{{2000.0f, 300.0f}},
                    {fold::domain::grazing({560.0f, 300.0f}, 0),
                     fold::domain::grazing({safe, 300.0f}, 1)},
                    {}, Pen{}, {fold::domain::stalking({500.0f, 300.0f}, 0)});

    const float before = pasture.sheep(1).position.x;
    run(pasture, Command{}, 30);

    EXPECT_GT(pasture.sheep(1).position.x, before + 10.0f)
        << "a vizinha ficou parada enquanto a outra fugia do lobo";
}
