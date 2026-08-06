#pragma once

#include "fold/domain/Vec2.h"

namespace fold::domain {

/// Um circulo. Escrito com a MESMA forma do `cengine::collision2d::Circle`, de
/// proposito — ver abaixo.
struct Circle
{
    Vec2  center = {};
    float radius = 0.0f;
};

/// O que a deteccao encontrou, e o suficiente para o jogo RESPONDER.
///
/// # Esta e a segunda evidencia da task 22a, e ela nasce na forma que vai subir
///
/// A revisao do Cue redesenhou a task 22 da engine e deixou esta API escrita,
/// com o argumento pronto:
///
/// > O `intersects(Circle, Circle)` calcula o vetor entre os centros e a
/// > distancia **e joga os dois fora** para devolver `bool` — e e exatamente
/// > isso que separar dois circulos precisa. A candidata nao e "resolucao de
/// > colisao" (que e politica): e **deteccao que devolve o suficiente para o
/// > jogo responder**.
///
/// Este arquivo e a segunda evidencia (1/2 -> 2/2), e ele e escrito com os
/// mesmos nomes e a mesma assinatura que o degrau 10 vai promover, para que a
/// extracao seja um MOVIMENTO e nao uma reescrita.
///
/// # O que ele NAO faz, e por que isso importa
///
/// Ele nao move ninguem, nao escolhe quem cede, nao decide o que o contato
/// significa. Isso e politica, e mora no `Separation.h` — onde duas ovelhas
/// dividem o empurrao pela metade, e uma ovelha contra uma arvore cede sozinha.
///
/// **O mesmo mecanismo, tres politicas diferentes, no mesmo jogo.** E o que
/// prova que o corte esta no lugar certo.
struct Contact
{
    bool touching = false;

    /// Unitario, de `a` para `b`. Nulo quando nao ha contato.
    Vec2 normal = {};

    /// Quanto eles se penetram. Zero quando nao ha contato.
    float depth = 0.0f;
};

/// Os dois circulos se tocam? E, se sim, por onde e quanto?
///
/// **Encostar NAO conta**: a soma dos raios exata devolve `touching == false`. E
/// a mesma escolha que o alcance da presenca fez, e que a tabela, a cacapa e o
/// contato entre bolas do Cue fizeram — sem ela, duas ovelhas paradas lado a lado
/// virariam um contato por quadro, para sempre.
///
/// **Centros coincidentes** tambem devolvem `false`: nao ha normal, e portanto
/// nao ha resposta certa. Quem chama so precisa nao receber um vetor invalido.
[[nodiscard]] Contact contact(const Circle& a, const Circle& b);

} // namespace fold::domain
