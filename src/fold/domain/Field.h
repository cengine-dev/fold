#pragma once

#include "fold/domain/Vec2.h"

namespace fold::domain {

/// O pasto cercado, em unidades. Ninguem sai daqui — nem o cao, nem a ovelha.
///
/// As dimensoes sobem para o dominio AGORA porque so agora elas decidem uma
/// regra. Ate o degrau 03 elas eram constantes de tela (um pedaco desenhado), e
/// morar nos dois lugares teria sido o anti-padrao de sempre: o pasto do dominio
/// e o pasto desenhado seriam dois pastos.
///
/// O mapa cresce no degrau 09, junto com a camera. Por enquanto ele cabe na tela,
/// e cresce so quando existir quem o mostre por partes.
inline constexpr float kFieldWidth = 1200.0f;
inline constexpr float kFieldHeight = 460.0f;

/// A cerca, como um RETANGULO que da para passar adiante.
///
/// Ela virou um tipo no degrau 05d, quando a ovelha passou a decidir para onde
/// correr sabendo que a cerca esta la. Antes disso o cerebro lia as constantes
/// acima por conta propria — o que quebrava o contrato escrito na `Perception`
/// (*"o que nao esta la, ela nao sabe"*) e, pior, tornava impossivel montar uma
/// cena sem cerca: todo teste do rebanho tinha de ser armado no meio do campo
/// para nao esbarrar nela sem querer.
struct Fence
{
    Vec2 min = {};
    Vec2 max = {};
};

/// A cerca DESTE pasto. O mapa cresce no degrau 09, e este e o unico lugar que
/// vai precisar saber disso.
inline constexpr Fence kFence{{0.0f, 0.0f}, {kFieldWidth, kFieldHeight}};

/// Grampeia uma posicao dentro da cerca, respeitando o raio de quem esta ali.
///
/// # Resolver EIXO A EIXO aqui e certo, e o Cue explicou por que
///
/// A revisao do Cue deixou a frase que decide isto:
///
/// > **O erro nunca foi usar os eixos: foi usa-los quando a normal nao e um
/// > deles.**
///
/// Quatro cercas perpendiculares sao quatro restricoes INDEPENDENTES, e as
/// normais delas SAO os eixos: grampear `x` nao muda nada do que `y` decide, e a
/// ordem entre os dois nao altera o resultado nem na quina. E por isso que este
/// arquivo nao usa o `contact()` — usa-lo aqui seria aplicar a ferramenta da
/// normal arbitraria a um caso que nao tem normal arbitraria.
///
/// # E aqui nao ha quique
///
/// A cerca nao devolve ninguem: ela SEGURA. Uma ovelha empurrada contra ela para,
/// e usa-la a favor — prensar o rebanho contra ela — e a primeira tatica que o
/// jogo ensina.
///
/// **O degrau 05d refinou isso, e nao o desfez.** A ovelha agora ve a cerca antes
/// de correr e sai RENTE a ela em vez de se enfiar na madeira e ser grampeada
/// depois. Prensar continua funcionando — ninguem sai do pasto —, so que o
/// rebanho escorre ao longo da cerca em vez de se amontoar num ponto, que e como
/// se move um rebanho rente a uma cerca de verdade. Quem quiser parar uma ovelha
/// de vez usa a QUINA, onde as duas superficies fecham os dois lados.
///
/// Este `keepInside()` continua existindo e continua sendo chamado por ultimo, no
/// passo 7 do `Pasture` — mas mudou de papel: ele era quem decidia onde a ovelha
/// acabava, e agora e a **garantia** de que ninguem sai do pasto, para os casos
/// que a decisao nao cobre (o empurrao entre duas ovelhas, o lobo, o cao).
void keepInside(Vec2& position, float radius);

/// Onde `position` PARA se esta cerca a segurar — sem mexer em nada.
///
/// Existe para o cerebro poder perguntar *"este passo entra na cerca?"* antes de
/// dar o passo. E ele e a mesma conta que o `keepInside()` faz, de proposito: se
/// fossem duas contas parecidas, a ovelha e a cerca poderiam discordar sobre onde
/// a cerca esta — e discordariam justamente na quina, que e o caso raro.
[[nodiscard]] Vec2 heldInside(Vec2 position, float radius, const Fence& fence);

} // namespace fold::domain
