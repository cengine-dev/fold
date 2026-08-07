#pragma once

#include <cstddef>

#include "fold/domain/Dog.h"
#include "fold/domain/Field.h" // Fence
#include "fold/domain/Obstacle.h"
#include "fold/domain/Sheep.h"
#include "fold/domain/Wolf.h"

namespace fold::domain {

/// O que uma coisa e **PARA MIM**.
///
/// # Papel, e nao especie — e a diferenca importa
///
/// O cerebro nunca sabe o que e um lobo. Ele sabe que ali ha uma AMEACA. Quem
/// traduz especie -> papel e o filtro de percepcao, e ele e diferente por bicho: a
/// mesma ovelha e `Kin` para outra ovelha e alvo para o lobo.
///
/// Sem isso, cada bicho novo vira um `case` novo dentro de TODO cerebro. Com isso,
/// o cerebro tem um punhado de papeis estaveis e a lista de especies cresce
/// sozinha, do lado de fora.
///
/// E o mesmo corte de sempre neste jogo: o mecanismo sem vocabulario do jogo, a
/// politica com quem a tem.
enum class Role
{
    /// Alguem de quem se foge. O `radius` e **de quao longe ele assusta** — 60 do
    /// cao, 82 do lobo —, e nao o corpo dele.
    Threat,

    /// Algo que nao se atravessa: arvore, pedra, mourao. O `radius` e o CORPO.
    Solid,

    /// Alguem que se caca. O `radius` e **de quao longe ele ROUBA a atencao** — e
    /// nao o corpo nem o alcance de nada.
    ///
    /// Zero significa "nunca rouba": ele so e escolhido por ser o mais proximo. E
    /// assim que a regra do lobo — *o cao perto vem antes de qualquer ovelha* —
    /// vira um numero em vez de um `if` sobre especie. O cao chega com 90; a
    /// ovelha, com 0.
    Prey,

    // `Kin` (uma das minhas) chega no degrau 05h, com o comportamento que a le.
    // Um valor de enum sem implementacao e uma mentira que o compilador nao pega.
};

/// Uma coisa percebida, ja com o papel que ela tem para quem a percebeu.
struct Seen
{
    Vec2  position = {};
    float radius = 0.0f;
    Role  role = Role::Solid;
};

/// O que existe no pasto, sem dono e sem opiniao.
///
/// E a lista crua que os filtros de percepcao recebem. Ninguem decide nada com
/// ela: ela e o mundo, e cada bicho tira dali o pedaco que enxerga.
struct World
{
    const Dog* dog = nullptr;

    const Wolf*  wolves = nullptr;
    std::size_t  wolfCount = 0;

    /// Ele entra aqui no degrau 05f, e nao antes: o leitor e o filtro do LOBO,
    /// para quem uma ovelha e presa. O filtro da ovelha continua sem ler isto —
    /// `Kin` chega no 05h.
    const Sheep* flock = nullptr;
    std::size_t  sheepCount = 0;

    const Obstacle* obstacles = nullptr;
    std::size_t     obstacleCount = 0;

    const Fence* fence = nullptr;
};

/// O que ESTE bicho enxerga, neste passo.
///
/// **A lista dela e a lista do que ele pode levar em conta.** O que nao esta aqui,
/// ele nao sabe — e esse contrato ja foi quebrado uma vez, no degrau 05d, quando a
/// cerca era lida direto das constantes do dominio por dentro do cerebro.
struct Perception
{
    const Seen* seen = nullptr;
    std::size_t count = 0;

    /// A cerca vem separada porque ela nao e um circulo: as normais dela SAO os
    /// eixos, e resolve-la eixo a eixo e certo justamente por isso (ver `Field.h`).
    /// Nula, ele nao a enxerga.
    const Fence* fence = nullptr;
};

} // namespace fold::domain
