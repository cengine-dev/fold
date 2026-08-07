#pragma once

#include <cmath>

namespace fold::domain {

/// Vetor 2D COM algebra.
///
/// Ele mora aqui, e nao vem da `cengine::collision2d::Vec2`, porque aquele
/// declara por escrito nao ser uma biblioteca de algebra linear — nao tem um
/// operador sequer.
///
/// # Esta e a SEGUNDA copia, e ela e deliberada
///
/// O Cue escreveu a primeira, e a revisao dele registrou o caso como observacao
/// de UM consumidor, com a previsao ja escrita: *se a `contact()` da 22a subir,
/// a pergunta volta junto — e provavelmente a resposta e que o vetor da ENGINE
/// cresce, e nao que nasce um segundo.*
///
/// Aqui esta o segundo. E o degrau 10 vai encontrar um motivo mais forte que a
/// contagem: **a `contact()` devolve `Vec2 normal`**, e um jogo que recebe uma
/// normal sem poder multiplica-la recebeu meia resposta. As duas coisas sobem
/// juntas ou a API chega torta.
struct Vec2
{
    float x = 0.0f;
    float y = 0.0f;
};

[[nodiscard]] constexpr Vec2 operator+(Vec2 a, Vec2 b) { return {a.x + b.x, a.y + b.y}; }
[[nodiscard]] constexpr Vec2 operator-(Vec2 a, Vec2 b) { return {a.x - b.x, a.y - b.y}; }
[[nodiscard]] constexpr Vec2 operator-(Vec2 v) { return {-v.x, -v.y}; }
[[nodiscard]] constexpr Vec2 operator*(Vec2 v, float k) { return {v.x * k, v.y * k}; }
[[nodiscard]] constexpr Vec2 operator*(float k, Vec2 v) { return v * k; }

constexpr Vec2& operator+=(Vec2& v, Vec2 other)
{
    v.x += other.x;
    v.y += other.y;
    return v;
}

constexpr Vec2& operator-=(Vec2& v, Vec2 other)
{
    v.x -= other.x;
    v.y -= other.y;
    return v;
}

/// Comprimento AO QUADRADO. Existe separado de proposito: comparar distancias e
/// perguntar "esta dentro do alcance?" nao precisam da raiz, e a raiz e o unico
/// lugar desta conta que introduz erro.
[[nodiscard]] constexpr float lengthSquared(Vec2 v)
{
    return v.x * v.x + v.y * v.y;
}

/// Produto escalar.
///
/// Ele entra no degrau 05d, com quem o usa: **"este movimento entra na cerca?"**
/// e um sinal, e nada mais. Positivo, a direcao se afasta da superficie; negativo,
/// ela entra nela; zero, corre rente.
///
/// E ele reforca o argumento do degrau 10: a `contact()` devolve `Vec2 normal`, e
/// uma normal so serve para quem consegue perguntar de que lado ela aponta.
[[nodiscard]] constexpr float dot(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

[[nodiscard]] inline float length(Vec2 v)
{
    return std::sqrt(lengthSquared(v));
}

/// Devolve o vetor com comprimento 1, ou o vetor nulo se ele ja for nulo.
///
/// O caso nulo devolver zero (e nao explodir, e nao ser "indefinido") e o que
/// permite ao dominio aceitar uma direcao de teclado sem nenhuma tecla apertada
/// como "fique parado", em vez de exigir que a cena trate isso antes.
[[nodiscard]] inline Vec2 normalized(Vec2 v)
{
    const float size = length(v);
    return size == 0.0f ? Vec2{} : v * (1.0f / size);
}

} // namespace fold::domain
