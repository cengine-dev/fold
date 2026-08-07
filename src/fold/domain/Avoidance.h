#pragma once

#include <optional>

#include "fold/domain/Perception.h"

namespace fold::domain {

/// O deslocamento que de fato da para fazer, na velocidade cheia do que foi
/// pedido.
///
/// # Propor, verificar, corrigir — e um ORCAMENTO
///
/// Simula o passo. Se ele terminar dentro de uma superficie, remove a componente
/// que entra nela e normaliza de volta a velocidade pedida. Uma correcao pode
/// jogar dentro de outro solido, e por isso a verificacao se repete.
///
/// O que faz isso terminar nao e a esperteza da regra: e o `attempts`. **Na quina
/// nao existe movimento valido**, e nenhuma quantidade de tentativas encontra um —
/// o orcamento e o que transforma isso em "ele para" em vez de "o quadro trava".
///
/// # Deslizar nao e ir devagar
///
/// A velocidade e sempre a que veio. Se ela caisse junto com a componente
/// removida, a resposta a presenca passaria a depender do angulo com a cerca, e a
/// promessa do degrau 02 (dentro do alcance, exatamente 70) so valeria no meio do
/// campo.
///
/// # O desempate
///
/// Indo exatamente perpendicular a uma superficie nao sobra componente nenhuma, e
/// quem anda travaria de cara nela. Ai a decisao ja nao e "para onde" e sim **para
/// que LADO**: a direcao esta determinada (rente), so falta o sinal.
///
/// Quem escolhe e o `tieBreak` — um angulo ESTAVEL de quem esta andando. Estavel
/// importa duas vezes: nao muda de quadro em quadro (nada de tremida) e e
/// diferente entre individuos, entao dois prensados lado a lado escapam para lados
/// opostos, **sem sorteio nenhum**.
///
/// A ovelha passa a propria deriva, que fica congelada durante a fuga. O lobo
/// passa o `bias` dele.
///
/// **O cao passa `std::nullopt`, e isso e o certo para ele.** Sair de lado quando
/// o jogador aperta para a frente e o jogo decidindo por ele: ninguem pediu para
/// ir de lado. Ele para, que e o que qualquer jogo faz quando voce anda de frente
/// contra uma parede. Escorregar continua acontecendo quando a direcao chega
/// TORTA — ai a componente rente e do jogador, e nao inventada.
///
/// # Este arquivo nasceu de uma medicao
///
/// Ate o degrau 05f-b ele vivia no namespace anonimo do `SheepBrain`, e o lobo nao
/// tinha nada disso: ele andava reto, entrava na arvore, e o `nudgeOut` do
/// `Pasture` o jogava pela tangente depois. Medido em 1800 passos de uma cena
/// apertada:
///
/// | correcao | disparos |
/// |---|---|
/// | ovelha x solido | **0** — o cerebro dela evita, e a correcao nunca precisa |
/// | lobo x solido | **118** — era o empurrao dirigindo o lobo |
///
/// A ovelha ja estava certa; o lobo estava exatamente onde ela estava antes do
/// 05d. O dono viu isso lendo o `Pasture`, e a medicao confirmou.
[[nodiscard]] Vec2 viable(Vec2 from, Vec2 wanted, float radius, const Perception& around,
                          std::optional<float> tieBreak, int attempts);

} // namespace fold::domain
