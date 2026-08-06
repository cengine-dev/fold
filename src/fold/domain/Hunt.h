#pragma once

#include <cstddef>
#include <vector>

#include "fold/domain/Dog.h"
#include "fold/domain/Sheep.h"
#include "fold/domain/Wolf.h"

namespace fold::domain {

/// O que o lobo escolheu perseguir neste passo.
///
/// Ele existe para o teste poder afirmar a ESCOLHA sem depender do movimento — e
/// para a cena poder desenhar a linha do lobo ate a presa, que e o que torna a
/// ameaca legivel antes de ser tarde.
struct Prey
{
    bool  found = false;
    Vec2  position = {};
    bool  isDog = false;
    std::size_t sheep = 0; ///< so vale quando `isDog` e falso
};

/// Quem o lobo persegue AGORA: o cao, se ele estiver perto o bastante para
/// distrair; senao, a ovelha VIVA mais proxima.
///
/// # A regra inteira, e ela nao tem memoria
///
/// Nao ha maquina de estados. A cada passo o lobo olha o mundo e escolhe — e um
/// inimigo que decide pelo que esta na tela e um inimigo que o jogador consegue
/// prever. E o mesmo criterio que recusou boids na ovelha.
///
/// E nao ha pathfinding: ele anda em LINHA RETA ate o alvo, e encalha na arvore
/// como qualquer um. O ecossistema vetou busca em grade com contra-evidencia
/// (zelda e delve recusaram por escrito), e este jogo ja era o terceiro caso a
/// confirmar — o lobo e o quarto.
[[nodiscard]] Prey chooseTarget(const Wolf& wolf, const Dog& dog, const std::vector<Sheep>& flock);

} // namespace fold::domain
