#pragma once

#include <vector>

#include "fold/domain/Perception.h"

namespace fold::domain {

/// O que o cao nao atravessa.
///
/// | o que existe no mundo | o que ele ve |
/// |---|---|
/// | arvore, pedra, mourao | `Solid` |
/// | uma ovelha VIVA | **`Solid` tambem** |
/// | a cerca | vem a parte: nao e circulo |
/// | uma ovelha morta, um lobo | nada |
///
/// # A ovelha e SOLIDA para ele, e essa palavra e a fronteira-titulo
///
/// Do lado dele ela e uma parede; do lado dela, ele nao existe como obstaculo —
/// nao ha nada no `SheepSight` que entregue o cao como solido. **A assimetria e o
/// jogo inteiro:** ele nunca empurra nada, e move o rebanho so pela presenca.
///
/// Ate o degrau 05h-b isso era um `pushOut` do `Pasture` com os argumentos numa
/// ordem e nunca na outra. Continua sendo uma decisao, e agora e uma que da para
/// ler.
///
/// # Ele nao tem VISTA, e nao e esquecimento
///
/// A ovelha e o lobo tem `sight` porque decidem *o que fazer* com o que veem, e
/// isso muda conforme percebem mais ou menos. O cao nao decide nada: quem decide e
/// o jogador, que enxerga a tela inteira. Dar um raio a ele seria inventar uma
/// limitacao que o jogador nao tem.
///
/// O que ele precisa e so do que esta perto o bastante para atrapalhar o proximo
/// passo — e isso e uma questao de custo, nao de regra.
void look(const Dog& dog, const World& world, std::vector<Seen>& into);

} // namespace fold::domain
