#include <vector>

#include <gtest/gtest.h>

#include "fold/domain/Dog.h" // kStep
#include "fold/domain/SheepBrain.h"

using fold::domain::Behaviour;
using fold::domain::decide;
using fold::domain::kSheepFleeSpeed;
using fold::domain::kStep;
using fold::domain::length;
using fold::domain::Perception;
using fold::domain::Sheep;
using fold::domain::Threat;
using fold::domain::Vec2;

namespace {

[[nodiscard]] Perception seeing(const std::vector<Threat>& threats)
{
    return {threats.data(), threats.size()};
}

constexpr float kStride = kSheepFleeSpeed * kStep;

} // namespace

TEST(SheepBrainTest, WithNothingAroundSheGrazes)
{
    const Sheep sheep{{500.0f, 300.0f}};

    EXPECT_EQ(decide(sheep, Perception{}).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, AThreatOutOfRangeIsNotAThreat)
{
    const Sheep                sheep{{500.0f, 300.0f}};
    const std::vector<Threat>  far{Threat{{900.0f, 300.0f}, 60.0f}};

    EXPECT_EQ(decide(sheep, seeing(far)).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, TheEDGEOfTheRangeIsNotInsideIt)
{
    // Mesma escolha de sempre: encostar no limite nao conta. Sem isso, uma ovelha
    // parada exatamente na borda alternaria entre pastar e fugir a cada quadro.
    const Sheep sheep{{560.0f, 300.0f}};

    const std::vector<Threat> onTheEdge{Threat{{500.0f, 300.0f}, 60.0f}};
    const std::vector<Threat> justInside{Threat{{500.01f, 300.0f}, 60.0f}};

    EXPECT_EQ(decide(sheep, seeing(onTheEdge)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(sheep, seeing(justInside)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, SheFleesDirectlyAwayFromASingleThreat)
{
    const Sheep               sheep{{530.0f, 340.0f}};
    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}};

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

    const std::vector<Threat> one{Threat{{500.0f, 300.0f}, 60.0f}};
    const std::vector<Threat> around{Threat{{500.0f, 300.0f}, 60.0f}, Threat{{560.0f, 260.0f}, 82.0f},
                                     Threat{{560.0f, 340.0f}, 82.0f}};
    const std::vector<Threat> sameSide{Threat{{500.0f, 300.0f}, 60.0f}, Threat{{505.0f, 300.0f}, 82.0f},
                                       Threat{{510.0f, 300.0f}, 82.0f}};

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
    const std::vector<Threat> pincer{Threat{{500.0f, 260.0f}, 82.0f}, Threat{{500.0f, 340.0f}, 82.0f}};

    const auto decision = decide(sheep, seeing(pincer));

    // As duas componentes verticais se cancelam; nao sobra direcao, e ela nao
    // anda — mas continua ASSUSTADA (ver o teste seguinte).
    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);

    // Com o mesmo par ligeiramente torto, ela sai pelo lado.
    const std::vector<Threat> tilted{Threat{{505.0f, 260.0f}, 82.0f}, Threat{{505.0f, 340.0f}, 82.0f}};
    const auto                sideways = decide(sheep, seeing(tilted));

    EXPECT_LT(sideways.move.x, 0.0f);                 // para longe dos dois
    EXPECT_NEAR(sideways.move.y, 0.0f, kStride * 0.2f); // e nem para cima nem para baixo
}

TEST(SheepBrainTest, PinnedBetweenTwoThreatsSheIsStillALARMED)
{
    // O estado importa mesmo sem movimento: e o que o som e a arte leem, e o que
    // impede a ovelha de pastar tranquila entre dois lobos.
    const Sheep               sheep{{500.0f, 300.0f}};
    const std::vector<Threat> pincer{Threat{{500.0f, 260.0f}, 82.0f}, Threat{{500.0f, 340.0f}, 82.0f}};

    const auto decision = decide(sheep, seeing(pincer));

    EXPECT_EQ(decision.behaviour, Behaviour::Fleeing);
    EXPECT_NEAR(length(decision.move), 0.0f, 1e-3f);
}

// --- o temperamento ---

TEST(SheepBrainTest, TheDEFAULTTemperamentPreservesTheOldGame)
{
    // A propriedade que torna o parametro seguro: o valor padrao nao muda nada. O
    // lugar esta pronto, e o jogo continua o do degrau 02 ate alguem dar outro
    // valor a uma ovelha.
    const Sheep sheep{{555.0f, 300.0f}};
    ASSERT_FLOAT_EQ(sheep.temperament.alertness, 1.0f);

    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}}; // 55 < 60

    EXPECT_EQ(decide(sheep, seeing(dog)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, ATameSheepLetsYouComeCloser)
{
    // A "ovelha temperamental" que o plano previu como escalada de fase, e ela e
    // um NUMERO e nao um tipo — a armadilha do `bool spoils` que o Counter
    // documentou.
    Sheep tame{{555.0f, 300.0f}};
    tame.temperament.alertness = 0.5f; // percebe so 30 de alcance

    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}};

    EXPECT_EQ(decide(tame, seeing(dog)).behaviour, Behaviour::Grazing);
}

TEST(SheepBrainTest, ASkittishSheepBoltsEarlier)
{
    Sheep skittish{{580.0f, 300.0f}};
    skittish.temperament.alertness = 2.0f; // percebe 120 de alcance

    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}}; // 80 > 60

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

    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}};

    EXPECT_NEAR(length(decide(calm, seeing(dog)).move), kStride, 1e-4f);
    EXPECT_NEAR(length(decide(jumpy, seeing(dog)).move), kStride, 1e-4f);
}

TEST(SheepBrainTest, TheDecisionHasNoMEMORY)
{
    // Mesma disciplina do lobo: a mesma situacao devolve a mesma escolha, sempre.
    // Um rebanho que decide pelo que aconteceu antes e um rebanho que o jogador
    // nao consegue prever.
    const Sheep               sheep{{540.0f, 300.0f}};
    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}};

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
    const std::vector<Threat> dog{Threat{{500.0f, 300.0f}, 60.0f}};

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

    const std::vector<Threat> asDog{Threat{{500.0f, 300.0f}, 60.0f}};  // 70 > 60
    const std::vector<Threat> asWolf{Threat{{500.0f, 300.0f}, 82.0f}}; // 70 < 82

    EXPECT_EQ(decide(sheep, seeing(asDog)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(sheep, seeing(asWolf)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, ABiggerReachTouchesSheepThatWereSafe)
{
    // O alcance do cao e ATRIBUTO dele, e nao constante do jogo, porque ele e o
    // primeiro aprimoramento da lista (degrau 07). Este teste guarda o efeito.
    const Sheep sheep{{620.0f, 300.0f}};

    const std::vector<Threat> small{Threat{{500.0f, 300.0f}, 60.0f}};
    const std::vector<Threat> big{Threat{{500.0f, 300.0f}, 200.0f}};

    EXPECT_EQ(decide(sheep, seeing(small)).behaviour, Behaviour::Grazing);
    EXPECT_EQ(decide(sheep, seeing(big)).behaviour, Behaviour::Fleeing);
}

TEST(SheepBrainTest, ASheepStandingExactlyOnAThreatDoesNotExplode)
{
    // Nao ha direcao para fugir, e o jogo nao alcanca este estado (o cao nunca
    // encosta na ovelha). O cerebro so precisa nao produzir um vetor invalido.
    const Sheep               sheep{{500.0f, 300.0f}};
    const std::vector<Threat> onTop{Threat{{500.0f, 300.0f}, 60.0f}};

    const auto decision = decide(sheep, seeing(onTop));

    EXPECT_EQ(decision.behaviour, Behaviour::Grazing);
    EXPECT_FLOAT_EQ(decision.move.x, 0.0f);
    EXPECT_FLOAT_EQ(decision.move.y, 0.0f);
}
