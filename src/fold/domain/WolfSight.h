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
/// | outro lobo | nada: ele nao cede nem se importa (`kWolfYieldsToWolf` = 0) |
/// | arvore, pedra, cerca | **nada, e isso e a divida deste degrau** |
///
/// # O lobo nao olha por onde anda
///
/// Ele nao percebe solido nenhum. Anda reto na direcao da presa, entra na arvore e
/// o `Pasture` o expulsa depois — que e **exatamente o estado em que a ovelha
/// estava antes do degrau 05d**, quando a direcao dela era o residuo de um
/// empurrao em vez de uma decisao.
///
/// Isto esta preservado de proposito: o 05f prometeu nao mexer em comportamento.
/// Mas agora e uma **ausencia escrita** em vez de uma ausencia silenciosa, e da
/// para discordar dela — que e a unica diferenca que importa.
void look(const Wolf& wolf, const World& world, std::vector<Seen>& into);

} // namespace fold::domain
