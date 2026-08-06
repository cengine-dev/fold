#pragma once

#include "fold/domain/Vec2.h"

namespace fold::domain {

/// Quanto uma ovelha ocupa. Constante do JOGO, e nao campo da ovelha: o escopo
/// fechou em ovelhas IGUAIS, e um raio por ovelha guardaria o mesmo numero N
/// vezes. Ele ganha leitor no degrau 03, com a separacao — mas ja nasce aqui
/// porque a fuga precisa saber de onde ela sai.
inline constexpr float kSheepRadius = 9.0f;

/// A velocidade da fuga, e ela e CONSTANTE — nao acelera quando o cao chega
/// perto.
///
/// A alternativa (fugir mais rapido quanto mais perto) e a escolha comum, e ela
/// foi recusada pelo mesmo motivo que os boids: **o jogador tem de conseguir
/// prever o rebanho.** Com velocidade constante, o alcance do cao e uma LINHA
/// dura — de um lado nada acontece, do outro a ovelha vai embora a 70 — e o
/// jogador aprende exatamente onde ela esta. Com resposta gradual, ele
/// aprenderia uma curva.
///
/// E o numero e maior que `kWalkSpeed` (55) e menor que `kRunSpeed` (95): andar
/// perde terreno, correr ganha.
inline constexpr float kSheepFleeSpeed = 70.0f;

/// Uma ovelha: onde ela esta.
///
/// Nao ha velocidade aqui, e isso e escolha. A ovelha nao tem inercia — ela foge
/// enquanto o cao esta perto e para no instante em que ele sai do alcance. Dar
/// inercia a ela seria dar um terceiro numero para o jogador prever, e a
/// fronteira deste jogo e justamente que a resposta a presenca seja legivel.
struct Sheep
{
    Vec2 position = {};

    /// Morta por um lobo. A ovelha continua no vetor, e o passo inteiro a pula.
    ///
    /// Um `bool` aqui merece a mesma defesa que o `pocketed` do Cue: ele diz o
    /// ESTADO de uma coisa so, e nao que TIPO de coisa ela e — e e consultado num
    /// lugar so, as passadas do `Pasture::step()`. Tira-la do vetor custaria os
    /// indices, e a contagem do redil precisa saber quantas EXISTIAM.
    bool alive = true;
};

} // namespace fold::domain
