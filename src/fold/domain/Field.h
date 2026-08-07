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
/// jogo ensina. O degrau 05d refinou isso e nao o desfez: a ovelha ve a cerca
/// antes de correr e sai RENTE a ela, entao o rebanho escorre ao longo em vez de
/// se amontoar num ponto. Quem quiser parar uma ovelha de vez usa a QUINA.
///
/// # E nao ha `keepInside()`, desde o degrau 05h-c
///
/// Havia: uma funcao que GRAMPEAVA a posicao, chamada por ultimo no passo, para
/// ninguem sair do pasto nem por um quadro.
///
/// Ela morreu porque os tres bichos passaram a enxergar a cerca e a decidir
/// sabendo dela. Medido em 3600 passos, com o cao empurrando na diagonal contra a
/// cerca o tempo todo: **zero disparos**.
///
/// O que sobrou nao move ninguem — so responde. E era essa a objecao do dono:
///
/// > "keepInside do Field parece ter papel na posicao dos dominios tmb (…) o que
/// > estou tentando explorar e um sistema de inteligencia para um dominio
/// > especifico, mesmo que isso custe mais loops"
///
/// Ele tinha razao. A cerca deixou de ter papel na posicao de alguem: ela virou
/// uma coisa que se PERGUNTA, e quem pergunta e a percepcao de cada um.

/// Onde `position` PARA se esta cerca a segurar — sem mexer em nada.
///
/// Existe para o cerebro poder perguntar *"este passo entra na cerca?"* antes de
/// dar o passo — e e a UNICA coisa que este arquivo faz com uma posicao.
[[nodiscard]] Vec2 heldInside(Vec2 position, float radius, const Fence& fence);

} // namespace fold::domain
