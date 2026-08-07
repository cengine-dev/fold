#pragma once

#include <vector>

#include "fold/domain/Perception.h"

namespace fold::domain {

/// O que ESTA ovelha enxerga do mundo, ja com os papeis atribuidos.
///
/// # Este arquivo e o unico que sabe traduzir especie em papel
///
/// Ele e o filtro de percepcao dela, e mora com ela porque usa **os atributos
/// dela**: a vista (`temperament.sight`) decide o que entra, e e uma
/// caracteristica que varia de ovelha para ovelha.
///
/// | o que existe no mundo | o que ela ve |
/// |---|---|
/// | o cao | `Threat`, alcance = a presenca DELE |
/// | um lobo | `Threat`, alcance = `kWolfMenace` |
/// | arvore, pedra, mourao | `Solid`, raio = o corpo |
/// | a cerca | vem a parte: nao e circulo |
/// | outra ovelha | **nada, por enquanto** — `Kin` chega no 05h com quem o le |
///
/// O `Pasture` chama isto e nao sabe de nada disso. Ele sequencia; quem sabe o que
/// um lobo significa para uma ovelha e a ovelha.
///
/// # Por que ela escreve num buffer em vez de devolver
///
/// Uma alocacao por ovelha por quadro seria desperdicio puro: a lista tem o mesmo
/// tamanho quadro apos quadro. Quem chama guarda UM vetor e o reusa.
void look(const Sheep& sheep, const World& world, std::vector<Seen>& into);

} // namespace fold::domain
