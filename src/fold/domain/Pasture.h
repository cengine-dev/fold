#pragma once

#include <cstddef>
#include <vector>

#include "fold/domain/Dog.h"
#include "fold/domain/Field.h"
#include "fold/domain/Obstacle.h"
#include "fold/domain/Pen.h"
#include "fold/domain/Sheep.h"

namespace fold::domain {

/// O pasto: o cao, o rebanho, o que atrapalha os dois, a cerca e o redil.
///
/// O que ele ainda NAO tem: o lobo (05).
class Pasture
{
public:
    /// As ESTACAS do redil entram na lista de obstaculos junto com as arvores, e
    /// nada no passo distingue umas das outras. Um redil que precisasse de codigo
    /// proprio para bloquear seria um segundo mecanismo fazendo o trabalho do
    /// primeiro.
    Pasture(Dog dog, std::vector<Sheep> sheep, std::vector<Obstacle> obstacles = {}, Pen pen = {});

    /// Um passo de `kStep`, em CINCO passadas, nesta ordem:
    ///
    /// 1. o **cao anda**;
    /// 2. o cao e **bloqueado** pelas ovelhas;
    /// 3. o cao e **bloqueado** pelos obstaculos;
    /// 4. as **ovelhas fogem** de onde o cao parou;
    /// 5. as ovelhas se **separam** entre si, saem dos obstaculos, e por fim
    ///    ninguem passa da **cerca**.
    ///
    /// Nenhuma dessas ordens e de gosto:
    ///
    /// - **o cao antes das ovelhas**, senao elas estariam fugindo da posicao do
    ///   quadro anterior — e num jogo cuja mecanica inteira e "onde eu estou",
    ///   reagir ao lugar errado por um quadro e a diferenca entre a regra ser
    ///   legivel e ser aproximada;
    /// - **os obstaculos por ULTIMO**, dos dois lados. Eles sao a restricao dura:
    ///   a separacao entre ovelhas pode empurrar uma para dentro de uma arvore, e
    ///   e a passada dos obstaculos que garante que ninguem termina o passo
    ///   dentro de uma. E a mesma razao que punha as tabelas por ultimo no Cue;
    /// - **a CERCA depois de tudo**, porque ela e a restricao mais dura de todas:
    ///   sair do pasto nao e uma opcao para ninguem, nem por um quadro.
    ///
    /// Uma passada por par, e nao em laco ate convergir: um amontoado pode
    /// terminar o passo ainda sobreposto, e o passo seguinte continua o servico.
    /// Isso funciona porque a separacao mexe em POSICAO, e nunca em velocidade —
    /// ela nao acorda ninguem.
    ///
    /// Ele nao devolve nada, e isso e proposital: ainda nao ha evento nenhum para
    /// relatar. O relatorio nasce no degrau em que a primeira coisa acontecer.
    void step(const Command& command);

    [[nodiscard]] const Dog& dog() const { return m_dog; }
    [[nodiscard]] Dog&       dog() { return m_dog; }

    [[nodiscard]] const std::vector<Sheep>&    flock() const { return m_flock; }
    [[nodiscard]] const std::vector<Obstacle>& obstacles() const { return m_obstacles; }

    [[nodiscard]] const Sheep& sheep(std::size_t index) const { return m_flock[index]; }
    [[nodiscard]] Sheep&       sheep(std::size_t index) { return m_flock[index]; }

    [[nodiscard]] const Pen& pen() const { return m_pen; }

    /// Quantas ovelhas estao dentro do redil AGORA.
    [[nodiscard]] std::size_t penned() const;

    /// **A pergunta do GRUPO**, e a razao de este degrau existir.
    ///
    /// Ela nao e sobre uma entidade: e sobre o rebanho inteiro, e ao MESMO TEMPO.
    /// A alternativa — contar cumulativamente quem ja passou pelo redil — seria um
    /// jogo diferente e pior: cada ovelha entregue ficaria entregue, e a unica
    /// dificuldade restante seria caminhar.
    ///
    /// Sendo instantanea, a ultima ovelha e sempre a mais dificil, porque
    /// empurra-la para dentro passa perto de quem ja esta la.
    ///
    /// Rebanho vazio responde `true`, e isso nao e caso de canto por acaso:
    /// "todas dentro" e verdade quando nao ha nenhuma, e a alternativa travaria
    /// uma fase sem ovelhas para sempre.
    [[nodiscard]] bool allPenned() const;

private:
    Dog                   m_dog;
    std::vector<Sheep>    m_flock;
    std::vector<Obstacle> m_obstacles;
    Pen                   m_pen;
};

} // namespace fold::domain
