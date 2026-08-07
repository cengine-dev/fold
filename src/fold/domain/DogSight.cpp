#include "fold/domain/DogSight.h"

namespace fold::domain {
namespace {

/// Perto o bastante para atrapalhar o proximo passo.
///
/// Nao e uma regra do jogo — e um corte de custo. Um passo do cao tem no maximo
/// `kRunSpeed * kStep` (~1,6), entao qualquer coisa alem do corpo dele mais isso
/// nao pode entrar no caminho neste quadro. A folga e generosa de proposito: um
/// numero apertado aqui viraria um bug de tunelamento no dia em que a velocidade
/// dele subisse com um aprimoramento (degrau 07).
inline constexpr float kCloseEnough = 40.0f;

[[nodiscard]] bool nearby(const Vec2 dog, const Vec2 what, const float radius)
{
    const float reach = kCloseEnough + radius;
    return lengthSquared(what - dog) < reach * reach;
}

} // namespace

void look(const Dog& dog, const World& world, std::vector<Seen>& into)
{
    into.clear();

    for (std::size_t i = 0; i < world.obstacleCount; ++i)
    {
        const Obstacle& obstacle = world.obstacles[i];
        if (nearby(dog.position, obstacle.position, obstacle.radius))
        {
            into.push_back(Seen{obstacle.position, obstacle.radius, Role::Solid});
        }
    }

    // A OVELHA VIVA, como SOLIDO. Ver o cabecalho: do lado dele ela e uma parede,
    // e do lado dela ele nao e obstaculo nenhum. Essa assimetria e o jogo.
    for (std::size_t i = 0; i < world.sheepCount; ++i)
    {
        const Sheep& sheep = world.flock[i];
        if (sheep.alive && nearby(dog.position, sheep.position, kSheepRadius))
        {
            into.push_back(Seen{sheep.position, kSheepRadius, Role::Solid});
        }
    }
}

} // namespace fold::domain
