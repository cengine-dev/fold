#pragma once

#include <cstddef>

#include "fold/domain/Sheep.h"

namespace fold::domain {

/// Uma coisa de que a ovelha tem medo: onde esta, e de quao longe ela ja assusta.
///
/// O cao e o lobo entram aqui do mesmo jeito, com raios diferentes. O cerebro nao
/// sabe qual e qual — e nao precisa: **medo e medo**, e a diferenca entre os dois
/// e a distancia, que ja esta no `radius`.
struct Threat
{
    Vec2  position = {};
    float radius = 0.0f;
};

/// O que a ovelha PERCEBE.
///
/// Esta struct e o contrato de entrada do cerebro, e **a lista dela e a lista do
/// que a ovelha pode levar em conta**. O que nao esta aqui, ela nao sabe.
///
/// Hoje ela ve so ameacas. As vizinhas entram no degrau em que existir um
/// comportamento que as LEIA (agrupar, contagio) — um campo que ninguem le e a
/// antecipacao que a casa cobra das libs, e a struct existir ja e a preparacao:
/// acrescentar um campo mexe num lugar, e nao em cinco chamadas.
struct Perception
{
    const Threat* threats = nullptr;
    std::size_t   threatCount = 0;
};

/// O que a ovelha decidiu FAZER neste passo.
///
/// A lista cresce com os comportamentos. Hoje sao dois; os proximos previstos sao
/// **agrupar** (aproximar-se das vizinhas quando esta tranquila) e **assustar-se
/// por contagio** (disparar porque a vizinha disparou) — e nenhum dos dois entra
/// aqui antes de existir, porque um valor de enum sem implementacao e uma mentira
/// que o compilador nao pega.
enum class Behaviour
{
    Grazing, ///< ninguem por perto: ela pasta
    Fleeing, ///< ha ameaca no alcance: ela corre
};

/// A decisao: QUAL comportamento, e o deslocamento dele.
///
/// Um comportamento e um deslocamento — nunca dois somados. E a regra central
/// deste arquivo, e a razao de ele existir (ver `decide`).
struct Decision
{
    Behaviour behaviour = Behaviour::Grazing;
    Vec2      move = {};
};

/// O cerebro da ovelha.
///
/// # Por que ele existe: tres decisoes nao sao uma decisao
///
/// Antes deste arquivo, o `Pasture::step()` chamava a fuga UMA VEZ POR AMEACA, e
/// cada chamada movia a ovelha um passo inteiro. O resultado era medido assim:
///
/// | situacao | quanto ela andava |
/// |---|---|
/// | a promessa do degrau 02 | **1,1667** |
/// | uma ameaca | 1,1667 |
/// | tres em volta (cao de um lado, dois lobos do outro) | **0,1514** |
/// | tres do mesmo lado | **3,5001** |
///
/// Cercada, ela ficava quase **paralisada** — e e exatamente ai que ela morre.
/// Nao era um numero errado: era a ausencia de um lugar onde a decisao
/// acontecesse.
///
/// # A regra de hoje, e ela e curta de proposito
///
/// 1. **alguma ameaca dentro do alcance** -> `Fleeing`. A direcao e a soma dos
///    vetores unitarios "para longe de cada uma"; a velocidade e **sempre**
///    `kSheepFleeSpeed`. Cercada por dois lobos, ela corre perpendicular a eles —
///    uma direcao sensata, uma velocidade so;
/// 2. **silencio** -> `Grazing`.
///
/// A soma e de vetores UNITARIOS, e **sem pesos**. E essa a linha que separa isto
/// de boids: nao ha nada para ajustar, e a resposta a presenca volta a ser
/// exatamente 70, sempre — que e o que o degrau 02 prometeu.
///
/// # A regra que vale para os comportamentos que ainda nao existem
///
/// > **Um comportamento e um deslocamento.** Agrupar e fugir nunca se somam;
/// > pastar e fugir nunca se somam. O cerebro ESCOLHE, e nao mistura.
///
/// E o limite que a medicao do degrau 02 impos: sob pressao a coesao nao existe —
/// as linhas de fuga divergem, e quem junta o rebanho e o JOGADOR. Um comportamento
/// de agrupar so pode viver no estado tranquilo.
[[nodiscard]] Decision decide(const Sheep& sheep, const Perception& around);

} // namespace fold::domain
