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

/// Uma ovelha pastando, com a deriva ja sorteada de forma DETERMINISTICA a partir
/// do indice dela.
///
/// O "sorteio" nao usa gerador nenhum: e uma conta sobre o indice. Isso e
/// deliberado — a suite precisa poder repetir uma cena inteira, e um passo com
/// RNG dentro tornaria "a mesma situacao da o mesmo resultado" uma frase falsa. E
/// a mesma disciplina que o passo fixo do degrau 02 ja tinha pago.
///
/// # E o `graze()`?
///
/// Morreu no degrau 05d, junto com o `flee()` do 05c e pelo mesmo motivo: **o
/// deslocamento do pasto virou uma das respostas do `decide()`**, e nao mais uma
/// funcao que o `Pasture` tinha de lembrar de chamar no ramo certo.
///
/// A regra que ele documentava — *ela so pasta quando NAO esta fugindo* —
/// sobreviveu inteira, e agora e verdade por construcao: o cerebro devolve UM
/// comportamento e UM deslocamento, e nao ha ramo onde os dois se somem. A
/// promessa do degrau 02 (dentro do alcance, a resposta a presenca e exatamente
/// 70) nao depende mais do cuidado de quem chama.
///
/// O que ficou neste arquivo e o que ele sempre foi de fato: os NUMEROS da
/// deriva, e a conta que sorteia uma ovelha.
[[nodiscard]] Sheep grazing(Vec2 position, std::size_t index);

} // namespace fold::domain
