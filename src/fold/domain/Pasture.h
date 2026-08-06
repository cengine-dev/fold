#pragma once

#include <cstddef>
#include <vector>

#include "fold/domain/Dog.h"
#include "fold/domain/Sheep.h"

namespace fold::domain {

/// O pasto: o cao e o rebanho, e o passo que move os dois.
///
/// O que ele ainda NAO tem: separacao entre ovelhas e obstaculos (03), cerca e
/// redil (04), lobo (05). Aqui uma ovelha atravessa a outra, e as duas
/// atravessam o horizonte.
class Pasture
{
public:
    Pasture(Dog dog, std::vector<Sheep> sheep);

    /// Um passo de `kStep`, em DUAS passadas: o cao anda, e depois as ovelhas
    /// reagem a onde ele parou.
    ///
    /// A ordem nao e de gosto. Se as ovelhas reagissem primeiro, elas estariam
    /// fugindo da posicao do quadro ANTERIOR — e num jogo cuja mecanica inteira
    /// e "onde eu estou", reagir ao lugar errado por um quadro e a diferenca
    /// entre a regra ser legivel e ser aproximada.
    ///
    /// Ele nao devolve nada, e isso e proposital: ainda nao ha evento nenhum
    /// para relatar. O relatorio nasce no degrau em que a primeira coisa
    /// acontecer.
    void step(const Command& command);

    [[nodiscard]] const Dog& dog() const { return m_dog; }
    [[nodiscard]] Dog&       dog() { return m_dog; }

    [[nodiscard]] const std::vector<Sheep>& flock() const { return m_flock; }

    [[nodiscard]] const Sheep& sheep(std::size_t index) const { return m_flock[index]; }
    [[nodiscard]] Sheep&       sheep(std::size_t index) { return m_flock[index]; }

private:
    Dog                m_dog;
    std::vector<Sheep> m_flock;
};

} // namespace fold::domain
