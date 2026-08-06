#pragma once

#include "fold/domain/Vec2.h"

namespace fold::domain {

/// Uma arvore ou uma pedra: um circulo solido, parado, que ninguem atravessa.
///
/// **Uma so estrutura para as duas**, e a diferenca e o RAIO. Um `enum Kind` com
/// um `bool` de comportamento seria a armadilha que o Counter documentou (o
/// `bool spoils`): duas coisas com a mesma natureza nao precisam de dois tipos.
/// A arte do degrau 11 desenha arvore ou pedra pelo tamanho, e ninguem no
/// dominio precisa saber qual e qual.
struct Obstacle
{
    Vec2  position = {};
    float radius = 0.0f;
};

inline constexpr float kTreeRadius = 17.0f;
inline constexpr float kRockRadius = 10.0f;

} // namespace fold::domain
