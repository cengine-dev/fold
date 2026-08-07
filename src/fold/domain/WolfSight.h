#pragma once

#include <vector>

#include "fold/domain/Perception.h"

namespace fold::domain {

/// O que ESTE lobo enxerga do mundo, ja com os papeis atribuidos.
///
/// | o que existe no mundo | o que ele ve |
/// |---|---|
/// | uma ovelha VIVA | `Prey`, roubo = 0 (so vence por proximidade) |
/// | o cao | `Prey`, roubo = `kWolfDistraction` |
/// | uma ovelha morta | **nada** — quem ja morreu nao e presa |
/// | outro lobo | **nada — e e aqui que "dois lobos se atravessam" mora** |
/// | arvore, pedra, cerca | `Solid`, raio = o corpo (a cerca vem a parte) |
///
/// # Dois lobos se atravessam, e esta ausencia e a decisao
///
/// Ate o degrau 05f-b isso era um `kWolfYieldsToWolf = 0.0f` no `Wolf.h`, lido por
/// um laco que multiplicava um empurrao por zero. Agora o lobo decide o proprio
/// caminho, e a travessia e simplesmente **nao colocar o vizinho na lista**.
///
/// Continua sendo uma pergunta em aberto, e continua sendo de quem joga: dois
/// lobos empilhados parecem um lobo so, e o jogador nao consegue contar a ameaca
/// que ve. Mudar isso e uma linha aqui — `Role::Solid` para o vizinho —, e nao um
/// numero de calibragem em outro arquivo.
///
/// # Ele olha por onde anda desde o 05f-b, e ate ali nao olhava
///
/// Antes disso ele andava reto na direcao da presa, entrava na arvore, e o
/// `Pasture` o expulsava depois — **exatamente o estado em que a ovelha estava
/// antes do 05d**, quando a direcao dela era o residuo de um empurrao.
///
/// Medido: em 1800 passos de uma cena apertada, a correcao externa disparava 118
/// vezes para o lobo e ZERO para a ovelha. O empurrao era o volante dele.
void look(const Wolf& wolf, const World& world, std::vector<Seen>& into);

} // namespace fold::domain
