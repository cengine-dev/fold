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
/// e essa e a mesma licao do degrau 03 — **encalhar e o problema do jogador**. A
/// cerca do pasto e o encalhe maior que existe, e usa-la a favor (prensar o
/// rebanho contra ela) e a primeira tatica que o jogo ensina.
void keepInside(Vec2& position, float radius);

} // namespace fold::domain
