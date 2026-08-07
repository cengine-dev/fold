#pragma once

#include "fold/domain/Contact.h"

namespace fold::domain {

/// Quanto ESTE precisa andar para deixar de estar dentro daquele.
///
/// # Ele nao move ninguem, e isso mudou no degrau 05d
///
/// Ate aqui existiam `separate()` e `pushOut()`, e os dois **escreviam na posicao
/// que recebiam**. O dono viu o problema olhando o `Pasture`:
///
/// > "A classe Separation parece estar tomando a decisao se aconteceu o contato e
/// > atualizar a position ou nao (…) A decisao de alterar a posicao nao seria de
/// > dominio da Sheep??"
///
/// A posicao de uma ovelha era escrita por QUATRO lugares diferentes num unico
/// passo — a decisao dela, a vizinha, a arvore e a cerca —, nenhum sabendo dos
/// outros, e o resultado era o que sobrasse da ultima escrita. E foi assim que o
/// `pushOut()` acabou dirigindo a ovelha em volta das arvores sem que ninguem
/// tivesse decidido isso: ele escrevia por ultimo naquele trecho, entao ele
/// ganhava.
///
/// E a mesma familia do defeito que o Counter documentou, onde eram DOIS LEITORES
/// de evento e a emenda foi *"um leitor so = um ponto de leitura"*. Aqui e o
/// espelho: muitos escritores.
///
/// Agora esta funcao **devolve o deslocamento** e nao escreve em nada. Quem
/// escreve e o passo, a vista.
///
/// # O `share` e a POLITICA, e ela mora com quem cede
///
/// Quanto do empurrao este absorve:
///
/// | valor | significado |
/// |---|---|
/// | `1.0` | ele sai inteiro — o outro nao cede nada (a arvore, a ovelha diante do cao) |
/// | `0.5` | metade cada (duas ovelhas) |
/// | `0.0` | ele nao cede (um lobo diante de outro lobo) |
///
/// **O numero nao mora aqui.** Ele mora no cabecalho de quem cede — hoje so
/// `kDogYields*`, na `Dog.h`.
///
/// # Este arquivo esta quase sem trabalho, e isso e o resultado
///
/// Ele nasceu servindo a todo mundo. A ovelha parou de precisar dele no 05h e o
/// lobo no 05f-b, os dois pelo mesmo motivo: passaram a DECIDIR sabendo o que ha
/// no caminho, e quem decide bem nao precisa ser corrigido.
///
/// **Sobrou o cao, e ele fica para sempre** — nao tem cerebro, e quem o dirige e o
/// jogador. Nao da para pedir ao jogador que evite a arvore antes de encostar
/// nela; da para segurar o cao quando ele encosta.
///
/// Ate o degrau 05d havia QUATRO politicas diferentes no jogo e nenhuma estava
/// escrita: todas eram consequencia de qual argumento o `Pasture` tinha passado
/// para qual funcao. "O cao nunca move nada" e uma decisao documentada do jogo que
/// existia apenas como um call site.
///
/// # Quem chama continua responsavel pela ORDEM
///
/// Duas ovelhas se separando tem de calcular os dois deslocamentos a partir do
/// MESMO estado anterior, senao a segunda responde a uma posicao que a primeira ja
/// mudou. Isso e ordenacao, e ordenacao e do `Pasture` — a unica coisa que so ele
/// pode fazer.
[[nodiscard]] Vec2 nudgeOut(Vec2 position, float radius, const Circle& solid, float share);

} // namespace fold::domain
