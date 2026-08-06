#pragma once

#include "fold/domain/Contact.h"
#include "fold/domain/Obstacle.h"

namespace fold::domain {

/// A POLITICA de separacao: dado um contato, quem cede e quanto.
///
/// O `contact()` responde a geometria e nao opina; aqui estao as tres opinioes
/// deste jogo, e o fato de serem TRES no mesmo jogo e o que prova que o corte
/// entre mecanismo e politica esta no lugar certo.
///
/// | quem | quem cede |
/// |---|---|
/// | ovelha x ovelha | as duas, metade para cada |
/// | ovelha x obstaculo | a ovelha, sozinha |
/// | **cao x qualquer coisa** | **o cao, sozinho** |
///
/// # A terceira e a que protege a fronteira-titulo
///
/// O cao cede sempre, e nunca empurra nada — nem a ovelha, nem a arvore. Ele e
/// **bloqueado**, e ser bloqueado nao e empurrar: a ovelha continua se movendo
/// so pela propria decisao de fugir.
///
/// Isso fecha o buraco que o degrau 02 registrou (o cao atravessava a ovelha) e
/// reforca a licao da distancia: **nao da para atravessar o rebanho em linha
/// reta.** Quem quiser chegar do outro lado rodeia — que e como se pastoreia.

/// Duas ovelhas se sobrepondo: cada uma recua metade. Devolve se houve contato.
///
/// Metade para cada porque elas sao iguais — nao ha razao para uma ceder mais. E
/// isso mexe em POSICAO, e nunca em velocidade: uma separacao que empurrasse de
/// verdade faria um rebanho parado se espalhar sozinho.
bool separate(Vec2& a, Vec2& b, float radius);

/// Tira `position` de dentro de um circulo solido. So `position` se mexe.
///
/// Serve para os tres casos em que um lado nao cede: ovelha contra obstaculo,
/// cao contra obstaculo e cao contra ovelha.
bool pushOut(Vec2& position, float radius, const Circle& solid);

} // namespace fold::domain
