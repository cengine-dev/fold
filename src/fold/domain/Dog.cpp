#include "fold/domain/Dog.h"

namespace fold::domain {

bool running(const Dog& dog, const Command& command)
{
    // Sem folego nao corre, e sem QUERER tambem nao. As duas condicoes moram
    // aqui, num lugar so, porque a cena tambem precisa da resposta (para
    // desenhar) e ninguem deve recalcula-la.
    return command.running && !dog.winded && dog.stamina > 0.0f;
}

void advance(Dog& dog, const Command& command)
{
    const bool sprinting = running(dog, command);

    if (sprinting)
    {
        dog.stamina -= kStaminaDrainPerSecond * kStep;
        if (dog.stamina <= 0.0f)
        {
            dog.stamina = 0.0f;
            dog.winded = true; // e so sai disso em `kWindedUntil`
        }
    }
    else
    {
        dog.stamina += kStaminaRecoverPerSecond * kStep;
        if (dog.stamina >= kMaxStamina)
        {
            dog.stamina = kMaxStamina;
        }
        if (dog.winded && dog.stamina >= kWindedUntil)
        {
            dog.winded = false;
        }
    }

    // A normalizacao acontece AQUI, e nao na cena: uma direcao de duas teclas
    // somadas tem comprimento 1,41, e sem isto a diagonal andaria 41% mais
    // rapido — o bug mais antigo dos jogos de oito direcoes.
    const float speed = sprinting ? dog.runSpeed : dog.walkSpeed;
    dog.position += normalized(command.direction) * (speed * kStep);
}

float hurt(Dog& dog, const float damage)
{
    const float taken = damage * (1.0f - dog.defense);

    dog.health -= taken;
    if (dog.health < 0.0f)
    {
        dog.health = 0.0f;
    }

    return taken;
}

} // namespace fold::domain
