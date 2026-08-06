#pragma once

#include <cstddef>
#include <vector>

#include "fold/domain/Dog.h"
#include "fold/domain/Obstacle.h"
#include "fold/domain/Sheep.h"

namespace fold::domain {

/// O pasto: o cao, o rebanho e o que atrapalha os dois.
///
/// O que ele ainda NAO tem: cerca e redil (04), lobo (05). O pasto e infinito nas
/// bordas — o que segura alguem, por enquanto, e so uma arvore.
class Pasture
{
public:
    Pasture(Dog dog, std::vector<Sheep> sheep, std::vector<Obstacle> obstacles = {});

    /// Um passo de `kStep`, em CINCO passadas, nesta ordem:
    ///
    /// 1. o **cao anda**;
    /// 2. o cao e **bloqueado** pelas ovelhas;
    /// 3. o cao e **bloqueado** pelos obstaculos;
    /// 4. as **ovelhas fogem** de onde o cao parou;
    /// 5. as ovelhas se **separam** entre si, e depois **saem** dos obstaculos.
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
    ///   dentro de uma. E a mesma razao que punha as tabelas por ultimo no Cue.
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

private:
    Dog                   m_dog;
    std::vector<Sheep>    m_flock;
    std::vector<Obstacle> m_obstacles;
};

} // namespace fold::domain
