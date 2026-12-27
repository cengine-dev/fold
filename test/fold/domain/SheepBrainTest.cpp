#include <cmath>
#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/Dog.h"   // kStep
#include "fold/domain/Field.h" // kFieldWidth, kFieldHeight
#include "fold/domain/Graze.h"    // kGrazeSpeed, grazing()
#include "fold/domain/Obstacle.h" // kTreeRadius
#include "fold/domain/SheepBrain.h"

using fold::domain::Behaviour;
using fold::domain::Circle;
using fold::domain::decide;
using fold::domain::Fence;
using fold::domain::grazing;
using fold::domain::kFence;
using fold::domain::kDogRank;
using fold::domain::kGrazeSpeed;
using fold::domain::kWolfRank;
using fold::domain::kSheepFleeSpeed;
using fold::domain::kSheepRadius;
using fold::domain::kKeepRunning;
using fold::domain::kStartleReach;
using fold::domain::kTreeRadius;
using fold::domain::kStep;
using fold::domain::length;
using fold::domain::Perception;
using fold::domain::Sheep;
using fold::domain::Role;
using fold::domain::Seen;
using fold::domain::Vec2;

namespace {

[[nodiscard]] Perception seeing(const std::vector<Seen>& things)
{
    return {things.data(), things.size()};
}

/// A mesma cena, mas com a CERCA ligada.
///
/// Que ela seja opcional e o ganho do rearranjo: ate aqui a cerca era lida pelo
/// cerebro por conta propria, e nao havia como montar uma cena sem borda — por
/// isso todo teste do rebanho tinha de ser armado no meio do campo. Os testes
/// acima agora estao de fato ISOLADOS: nada alem das ameacas existe neles.
[[nodiscard]] Perception fenced(const std::vector<Seen>& things)
{
    return {things.data(), things.size(), &kFence};
}

/// Encostada na cerca de baixo: mais um passo para la e ela sairia do pasto. E
/// a posicao em que o jogador PRENSA o rebanho de proposito.
constexpr float kAgainstTheBottomFence = kSheepRadius + 0.5f;

constexpr float kStride = kSheepFleeSpeed * kStep;

/// O cao e o lobo como o filtro dela os entrega — **com o posto junto**.
///
/// Os testes acima montam `Seen` a mao sem posto, e por isso medem o caso do
/// EMPATE (duas ameacas iguais). Os daqui para baixo usam estes, porque o que
/// eles afirmam so existe quando os postos diferem — a licao do 05f: um teste
/// precisa CONTER o que a afirmacao mede.
[[nodiscard]] Seen dogAt(const Vec2 where)
{
    return Seen{where, 60.0f, Role::Threat, kDogRank};
}

/// Uma vizinha DISPARANDO para `heading`. O `Kin` nao usa posto, e o `heading` e
/// o ultimo campo da `Seen` — ver a nota la, e o defeito que ela registra.
[[nodiscard]] Seen bolting(const Vec2 where, const Vec2 heading)
{
    Seen kin;
    kin.position = where;
    kin.radius = kSheepRadius;
    kin.role = Role::Kin;
    kin.heading = heading;
    return kin;
}

[[nodiscard]] Seen wolfAt(const Vec2 where)
{
    return Seen{where, 82.0f, Role::Threat, kWolfRank};
}

} // namespace

TEST(SheepBrainTest, WithNothingAroundSheGrazes)
{
    const Sheep sheep{{500.0f, 300.0f}};

    EXPECT_EQ(decide(sheep, Perception{}).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, AThreatOutOfRangeIsNotAThreat)
{
    const Sheep                sheep{{500.0f, 300.0f}};
    const std::vector<Seen>  far{Seen{{900.0f, 300.0f}, 60.0f, Role::Threat}};

    EXPECT_EQ(decide(sheep, seeing(far)).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, TheEDGEOfTheRangeIsNotInsideIt)
{
    // Mesma escolha de sempre: encostar no limite nao conta. Sem isso, uma ovelha
    // parada exatamente na borda alternaria entre pastar e fugir a cada quadro.
    const Sheep sheep{{560.0f, 300.0f}};

    const std::vector<Seen> onTheEdge{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};
    const std::vector<Seen> justInside{Seen{{500.01f, 300.0f}, 60.0f, Role::Threat}};

    EXPECT_EQ(decide(sheep, seeing(onTheEdge)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(sheep, seeing(justInside)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, SheFleesDirectlyAwayFromASingleThreat)
{
    const Sheep               sheep{{530.0f, 340.0f}};
    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    const auto decision = decide(sheep, seeing(dog));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(decision.move.y / decision.move.x, 40.0f / 30.0f, 1e-4f);
    EXPECT_NEAR(length(decision.move), kStride, 1e-4f);
}

// --- o defeito que este arquivo existe para consertar ---

TEST(SheepBrainTest, THREEThreatsMoveHerExactlyAsFarAsONE)
{
    // ESTE e o teste que o cerebro existe para escrever, e o defeito que ele
    // fechou foi MEDIDO antes:
    //
    // | a promessa do degrau 02        | 1,1667 |
    // | uma ameaca                     | 1,1667 |
    // | tres em volta                  | 0,1514 |  <- quase paralisada
    // | tres do mesmo lado             | 3,5001 |  <- o triplo
    //
    // A causa nao era um numero errado: o `Pasture` chamava a fuga UMA VEZ POR
    // AMEACA, e cada chamada movia a ovelha um passo inteiro. **Tres decisoes
    // aplicadas em sequencia nao sao uma decisao.**
    const Sheep sheep{{540.0f, 300.0f}};

    const std::vector<Seen> one{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};
    const std::vector<Seen> around{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}, Seen{{560.0f, 260.0f}, 82.0f, Role::Threat},
                                     Seen{{560.0f, 340.0f}, 82.0f, Role::Threat}};
    const std::vector<Seen> sameSide{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}, Seen{{505.0f, 300.0f}, 82.0f, Role::Threat},
                                       Seen{{510.0f, 300.0f}, 82.0f, Role::Threat}};

    EXPECT_NEAR(length(decide(sheep, seeing(one)).move), kStride, 1e-4f);
    EXPECT_NEAR(length(decide(sheep, seeing(around)).move), kStride, 1e-4f);
    EXPECT_NEAR(length(decide(sheep, seeing(sameSide)).move), kStride, 1e-4f);
}

TEST(SheepBrainTest, CorneredSheRunsPERPENDICULAR)
{
    // A soma de vetores UNITARIOS, sem peso: entre dois lobos, a direcao sensata e
    // sair pelo lado. Fugir so do mais proximo faria ela correr direto para o
    // outro, e trocar de ideia a cada quadro — um tremor em vez de uma decisao.
    const Sheep               sheep{{500.0f, 300.0f}};
    const std::vector<Seen> pincer{Seen{{500.0f, 260.0f}, 82.0f, Role::Threat}, Seen{{500.0f, 340.0f}, 82.0f, Role::Threat}};

    const auto decision = decide(sheep, seeing(pincer));

    // As duas componentes verticais se cancelam; nao sobra direcao, e ela nao
    // anda — mas continua ASSUSTADA (ver o teste seguinte).
    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);

    // Com o mesmo par ligeiramente torto, ela sai pelo lado.
    const std::vector<Seen> tilted{Seen{{505.0f, 260.0f}, 82.0f, Role::Threat}, Seen{{505.0f, 340.0f}, 82.0f, Role::Threat}};
    const auto                sideways = decide(sheep, seeing(tilted));

    EXPECT_LT(sideways.move.x, 0.0f);                 // para longe dos dois
    EXPECT_NEAR(sideways.move.y, 0.0f, kStride * 0.2f); // e nem para cima nem para baixo
}

TEST(SheepBrainTest, PinnedBetweenTwoThreatsSheEscapesSIDEWAYS)
{
    // # O dono achou isto JOGANDO, e o teste antigo afirmava o defeito
    //
    // Ate o degrau 05j havia aqui um `PinnedBetweenTwoThreatsSheIsStillALARMED`,
    // cobrando que ela ficasse **parada** entre duas ameacas opostas. Era coerente
    // com a regra da epoca (a soma dos unitarios cancela, e nao sobra direcao), e
    // eu tinha ate defendido isso: *"ela esta encurralada, e nao ha para onde
    // correr"*.
    //
    // Nao era verdade. Ha para onde correr — **pelo lado**. A linha que une as
    // duas ameacas e a unica direcao ruim; qualquer coisa rente a ela afasta das
    // duas ao mesmo tempo. Um bicho espremido nao congela esperando ser comido.
    //
    // Com os dois lobos do pasto ladeando uma ovelha, ela travava. O dono viu na
    // tela e apontou o conserto certo: *"se adicionarmos mais inteligencia a
    // ovelha, provavelmente esse gap se resolveria de dentro da ovelha para
    // fora"*. Nenhum agente externo precisou existir.
    const Sheep             sheep{{500.0f, 300.0f}};
    const std::vector<Seen> pincer{wolfAt({500.0f, 260.0f}), wolfAt({500.0f, 340.0f})};

    const auto decision = decide(sheep, seeing(pincer));

    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(length(decision.move), kStride, 1e-4f);  // ela ANDA
    EXPECT_NEAR(decision.move.y, 0.0f, 1e-4f);           // e sai pela perpendicular
    EXPECT_GT(std::abs(decision.move.x), 1.0f);
}

TEST(SheepBrainTest, TwoSheepPinnedTheSameWayEscapeToOPPOSITESides)
{
    // O lado e desempatado pela deriva DELA — o mesmo desempate do deslize na
    // cerca, e pelas mesmas duas razoes: congelada durante a fuga (entao estavel,
    // sem tremida) e diferente entre ovelhas (entao o rebanho se abre em vez de
    // virar fila).
    const std::vector<Seen> pincer{wolfAt({500.0f, 260.0f}), wolfAt({500.0f, 340.0f})};

    Sheep first = grazing({500.0f, 300.0f}, 0);
    Sheep second = grazing({500.0f, 300.0f}, 1);

    EXPECT_LT(decide(first, seeing(pincer)).move.x * decide(second, seeing(pincer)).move.x, 0.0f);
}

TEST(SheepBrainTest, OPPOSITEThreatsCancelNoMatterHowFarApartTheyAre)
{
    // Uma consequencia do "sem pesos" que so aparece medindo, e que eu errei ao
    // escrever este teste: **a distancia nao desempata**.
    //
    // Um lobo a 20 e outro a 75, em lados opostos, cancelam EXATAMENTE igual a
    // dois lobos a 40 — porque os dois entram como vetores de comprimento 1. Nao
    // ha "o mais perto pesa mais"; ha "esta no alcance ou nao esta".
    //
    // Isso torna a escapada pela perpendicular mais importante do que parecia: ela
    // nao cobre so o caso simetrico e raro, cobre **qualquer** par oposto.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> uneven{wolfAt({500.0f, 280.0f}), wolfAt({500.0f, 375.0f})};

    const auto decision = decide(sheep, seeing(uneven));

    EXPECT_NEAR(length(decision.move), kStride, 1e-4f); // ela anda
    EXPECT_NEAR(decision.move.y, 0.0f, 1e-4f);          // pelo lado, e nao para longe do mais perto
}

// --- o temperamento ---

TEST(SheepBrainTest, TheDEFAULTTemperamentPreservesTheOldGame)
{
    // A propriedade que torna o parametro seguro: o valor padrao nao muda nada. O
    // lugar esta pronto, e o jogo continua o do degrau 02 ate alguem dar outro
    // valor a uma ovelha.
    const Sheep sheep{{555.0f, 300.0f}};
    ASSERT_FLOAT_EQ(sheep.temperament.alertness, 1.0f);

    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}}; // 55 < 60

    EXPECT_EQ(decide(sheep, seeing(dog)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, ATameSheepLetsYouComeCloser)
{
    // A "ovelha temperamental" que o plano previu como escalada de fase, e ela e
    // um NUMERO e nao um tipo — a armadilha do `bool spoils` que o Counter
    // documentou.
    Sheep tame{{555.0f, 300.0f}};
    tame.temperament.alertness = 0.5f; // percebe so 30 de alcance

    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    EXPECT_EQ(decide(tame, seeing(dog)).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, ASkittishSheepBoltsEarlier)
{
    Sheep skittish{{580.0f, 300.0f}};
    skittish.temperament.alertness = 2.0f; // percebe 120 de alcance

    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}}; // 80 > 60

    EXPECT_EQ(decide(skittish, seeing(dog)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, TemperamentShiftsWHENSheRuns_NotHOWFAST)
{
    // O parametro mexe no ALCANCE percebido, e nao na velocidade. A resposta a
    // presenca continua sendo exatamente 70 para toda ovelha — o que muda de uma
    // para outra e onde a linha esta, e nao o que acontece do outro lado dela.
    Sheep calm{{540.0f, 300.0f}};
    Sheep jumpy = calm;
    jumpy.temperament.alertness = 3.0f;

    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    EXPECT_NEAR(length(decide(calm, seeing(dog)).move), kStride, 1e-4f);
    EXPECT_NEAR(length(decide(jumpy, seeing(dog)).move), kStride, 1e-4f);
}

TEST(SheepBrainTest, TheDecisionHasNoMEMORY)
{
    // Mesma disciplina do lobo: a mesma situacao devolve a mesma escolha, sempre.
    // Um rebanho que decide pelo que aconteceu antes e um rebanho que o jogador
    // nao consegue prever.
    const Sheep               sheep{{540.0f, 300.0f}};
    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    const auto first = decide(sheep, seeing(dog));
    const auto again = decide(sheep, seeing(dog));

    EXPECT_EQ(first.behaviour, again.behaviour);
    EXPECT_FLOAT_EQ(first.move.x, again.move.x);
    EXPECT_FLOAT_EQ(first.move.y, again.move.y);
}

// --- portados do `PresenceTest`, que morreu com o `Presence.h` ---
//
// O cerebro absorveu a regra da fuga, e o arquivo antigo virou codigo morto com
// testes verdes — que e pior que codigo morto, porque parece vivo. Estas quatro
// afirmacoes sao as que so viviam la.

TEST(SheepBrainTest, SheFleesAtTheSAMESPEEDNearOrFar)
{
    // A decisao contra a resposta GRADUAL, do degrau 02: fugir mais rapido quanto
    // mais perto e a escolha comum, e foi recusada porque o jogador tem de
    // conseguir prever o rebanho. Com velocidade constante, o alcance e uma LINHA
    // DURA e ele aprende exatamente onde ela esta; com resposta gradual, ele
    // aprenderia uma curva.
    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    const Sheep close{{505.0f, 300.0f}};
    const Sheep almostOut{{559.5f, 300.0f}};

    EXPECT_NEAR(length(decide(close, seeing(dog)).move), kStride, 1e-4f);
    EXPECT_NEAR(length(decide(almostOut, seeing(dog)).move), kStride, 1e-4f);
}

TEST(SheepBrainTest, TheWolfScaresFromFartherThanTheDog)
{
    // O cao e o lobo entram na percepcao do MESMO jeito, e a diferenca entre os
    // dois e o raio. O cerebro nao sabe qual e qual — e nao precisa: medo e medo.
    const Sheep sheep{{570.0f, 300.0f}}; // 70 de distancia

    const std::vector<Seen> asDog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};  // 70 > 60
    const std::vector<Seen> asWolf{Seen{{500.0f, 300.0f}, 82.0f, Role::Threat}}; // 70 < 82

    EXPECT_EQ(decide(sheep, seeing(asDog)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(sheep, seeing(asWolf)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, ABiggerReachTouchesSheepThatWereSafe)
{
    // O alcance do cao e ATRIBUTO dele, e nao constante do jogo, porque ele e o
    // primeiro aprimoramento da lista (degrau 07). Este teste guarda o efeito.
    const Sheep sheep{{620.0f, 300.0f}};

    const std::vector<Seen> small{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};
    const std::vector<Seen> big{Seen{{500.0f, 300.0f}, 200.0f, Role::Threat}};

    EXPECT_EQ(decide(sheep, seeing(small)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(sheep, seeing(big)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, ASheepStandingExactlyOnAThreatDoesNotExplode)
{
    // Nao ha direcao para fugir, e o jogo nao alcanca este estado (o cao nunca
    // encosta na ovelha). O cerebro so precisa nao produzir um vetor invalido.
    const Sheep               sheep{{500.0f, 300.0f}};
    const std::vector<Seen> onTop{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    const auto decision = decide(sheep, seeing(onTop));

    // A afirmacao MUDOU no degrau 05d, e vale registrar por que: ate ali este
    // teste cobrava `move == {0,0}`, porque o cerebro devolvia o vetor nulo para
    // quem pastava e o deslocamento vinha de outra funcao. Agora o pasto tambem e
    // um deslocamento do cerebro, entao o numero certo aqui deixou de ser zero.
    //
    // O que o teste sempre quis dizer continua igual: sem direcao para fugir, ela
    // nao recebe um vetor invalido — ela simplesmente pasta.
    EXPECT_EQ(decision.behaviour, Behaviour::Grazing);
    EXPECT_NEAR(length(decision.move), kGrazeSpeed * kStep, 1e-4f);
}

// --- degrau 05d: a direcao e uma ESCOLHA, e nao o residuo de um empurrao ---

TEST(SheepBrainTest, PinnedOnTheFenceSheRunsALONGIt)
{
    // O caso que o degrau 05d existe para consertar, e ele e o caso que o jogador
    // provoca de proposito: cao em cima, cerca embaixo. A fuga ideal aponta para
    // dentro da madeira.
    //
    // Antes deste degrau ela corria contra a cerca e o `clamp` do passo 7 a
    // devolvia — a direcao final era o RESIDUO de um grampeamento, e nao a
    // decisao de ninguem. Agora ela ve a cerca antes e sai rente.
    const Sheep               sheep{{500.0f, kAgainstTheBottomFence}};
    const std::vector<Seen> above{Seen{{500.0f, kAgainstTheBottomFence + 50.0f}, 60.0f, Role::Threat}};

    const auto decision = decide(sheep, fenced(above));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(decision.move.y, 0.0f, 1e-4f);       // nao entra na cerca
    EXPECT_GT(std::abs(decision.move.x), 1.0f);      // e nao fica parada
}

TEST(SheepBrainTest, SlidingIsAtFULLSpeed)
{
    // Deslizar nao e fugir devagar. Se a velocidade caisse junto com a componente
    // removida, a resposta a presenca passaria a depender do ANGULO com a cerca —
    // e a promessa do degrau 02 (dentro do alcance, exatamente 70) so valeria no
    // meio do campo.
    const Sheep               sheep{{500.0f, kAgainstTheBottomFence}};
    const std::vector<Seen> above{Seen{{500.0f, kAgainstTheBottomFence + 50.0f}, 60.0f, Role::Threat}};

    EXPECT_NEAR(length(decide(sheep, fenced(above)).move), kSheepFleeSpeed * kStep, 1e-4f);
}

TEST(SheepBrainTest, TwoSheepPinnedSideBySideEscapeToOPPOSITESides)
{
    // O desempate e a deriva de cada uma, e e por isso que ele nao precisa de
    // sorteio: duas ovelhas prensadas no mesmo lugar ja tem derivas diferentes, e
    // se abrem para os dois lados em vez de virarem uma fila.
    Sheep first = grazing({500.0f, kAgainstTheBottomFence}, 0);
    Sheep second = grazing({500.0f, kAgainstTheBottomFence}, 1);

    const std::vector<Seen> above{Seen{{500.0f, kAgainstTheBottomFence + 50.0f}, 60.0f, Role::Threat}};

    const float one = decide(first, fenced(above)).move.x;
    const float other = decide(second, fenced(above)).move.x;

    EXPECT_LT(one * other, 0.0f); // sinais opostos
}

TEST(SheepBrainTest, TheTieBreakDoesNotCHATTER)
{
    // A deriva fica CONGELADA durante a fuga (`Decision::wander` devolve a mesma
    // fase), e e isso que torna o desempate estavel. Se ela avancasse, o lado
    // escolhido poderia virar no meio da corrida e a ovelha tremeria contra a
    // cerca em vez de escapar.
    Sheep sheep = grazing({500.0f, kAgainstTheBottomFence}, 0);

    const std::vector<Seen> above{Seen{{500.0f, kAgainstTheBottomFence + 50.0f}, 60.0f, Role::Threat}};

    const float firstSide = decide(sheep, fenced(above)).move.x;

    for (int i = 0; i < 120; ++i)
    {
        const auto decision = decide(sheep, fenced(above));
        EXPECT_GT(firstSide * decision.move.x, 0.0f); // sempre o mesmo lado
        sheep.wander = decision.wander;               // so a fase; a posicao e outra historia
    }
}

TEST(SheepBrainTest, SheGoesAROUNDATreeInsteadOfINTOIt)
{
    // A mesma regra, outra superficie — e aqui a normal NAO e um eixo, que e
    // exatamente o caso que o `contact()` existe para responder. Este e o terceiro
    // uso dele no jogo, e o terceiro com politica diferente: aqui ninguem e
    // movido, ele so diz de que lado a saida esta.
    const Sheep sheep{{476.0f, 300.0f}};

    // UMA lista, com papeis diferentes — que e o ponto do degrau 05e: o cerebro
    // percorre uma colecao homogenea e o papel diz o que fazer com cada item.
    const std::vector<Seen> around{
        Seen{{526.0f, 300.0f}, 60.0f, Role::Threat},    // empurra para a esquerda
        Seen{{450.0f, 300.0f}, kTreeRadius, Role::Solid} // bem na frente
    };

    const auto decision = decide(sheep, seeing(around));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(decision.move.x, 0.0f, 1e-4f);           // nao entra no tronco
    EXPECT_GT(std::abs(decision.move.y), 1.0f);          // contorna
    EXPECT_NEAR(length(decision.move), kSheepFleeSpeed * kStep, 1e-4f);
}

TEST(SheepBrainTest, WithTheWayCLEARNothingChanges)
{
    // A propriedade que torna o degrau seguro: no meio do campo, sem arvore
    // nenhuma, a decisao e byte a byte a que era antes do 05d. O desvio so custa
    // alguma coisa quando ha o que desviar.
    const Sheep               sheep{{530.0f, 340.0f}};
    const std::vector<Seen> dog{Seen{{500.0f, 300.0f}, 60.0f, Role::Threat}};

    const auto decision = decide(sheep, seeing(dog));

    EXPECT_NEAR(decision.move.y / decision.move.x, 40.0f / 30.0f, 1e-4f);
    EXPECT_NEAR(length(decision.move), kSheepFleeSpeed * kStep, 1e-4f);
}

TEST(SheepBrainTest, InACORNERSheStopsButStaysALARMED)
{
    // Duas superficies fechando os dois lados: nao ha rente para onde correr. Ela
    // para — e o jogador PODE prensar, so que agora tem de usar a quina, e nao
    // qualquer pedaco de cerca.
    //
    // O comportamento continua `Fleeing`, que e o que o som e a arte leem: uma
    // ovelha encurralada nao esta pastando tranquila.
    const Sheep sheep{{kSheepRadius + 0.5f, kAgainstTheBottomFence}};

    const std::vector<Seen> fromTheField{
        Seen{{kSheepRadius + 40.0f, kAgainstTheBottomFence + 40.0f}, 60.0f, Role::Threat}};

    const auto decision = decide(sheep, fenced(fromTheField));

    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(length(decision.move), 0.0f, 1e-3f);
}

TEST(SheepBrainTest, AGrazingSheepAlsoAvoidsTheTree)
{
    // A viabilidade nao e uma regra da fuga: e uma regra do MOVIMENTO. Uma ovelha
    // pastando que entrasse na arvore e fosse expulsa pelo passo 5 teria o mesmo
    // defeito, so que devagar.
    Sheep sheep = grazing({476.0f, 300.0f}, 0);
    sheep.wander = 3.14159265f; // derivando para a esquerda, contra o tronco
    sheep.wanderTurn = 0.0f;

    const std::vector<Seen> tree{Seen{{450.0f, 300.0f}, kTreeRadius, Role::Solid}};

    const auto decision = decide(sheep, seeing(tree));

    ASSERT_EQ(decision.behaviour, Behaviour::Grazing);
    EXPECT_NEAR(decision.move.x, 0.0f, 1e-4f);
    EXPECT_NEAR(length(decision.move), kGrazeSpeed * kStep, 1e-4f);
}

TEST(SheepBrainTest, TheDriftDoesNotAdvanceWhileSheRuns)
{
    // Ela volta a pastar de onde parou — e, mais importante, e o que mantem o
    // desempate estavel durante a corrida inteira.
    Sheep sheep = grazing({500.0f, 300.0f}, 2);

    const std::vector<Seen> dog{Seen{{460.0f, 300.0f}, 60.0f, Role::Threat}};
    const std::vector<Seen> nobody;

    EXPECT_FLOAT_EQ(decide(sheep, seeing(dog)).wander, sheep.wander);
    EXPECT_NE(decide(sheep, seeing(nobody)).wander, sheep.wander);
}

TEST(SheepBrainTest, SheOnlyAvoidsWhatSheWasGIVEN)
{
    // A propriedade que o rearranjo comprou, e ela e a razao de a cerca ter virado
    // dado: **quem decide o que a ovelha enxerga e quem monta a cena**, e nao este
    // arquivo.
    //
    // A MESMA ovelha, na MESMA posicao, com a MESMA ameaca — e duas decisoes
    // diferentes, porque numa delas a cerca existe para ela e na outra nao. O
    // cerebro nao sabe o que e uma cerca; ele sabe reagir a uma superficie.
    const Sheep               sheep{{500.0f, kAgainstTheBottomFence}};
    const std::vector<Seen> above{Seen{{500.0f, kAgainstTheBottomFence + 50.0f}, 60.0f, Role::Threat}};

    const auto blind = decide(sheep, seeing(above)); // sem cerca: corre reto
    const auto seen = decide(sheep, fenced(above));  // com cerca: sai rente

    EXPECT_LT(blind.move.y, 0.0f);            // para dentro da madeira
    EXPECT_NEAR(seen.move.y, 0.0f, 1e-4f);    // rente a ela

    // E as duas na velocidade cheia: enxergar a cerca nao a faz fugir mais devagar.
    EXPECT_NEAR(length(blind.move), kStride, 1e-4f);
    EXPECT_NEAR(length(seen.move), kStride, 1e-4f);
}

// --- degrau 05g: o medo tem posto ---

TEST(SheepBrainTest, BetweenTheDogAndAWolfSheDoesNotFREEZE)
{
    // ESTE e o defeito que o degrau existe para consertar, e ele foi MEDIDO no
    // jogo antes de virar regra:
    //
    // | cenario | quanto ela vive |
    // |---|---|
    // | lobo chegando, cao longe | 3,05 s |
    // | lobo chegando, cao do outro lado | **0,52 s** |
    //
    // Seis vezes menos — e quem a matava era a ferramenta do jogador. Os dois
    // vetores se cancelavam, ela parava, e parar entre um cao e um lobo e morrer.
    const Sheep               sheep{{500.0f, 300.0f}};
    const std::vector<Seen>   pincer{dogAt({450.0f, 300.0f}), wolfAt({560.0f, 300.0f})};

    const auto decision = decide(sheep, seeing(pincer));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(length(decision.move), kStride, 1e-4f); // anda, e na velocidade cheia
    EXPECT_LT(decision.move.x, 0.0f);                   // para longe do LOBO
}

TEST(SheepBrainTest, TheRankDoesNotBLEND_TheLowerOneIsNotHeardAtAll)
{
    // A arbitragem e por ORDEM, e nao por peso: com um lobo no alcance, o cao nem
    // entra na conta. Nao ha mistura e nao ha numero para calibrar — e e isso que
    // faz o jogador conseguir dizer de quem ela esta fugindo olhando a tela.
    const Sheep sheep{{500.0f, 300.0f}};

    // O lobo exatamente ao norte. Se o cao contasse com QUALQUER peso, a fuga
    // sairia torta para o sul-oeste.
    const std::vector<Seen> both{dogAt({540.0f, 300.0f}), wolfAt({500.0f, 240.0f})};

    const auto decision = decide(sheep, seeing(both));

    EXPECT_NEAR(decision.move.x, 0.0f, 1e-4f); // exatamente para o sul
    EXPECT_GT(decision.move.y, 0.0f);
}

TEST(SheepBrainTest, AWolfOutOfRangeDoesNotSILENCETheDog)
{
    // A armadilha do posto, e ela e a mesma familia do "portao novo na frente do
    // portao antigo" do 05e: se o posto fosse consultado ANTES do alcance, um lobo
    // longe calaria o cao — e o rebanho viraria pedra na frente do jogador sem
    // nada explicar.
    //
    // O alcance vem primeiro; o posto so arbitra entre quem ja assusta.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> far{dogAt({460.0f, 300.0f}),      // 40 < 60: assusta
                                wolfAt({500.0f, 900.0f})};    // 600 > 82: nao assusta

    const auto decision = decide(sheep, seeing(far));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_GT(decision.move.x, 0.0f); // foge do CAO, para o leste
}

TEST(SheepBrainTest, TwoThreatsOfTheSAMERankStillSUM)
{
    // O posto so decide entre DIFERENTES. Entre iguais, a regra continua sendo a
    // soma de unitarios do degrau 05c.
    //
    // (A frase que estava aqui — *"inclusive o cancelamento, que e o comportamento
    // certo para dois lobos: nao ha para onde correr"* — era falsa, e o degrau 05j
    // a desfez. Ha para onde correr: pelo lado.)
    const Sheep sheep{{500.0f, 300.0f}};

    // Os dois ao norte, um a leste e um a oeste: a soma aponta para o sul.
    const std::vector<Seen> twoWolves{wolfAt({460.0f, 260.0f}), wolfAt({540.0f, 260.0f})};

    const auto decision = decide(sheep, seeing(twoWolves));

    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(decision.move.x, 0.0f, 1e-4f);
    EXPECT_GT(decision.move.y, 0.0f);
}

TEST(SheepBrainTest, ThreeWolvesAndADog_OnlyTheWolvesAreHeard)
{
    // O caso do jogo: varias ameacas de postos misturados. As tres de cima somam
    // entre si; o cao nao existe para ela.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> mixed{dogAt({500.0f, 260.0f}), wolfAt({460.0f, 300.0f}),
                                  wolfAt({470.0f, 310.0f}), wolfAt({465.0f, 290.0f})};

    const auto decision = decide(sheep, seeing(mixed));

    // Os tres lobos estao a OESTE: ela vai para leste. Se o cao (ao norte)
    // contasse, haveria componente para o sul.
    EXPECT_GT(decision.move.x, 0.0f);
    EXPECT_NEAR(decision.move.y, 0.0f, kStride * 0.4f);
    EXPECT_NEAR(length(decision.move), kStride, 1e-4f);
}

// --- degrau 05h: a vizinha ---

TEST(SheepBrainTest, SheGoesAROUNDANeighbourInsteadOfINTOHer)
{
    // O degrau 05h numa linha: a vizinha entrou na percepcao, e com isso a
    // SEPARACAO morreu — a ultima coisa no passo que movia uma ovelha sem ela ter
    // escolhido.
    //
    // Ate aqui ela atravessava a vizinha e as duas eram acomodadas depois, metade
    // para cada. Era simetrico e era correto; so nao era decisao de ninguem.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> ahead{
        dogAt({460.0f, 300.0f}),                                    // empurra para leste
        Seen{{500.0f + 2.0f * kSheepRadius - 1.0f, 300.0f}, kSheepRadius, Role::Kin}};

    const auto decision = decide(sheep, seeing(ahead));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(decision.move.x, 0.0f, 1e-4f);          // nao entra nela
    EXPECT_GT(std::abs(decision.move.y), 0.5f);         // contorna
    EXPECT_NEAR(length(decision.move), kStride, 1e-4f); // e na velocidade cheia
}

TEST(SheepBrainTest, AKinIsAvoided_ButNotFEARED)
{
    // A distincao que o papel guarda: ela desvia da vizinha, e nao **foge** dela.
    // Se `Kin` chegasse como `Threat`, o rebanho se espalharia sozinho — e o
    // achado do degrau 03 (a coesao e comprada com DISTANCIA, pelo jogador) iria
    // junto.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> neighbour{
        Seen{{500.0f + 2.0f * kSheepRadius - 1.0f, 300.0f}, kSheepRadius, Role::Kin}};

    // Sem ameaca nenhuma, uma vizinha encostada nao a tira do pasto.
    EXPECT_EQ(decide(sheep, seeing(neighbour)).behaviour, Behaviour::Grazing);
}

// --- degrau 05i: o contagio de susto ---

TEST(SheepBrainTest, SheBoltsBecauseANeighbourDID)
{
    const Sheep             sheep{{500.0f, 300.0f}};
    const std::vector<Seen> neighbour{bolting({520.0f, 300.0f}, {0.0f, 1.0f})};

    const auto decision = decide(sheep, seeing(neighbour));

    EXPECT_EQ(decision.behaviour, Behaviour::Startled);
    EXPECT_NEAR(length(decision.move), kStride, 1e-4f); // na mesma velocidade da fuga
}

TEST(SheepBrainTest, SheGoesTheSAMEWayAsHer_NotTOWARDSHer)
{
    // A distincao que protege o achado do degrau 03.
    //
    // Correr NA DIRECAO da vizinha aproximaria o rebanho de graca, e a coesao
    // deixaria de ser comprada com DISTANCIA pelo jogador — a terceira regra dos
    // boids entrando pela porta dos fundos, no ultimo degrau da serie.
    //
    // Correr no MESMO SENTIDO que ela mantem a distancia entre as duas, e so
    // aparece no susto. Isso e alinhamento, e nao coesao.
    const Sheep sheep{{500.0f, 300.0f}};

    // A vizinha esta a LESTE e dispara para o NORTE.
    const std::vector<Seen> neighbour{bolting({530.0f, 300.0f}, {0.0f, 1.0f})};

    const auto decision = decide(sheep, seeing(neighbour));

    EXPECT_NEAR(decision.move.x, 0.0f, 1e-4f); // nao vai para o lado dela
    EXPECT_GT(decision.move.y, 0.0f);          // vai para onde ela vai
}

TEST(SheepBrainTest, SEEINGBeatsHearingABOUT)
{
    // A arbitragem continua por ordem, e esta e a segunda linha dela. Se ha ameaca
    // no alcance, o que as vizinhas estao fazendo nem entra na conta.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> both{dogAt({460.0f, 300.0f}),                  // empurra para LESTE
                                 bolting({520.0f, 300.0f}, {0.0f, 1.0f})}; // e ela corre para o NORTE

    const auto decision = decide(sheep, seeing(both));

    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_GT(decision.move.x, 0.0f);
    EXPECT_NEAR(decision.move.y, 0.0f, 1e-4f) << "a vizinha entortou a fuga dela";
}

TEST(SheepBrainTest, TheStartledOneDoesNotStartleANYONEELSE)
{
    // **A regra do salto unico**, e ela e a razao de o `bolting` existir separado
    // do comportamento.
    //
    // Sem isto, duas ovelhas se assustariam uma a outra para sempre num pasto
    // vazio: A dispara porque B disparou, B continua disparando porque A esta
    // disparando, e nao ha ameaca nenhuma no campo. O panico vira um estado
    // absorvente.
    const Sheep             sheep{{500.0f, 300.0f}};
    const std::vector<Seen> neighbour{bolting({520.0f, 300.0f}, {0.0f, 1.0f})};

    const auto decision = decide(sheep, seeing(neighbour));

    ASSERT_EQ(decision.behaviour, Behaviour::Startled);
    EXPECT_FLOAT_EQ(decision.bolting.x, 0.0f);
    EXPECT_FLOAT_EQ(decision.bolting.y, 0.0f);
}

TEST(SheepBrainTest, WhoSEESThePeril_DoesPublishIt)
{
    // A outra metade: quem viu com os proprios olhos publica a direcao, e e dela
    // que o susto se espalha. E ela publica a INTENCAO, e nao o que sobrou depois
    // de desviar de um tronco — as vizinhas se contagiam do medo, e nao da arvore.
    const Sheep             sheep{{540.0f, 300.0f}};
    const std::vector<Seen> dog{dogAt({500.0f, 300.0f})};

    const auto decision = decide(sheep, seeing(dog));

    ASSERT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(decision.bolting.x, 1.0f, 1e-4f);
    EXPECT_NEAR(length(decision.bolting), 1.0f, 1e-4f);
}

TEST(SheepBrainTest, ANeighbourTooFarIsSomethingSheJustWATCHES)
{
    // O alcance do susto e MENOR que a vista (55 contra 140). Uma ovelha correndo
    // do outro lado do pasto e uma coisa que ela ve, e nao uma coisa que a tira do
    // lugar — senao um susto atravessaria o campo e o rebanho viraria um
    // interruptor.
    const Sheep sheep{{500.0f, 300.0f}};

    const std::vector<Seen> near{bolting({500.0f + kStartleReach - 5.0f, 300.0f}, {0.0f, 1.0f})};
    const std::vector<Seen> far{bolting({500.0f + kStartleReach + 5.0f, 300.0f}, {0.0f, 1.0f})};

    EXPECT_EQ(decide(sheep, seeing(near)).behaviour, Behaviour::Startled);
    EXPECT_EQ(decide(sheep, seeing(far)).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, ASkittishSheepCatchesFrightFromFARTHER)
{
    // O `alertness` vale para os dois alcances, e nao so para o das ameacas: uma
    // ovelha arisca dispara antes E se contagia de mais longe. E a mesma
    // caracteristica, entao nao vira dois numeros.
    Sheep skittish{{500.0f, 300.0f}};
    skittish.temperament.alertness = 2.0f;

    const std::vector<Seen> far{bolting({500.0f + kStartleReach + 5.0f, 300.0f}, {0.0f, 1.0f})};

    EXPECT_EQ(decide(skittish, seeing(far)).behaviour, Behaviour::Startled);
}

TEST(SheepBrainTest, AQuietNeighbourIsNotAnAlarm)
{
    // Uma vizinha parada e so uma vizinha: `Kin` continua sendo evitada, e nao
    // temida nem seguida.
    const Sheep             sheep{{500.0f, 300.0f}};
    const std::vector<Seen> calm{bolting({520.0f, 300.0f}, {})};

    EXPECT_EQ(decide(sheep, seeing(calm)).behaviour, Behaviour::Grazing);
}

// --- degrau 05j: a histerese que tirou o tremor da borda ---

TEST(SheepBrainTest, WhoIsALREADYRunningKeepsRunningALittleLonger)
{
    // O dono achou o tremor jogando: uma ovelha presa contra a cerca, com o lobo
    // distraido pelo cao, **cavalgava a borda do alcance** — saia fugindo, a
    // deriva do pasto a trazia de volta para dentro, e ela fugia de novo.
    //
    // Medido, em 8 segundos: **77 trocas de comportamento**. Com a histerese em
    // 1,10, onze.
    //
    // Nao e suavizacao — isso seria a resposta GRADUAL que o degrau 02 recusou.
    // Continuam duas linhas DURAS: comeca a fugir a 82, so para a ~90.
    Sheep sheep{{500.0f, 300.0f}};

    // A 85 do lobo: fora do alcance de COMECAR (82), dentro do de CONTINUAR (90).
    const std::vector<Seen> wolf{wolfAt({415.0f, 300.0f})};

    EXPECT_EQ(decide(sheep, seeing(wolf)).behaviour, Behaviour::Grazing);

    sheep.bolting = {1.0f, 0.0f}; // ela ja estava fugindo
    EXPECT_EQ(decide(sheep, seeing(wolf)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, TheHysteresisHasAnEND_SheDoesNotRunForever)
{
    // O alcance de continuar tambem e uma linha dura, e nao um "enquanto quiser".
    // Passou dela, ela para — senao a fuga viraria um estado do qual nao se sai.
    Sheep sheep{{500.0f, 300.0f}};
    sheep.bolting = {1.0f, 0.0f};

    const std::vector<Seen> wolf{wolfAt({405.0f, 300.0f})}; // 95 > 82 * 1,10

    EXPECT_EQ(decide(sheep, seeing(wolf)).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, TheHysteresisDoesNotStretchTheSTARTINGLine)
{
    // A promessa do degrau 02 fica intacta para quem esta parada: chegar a 82 e o
    // que faz o lobo assustar, e nao 90. O jogador continua aprendendo UM numero
    // para "quando ela dispara" — o segundo so diz quando ela sossega.
    const Sheep resting{{500.0f, 300.0f}};
    ASSERT_FLOAT_EQ(lengthSquared(resting.bolting), 0.0f);

    const std::vector<Seen> justOutside{wolfAt({500.0f - 83.0f, 300.0f})};
    const std::vector<Seen> justInside{wolfAt({500.0f - 81.0f, 300.0f})};

    EXPECT_EQ(decide(resting, seeing(justOutside)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(resting, seeing(justInside)).behaviour, Behaviour::Fleeing);
}
