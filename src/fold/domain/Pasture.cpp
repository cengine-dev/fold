#include "fold/domain/Pasture.h"

#include <utility>

#include "fold/domain/Presence.h"

namespace fold::domain {

Pasture::Pasture(Dog dog, std::vector<Sheep> sheep) : m_dog(dog), m_flock(std::move(sheep))
{
}

void Pasture::step(const Command& command)
{
    advance(m_dog, command);

    for (Sheep& sheep : m_flock)
    {
        flee(sheep, m_dog);
    }
}

} // namespace fold::domain
