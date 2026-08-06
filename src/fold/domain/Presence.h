#pragma once

#include "fold/domain/Dog.h"
#include "fold/domain/Sheep.h"

namespace fold::domain {

/// A ovelha foge de um PONTO, se ele estiver dentro do alcance dado.
///
/// Ela recebe posicao e raio em vez de um `Dog`, e isso mudou no degrau 05: o
/// lobo tambem espanta, com outro raio (`kWolfMenace`, maior). **Uma regra, dois
/// chamadores** — a alternativa seria uma segunda funcao de fuga com o mesmo
/// corpo, que e a duplicacao que este ecossistema mais persegue.
///
/// # Esta e a REGRA INTEIRA, e o tamanho dela e o ponto
///
/// A forma obvia que erra estava nomeada antes da primeira linha do jogo:
/// **boids** — separacao, alinhamento e coesao somados com pesos ajustaveis.
/// Ela foi recusada por dois motivos, e nenhum e de gosto:
///
/// 1. **e um modelo de APARENCIA.** O Reynolds fez aquilo em 1986 para
///    animacao, e nao para jogabilidade. Com tres forcas somadas por pesos, o
///    jogador deixa de prever o rebanho — e um jogo de habilidade em que nao da
///    para prever vira um jogo de sorte;
/// 2. **nao e testavel.** Um teste sobre a soma de tres forcas so pode afirmar
///    "a soma deu este vetor", que e reescrever o codigo dentro do teste.
///
/// No lugar dela, duas regras geometricas e verificaveis: **fugir** (aqui) e
/// **nao se sobrepor** (degrau 03). E a terceira regra dos boids — a coesao —
/// **cai de graca**: ovelhas empurradas pelo mesmo cao vao para o mesmo lado.
/// E a regra que nao precisa existir.
///
/// # Encostar no alcance nao e estar dentro dele
///
/// A comparacao e `<`, e nao `<=`: exatamente na borda, a ovelha nao se mexe. E
/// a mesma escolha que a tabela, a cacapa e o contato entre bolas do Cue
/// fizeram, e ela vale por um motivo pratico — sem isso, uma ovelha parada
/// exatamente no limite fugiria um pingo por quadro, para sempre.
///
/// # O cao NUNCA empurra
///
/// A ovelha reage a PRESENCA, e nao ao contato — e esta funcao nao conhece o
/// raio do cao nem o dela. Empurrar por colisao mataria a fronteira-titulo:
/// viraria empurrar caixas, e o objeto do controle voltaria a ser o objeto do
/// jogo.
void flee(Sheep& sheep, Vec2 from, float radius);

} // namespace fold::domain
