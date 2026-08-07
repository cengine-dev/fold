#pragma once

#include "fold/domain/Perception.h"

namespace fold::domain {

/// O que o lobo decidiu neste passo.
struct Hunt
{
    /// Havia alguem para cacar? Rebanho todo morto e cao fora da vista dao `false`.
    bool found = false;

    /// Onde esta a presa. Ele existe porque a CENA o le: a linha de caca que sai
    /// de cada lobo e o unico jeito de o jogador entender por que aquele lobo virou
    /// — sem ela, a IA e invisivel e parece capricho.
    Vec2 target = {};

    /// Quanto ele anda neste passo, ja na velocidade dele.
    Vec2 move = {};
};

/// O cerebro do lobo.
///
/// # Por que ele existe: a assimetria era acidental
///
/// A ovelha ganhou cerebro no degrau 05c porque um defeito forcou. O lobo nunca
/// teve, e a IA dele ficou escrita inline no passo 6 do `Pasture` — nao por
/// decisao de projeto, mas porque **o `Pasture` possui o estado**, e possuir o
/// estado e um ima: qualquer coisa que precise do cao, do rebanho e dos lobos ao
/// mesmo tempo vai parar onde eles estao.
///
/// # A escolha do alvo, sem uma palavra sobre especie
///
/// Ate aqui a regra era um `if` sobre o cao. Agora ela e uma regra sobre NUMEROS:
///
/// 1. entre as presas que estao dentro do proprio raio de roubo, vence a mais
///    proxima;
/// 2. nao havendo nenhuma, vence a mais proxima de todas.
///
/// Com o cao chegando com roubo 90 e as ovelhas com 0, isso da exatamente o
/// comportamento de sempre — e agora cabe uma presa que roube de 200, ou um cao
/// cujo roubo mude com um aprimoramento, sem tocar neste arquivo.
///
/// **Encostar no limite nao conta**, como em todo lugar deste jogo: a comparacao e
/// estrita, senao um cao parado exatamente a 90 alternaria de alvo a cada quadro.
///
/// # Sem MEMORIA, e isso e o desenho
///
/// A mesma situacao devolve a mesma escolha, sempre. Um lobo que lembrasse do
/// alvo anterior seria um lobo que o jogador nao consegue prever — e prever e a
/// unica ferramenta dele. E o que torna a distracao pelo cao uma TATICA: chegar
/// perto funciona toda vez, e parar de chegar perto para de funcionar na hora.
///
/// # O que ele NAO decide
///
/// **A mordida.** Ela escreve na ovelha e no cao, entao nao e algo que o lobo
/// aplica sozinho: e consequencia, e consequencia e do sequenciador. Fica no
/// `Pasture`, junto com a ordem em que tudo acontece.
///
/// **Por onde passar.** Ele nao percebe solido nenhum (ver `WolfSight.h`) — anda
/// reto e e expulso da arvore depois. E a divida deste degrau, e ela esta escrita.
[[nodiscard]] Hunt hunt(const Wolf& wolf, const Perception& around);

} // namespace fold::domain
