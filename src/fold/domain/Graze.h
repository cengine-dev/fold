#pragma once

#include <cstddef>

#include "fold/domain/Sheep.h"

namespace fold::domain {

/// Velocidade do pasto. Um decimo da fuga (70), e o numero e escolhido para ser
/// **visivel sem ser um evento**: a ovelha se mexe, e nada do que ela faz sozinha
/// disputa atencao com o que o cao faz.
inline constexpr float kGrazeSpeed = 7.0f;

/// Quanto a direcao da deriva gira por segundo. Cada ovelha tem a sua, e e por
/// isso que o rebanho se abre com o tempo em vez de marchar em bloco.
///
/// Girar em vez de andar reto e o que torna a deriva **limitada**: uma direcao
/// fixa levaria toda ovelha ate a cerca e a deixaria la, e o pasto viraria uma
/// moldura de ovelhas. Girando, cada uma traca um arco largo — a de giro mais
/// lento faz uma volta de ~117 unidades de raio; a mais rapida, ~32.
inline constexpr float kSlowestWanderTurn = 0.06f;
inline constexpr float kFastestWanderTurn = 0.22f;

/// A ovelha pasta: gira um pouco a direcao e anda um pingo nela.
///
/// # Ela so pasta quando NAO esta fugindo
///
/// Esta e a regra que protege a promessa do degrau 02, e ela nao mora aqui — mora
/// no `Pasture::step()`, que so chama `graze()` se nenhuma fuga aconteceu no
/// passo.
///
/// O motivo: o jogo prometeu que **o alcance e uma LINHA DURA** — de um lado nada
/// acontece, do outro a ovelha vai embora a 70. Se a deriva se SOMASSE a fuga, a
/// resposta a presenca deixaria de ser exatamente 70 e passaria a depender de
/// onde cada ovelha estava no proprio ciclo. O jogador perderia a unica coisa que
/// consegue aprender com precisao.
///
/// Dentro do alcance, portanto, a ovelha faz **exatamente** o que fazia antes
/// deste degrau. A deriva vive so no silencio.
void graze(Sheep& sheep);

/// Uma ovelha pastando, com a deriva ja sorteada de forma DETERMINISTICA a partir
/// do indice dela.
///
/// O "sorteio" nao usa gerador nenhum: e uma conta sobre o indice. Isso e
/// deliberado — a suite precisa poder repetir uma cena inteira, e um passo com
/// RNG dentro tornaria "a mesma situacao da o mesmo resultado" uma frase falsa. E
/// a mesma disciplina que o passo fixo do degrau 02 ja tinha pago.
[[nodiscard]] Sheep grazing(Vec2 position, std::size_t index);

} // namespace fold::domain
