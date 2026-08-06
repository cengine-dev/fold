#pragma once

#include <vector>

#include "fold/domain/Obstacle.h"
#include "fold/domain/Vec2.h"

namespace fold::domain {

/// O REDIL — o `fold` que da nome ao jogo. Chamado `Pen` no codigo so para nao
/// disputar leitura com o namespace `fold`.
///
/// Ele e um retangulo com uma ABERTURA num dos lados. Tres lados sao parede; o
/// quarto tem um vao por onde a ovelha entra — e por onde ela sai.
///
/// # Ele nao RETEM, e isso e o jogo
///
/// Nao ha porteira (ela e um aprimoramento, do degrau 07). Uma ovelha que entrou
/// pode sair pelo mesmo vao, e e dai que vem a tensao inteira:
///
/// > **Empurrar a ultima para dentro pode empurrar a primeira para fora.**
///
/// Sem isso, o jogo seria monotonico — cada ovelha entregue ficaria entregue, e a
/// unica dificuldade seria caminhar. Com isso, a boca do redil vira o lugar mais
/// perigoso do mapa, e o jogador tem de aprender a entrar por um angulo que nao
/// varra o que ja esta dentro.
///
/// # As paredes sao ESTACAS, e nao retangulos
///
/// Uma parede retangular exigiria colisao circulo-x-retangulo — uma segunda
/// geometria, um segundo mecanismo, e um caso que a `contact()` da task 22a nao
/// cobre. Em vez disso o redil e uma fileira de **estacas**: circulos pequenos,
/// juntos o bastante para nao caber ovelha entre eles.
///
/// Isso nao e esperteza — e o mesmo criterio de sempre. **A parede emerge do
/// espacamento**, e o jogo ganha uma quarta politica sobre o MESMO mecanismo em
/// vez de um mecanismo novo. E, de quebra, um redil de estacas e o que um redil
/// de verdade e.
struct Pen
{
    Vec2 min = {};
    Vec2 max = {};

    /// O vao fica no lado direito (x == max.x), entre estes dois `y`.
    float openingFrom = 0.0f;
    float openingTo = 0.0f;
};

inline constexpr float kPostRadius = 6.0f;

/// Distancia entre estacas vizinhas. MENOR que o diametro delas, para as bordas
/// se sobreporem: uma fileira com folga seria uma cerca com buracos, e a ovelha
/// (raio 9) passaria por qualquer vao de 18.
inline constexpr float kPostSpacing = 10.0f;

/// A ovelha esta dentro do redil?
///
/// O CENTRO dentro do retangulo, e nada de raio: uma ovelha meio dentro esta
/// meio fora, e o jogo precisa de uma resposta, nao de um meio-termo. E a mesma
/// escolha do Cue, onde a bola caia pelo centro e nao pela borda.
[[nodiscard]] bool inside(const Pen& pen, Vec2 position);

/// As estacas do redil, prontas para virarem obstaculos como qualquer arvore.
[[nodiscard]] std::vector<Obstacle> posts(const Pen& pen);

} // namespace fold::domain
