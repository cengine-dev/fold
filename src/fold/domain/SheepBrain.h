#pragma once

#include <cstddef>

#include "fold/domain/Contact.h"    // Circle
#include "fold/domain/Perception.h" // Role, Seen, Perception

namespace fold::domain {

/// O que a ovelha decidiu FAZER neste passo.
///
/// A lista cresce com os comportamentos. Hoje sao dois; os proximos previstos sao
/// **agrupar** (aproximar-se das vizinhas quando esta tranquila) e **assustar-se
/// por contagio** (disparar porque a vizinha disparou) — e nenhum dos dois entra
/// aqui antes de existir, porque um valor de enum sem implementacao e uma mentira
/// que o compilador nao pega.
enum class Behaviour
{
    Grazing,  ///< ninguem por perto: ela pasta
    Fleeing,  ///< ha ameaca no alcance: ela corre, e sabe do que
    Startled, ///< nao viu nada, mas a vizinha disparou: ela vai junto
};

/// A decisao: QUAL comportamento, o deslocamento dele, e a fase nova da deriva.
///
/// # Tudo o que a decisao produziu esta aqui dentro
///
/// Ate o degrau 05c o `move` so era preenchido na fuga, e quem calculava o passo
/// do pasto era outra funcao, que ainda escrevia na ovelha por fora. O `Pasture`
/// tinha de saber que, naquele caso, precisava chamar outra coisa — e um
/// comportamento novo que esquecesse esse ramo simplesmente nao moveria ninguem,
/// sem ninguem perceber.
///
/// Agora o pasto aplica **duas linhas, sem ramo**:
///
/// ```cpp
/// sheep.position += decision.move;
/// sheep.wander    = decision.wander;
/// ```
///
/// Nao existe caminho em que dois movimentos se somem, nem em que nenhum
/// aconteca. A garantia deixou de depender de o chamador lembrar.
struct Decision
{
    Behaviour behaviour = Behaviour::Grazing;
    Vec2      move = {};

    /// A fase da deriva depois deste passo. **Ela nao avanca durante a fuga** — e
    /// o que faz a ovelha voltar a pastar de onde parou, e o que torna o desempate
    /// do `decide()` estavel enquanto ela corre.
    float wander = 0.0f;

    /// O que ela PUBLICA para as vizinhas: a direcao em que esta disparando de uma
    /// ameaca que viu. Nulo em `Grazing` e — de proposito — tambem em `Startled`.
    ///
    /// **Este zero e a regra do salto unico.** Quem disparou por contagio nao
    /// contagia ninguem, e sem isso duas ovelhas se assustariam uma a outra para
    /// sempre, num pasto vazio.
    Vec2 bolting = {};
};

/// O cerebro da ovelha.
///
/// # Por que ele existe: tres decisoes nao sao uma decisao
///
/// Antes do degrau 05c, o `Pasture::step()` chamava a fuga UMA VEZ POR AMEACA, e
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
/// # A ordem de PRIORIDADE, escrita porque e ela que esta sendo preparada
///
/// > **Medo ganha de tudo, sempre.** Nao se comparam intensidades: se ha ameaca
/// > no alcance, os outros comportamentos nem sao consultados.
///
/// Esta e a regra de arbitragem, e ela e por ORDEM e nao por peso. Pesos por
/// distancia — "o lobo perto puxa mais que a arvore longe" — sao a forma que
/// erra: trocam a LINHA DURA do alcance por uma curva, e o jogador perde a unica
/// coisa que consegue aprender com precisao. Com dois comportamentos a regra
/// parece obvia; ela esta escrita agora porque e o que o **agrupar** vai obedecer,
/// e porque ate o degrau 05c ela existia so como *ordem dos passos do `Pasture`*,
/// que e uma regra de prioridade escrita numa forma em que ninguem a reconhece.
///
/// # A direcao e uma escolha, e nao um residuo
///
/// A soma das fugas e de vetores UNITARIOS e sem pesos, e a velocidade e **sempre**
/// `kSheepFleeSpeed`. Mas a direcao ideal muitas vezes nao e possivel — ela bate
/// numa arvore ou na cerca —, e ate o degrau 05c a ovelha corria contra o
/// obstaculo e o mundo a devolvia depois. **A direcao final era o residuo de um
/// `clamp`, e nao uma decisao de ninguem.**
///
/// Agora ela ve antes: a componente que entra na superficie e removida, e o que
/// sobra e normalizado de volta a velocidade cheia. Ela **desliza rente** a
/// cerca em vez de se prensar nela.
///
/// Tres consequencias que a suite cobra:
///
/// - encurralada entre duas ameacas opostas, ela nao anda — mas continua
///   `Fleeing`. O estado importa sem movimento: e o que o som e a arte leem;
/// - com a saida bloqueada em todas as direcoes (uma QUINA da cerca), idem;
/// - com a fuga exatamente perpendicular a cerca, o deslize seria zero e ela
///   travaria. O desempate e a **propria deriva dela**, que esta congelada
///   durante a fuga e portanto nao muda de quadro em quadro. Duas ovelhas
///   prensadas lado a lado escapam para lados diferentes, sem sorteio nenhum.
///
/// # O que ele NAO decide
///
/// Sobreposicao com outra ovelha. Duas ovelhas no mesmo lugar e a correcao de um
/// estado ja invalido, em que cada uma cede metade — nao e escolha de nenhuma das
/// duas, e continua no `Pasture`. A linha:
///
/// > **O cerebro decide a INTENCAO; o mundo resolve a SOBREPOSICAO.**
///
/// O que ela pode ver e evitar e escolha dela; o que ja aconteceu e precisa ser
/// desfeito, nao. E por essa porta que se entra na sopa de boids.
[[nodiscard]] Decision decide(const Sheep& sheep, const Perception& around);

} // namespace fold::domain
