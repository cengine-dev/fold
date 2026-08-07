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

    /// **Uma das minhas.** O `radius` e o CORPO dela.
    ///
    /// Chegou no degrau 05h, com o comportamento que a le — e por enquanto esse
    /// comportamento e um so: **nao passar por dentro dela**. Um `Kin` e evitado
    /// como um solido, e a diferenca entre os dois nao esta em como se desvia, e
    /// sim no que os OUTROS comportamentos fazem com cada um.
    ///
    /// O contagio de susto (degrau 05i) e quem vai precisar da distincao. Ela
    /// nasce aqui porque a alternativa — entregar a vizinha como `Solid` — faria a
    /// ovelha esbarrar num arbusto e numa irma com o mesmo nome, e o degrau
    /// seguinte teria de desfazer isso.
    Kin,
};

/// Uma coisa percebida, ja com o papel que ela tem para quem a percebeu.
///
/// # Os campos sao lidos POR PAPEL, e a ordem deles nao e livre
///
/// `radius` e alcance para uma ameaca, corpo para um solido e roubo de atencao
/// para uma presa. `rank` e `heading` so valem para ameaca e para `Kin`.
///
/// **Campo novo entra no FIM.** O `heading` nasceu no meio, entre `role` e
/// `rank`, e a inicializacao posicional aceitou calada: `Seen{p, r, role,
/// kWolfRank}` passou a construir `heading{1, 0}` e a deixar o posto em zero — o
/// degrau 05g inteiro parou de funcionar, e o compilador nao disse uma palavra.
///
/// Dois testes caíram e apontaram para o lugar certo. Sem eles, seria um jogo em
/// que o lobo deixou de ter prioridade e ninguem saberia por que.
struct Seen
{
    Vec2  position = {};
    float radius = 0.0f;
    Role  role = Role::Solid;

    /// Para uma AMEACA: quem manda quando ha mais de uma.
    ///
    /// # Por que um posto, e nao um peso
    ///
    /// Somando medos como iguais, uma ovelha entre o cao e o lobo tem os dois
    /// vetores cancelados e **congela**. Medido: ela vive **0,52 s**, contra
    /// **3,05 s** com o mesmo lobo e o cao longe. Seis vezes menos — e quem a mata
    /// e a ferramenta do jogador.
    ///
    /// A saida obvia seria dar PESO ao lobo e somar tudo. Este jogo recusa pesos
    /// desde o degrau 02, e a razao continua valendo: peso vira calibragem, e
    /// calibragem e o que torna o rebanho imprevisivel. A arbitragem aqui e a
    /// mesma do resto do cerebro — **por ordem**:
    ///
    /// > So a ameaca de maior posto e ouvida. As de posto menor nem entram na
    /// > conta.
    ///
    /// Nao ha mistura, nao ha numero para ajustar, e o jogador consegue dizer de
    /// quem a ovelha esta fugindo olhando a tela.
    ///
    /// Os valores moram com quem os tem — `kDogRank` na `Dog.h`, `kWolfRank` na
    /// `Wolf.h` —, e nao aqui: este arquivo nao sabe o que e um lobo.
    int rank = 0;

    /// Para um `Kin`: **para onde ela esta disparando**, ou nulo se nao esta.
    ///
    /// E o que o contagio de susto le (degrau 05i). Uma ovelha que ve a vizinha
    /// sair correndo nao sabe do que ela esta fugindo — sabe so que ela esta indo
    /// para algum lugar, e vai junto.
    ///
    /// **So e preenchido por quem viu a ameaca com os proprios olhos.** Quem
    /// disparou por contagio nao contagia mais ninguem — e o que impede o panico
    /// de se auto-alimentar num rebanho parado, sem ameaca nenhuma.
    Vec2 heading = {};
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
