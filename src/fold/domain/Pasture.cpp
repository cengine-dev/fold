#include "fold/domain/Pasture.h"

#include <utility>

#include "fold/domain/Field.h"
#include "fold/domain/Presence.h"
#include "fold/domain/Separation.h"

namespace fold::domain {
namespace {

/// O raio do cao. Ele existe so para o cao ser BLOQUEADO — o cao nunca empurra,
/// e nunca e empurrado por ninguem que nao seja solido.
inline constexpr float kDogRadius = 11.0f;

} // namespace

Pasture::Pasture(Dog dog, std::vector<Sheep> sheep, std::vector<Obstacle> obstacles, Pen pen)
    : m_dog(dog), m_flock(std::move(sheep)), m_obstacles(std::move(obstacles)), m_pen(pen)
{
}

void Pasture::step(const Command& command)
{
    // 1. O CAO ANDA.
    advance(m_dog, command);

    // 2. E e BLOQUEADO pelas ovelhas. So ele cede — a ovelha nao e empurrada, e
    //    isso e o que mantem a fronteira-titulo de pe: o cao nunca move nada, ele
    //    so nao atravessa.
    for (const Sheep& sheep : m_flock)
    {
        pushOut(m_dog.position, kDogRadius, Circle{sheep.position, kSheepRadius});
    }

    // 3. E pelos obstaculos, que sao a restricao DURA e por isso vem por ultimo.
    for (const Obstacle& obstacle : m_obstacles)
    {
        pushOut(m_dog.position, kDogRadius, Circle{obstacle.position, obstacle.radius});
    }

    // 4. AS OVELHAS FOGEM de onde o cao parou.
    for (Sheep& sheep : m_flock)
    {
        flee(sheep, m_dog);
    }

    // 5. E se acomodam: primeiro entre si, depois fora das arvores.
    for (std::size_t i = 0; i + 1 < m_flock.size(); ++i)
    {
        for (std::size_t j = i + 1; j < m_flock.size(); ++j)
        {
            separate(m_flock[i].position, m_flock[j].position, kSheepRadius);
        }
    }

    for (Sheep& sheep : m_flock)
    {
        for (const Obstacle& obstacle : m_obstacles)
        {
            pushOut(sheep.position, kSheepRadius, Circle{obstacle.position, obstacle.radius});
        }
    }

    // 6. E a CERCA por ultimo de tudo: sair do pasto nao e opcao para ninguem,
    //    nem por um quadro.
    keepInside(m_dog.position, kDogRadius);
    for (Sheep& sheep : m_flock)
    {
        keepInside(sheep.position, kSheepRadius);
    }
}

std::size_t Pasture::penned() const
{
    std::size_t count = 0;
    for (const Sheep& sheep : m_flock)
    {
        if (inside(m_pen, sheep.position))
        {
            ++count;
        }
    }
    return count;
}

bool Pasture::allPenned() const
{
    return penned() == m_flock.size();
}

} // namespace fold::domain
