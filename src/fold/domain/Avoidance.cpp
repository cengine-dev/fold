#include "fold/domain/Avoidance.h"

#include <cmath>

#include "fold/domain/Contact.h" // contact(), Circle
#include "fold/domain/Field.h"   // heldInside()

namespace fold::domain {
namespace {

/// Abaixo disto uma direcao e considerada NULA. Ela chega aqui vinda de uma
/// subtracao entre unitarios quase opostos, e o que importa nao e o valor exato:
/// e nao normalizar ruido de arredondamento e sair andando numa direcao que
/// ninguem escolheu.
inline constexpr float kFlat = 1e-6f;

/// Quantas superficies cabem numa tentativa. A cerca contribui com no maximo duas
/// (os dois eixos de uma quina), e o resto sao solidos encostados ao mesmo tempo.
inline constexpr std::size_t kMaxSurfaces = 8;

struct Blocked
{
    /// Unitarios, apontando para o lado LIVRE de cada superficie.
    Vec2        outward[kMaxSurfaces] = {};
    std::size_t count = 0;

    void add(const Vec2 direction)
    {
        if (count < kMaxSurfaces)
        {
            outward[count++] = direction;
        }
    }
};

/// Remove de `direction` a componente que ENTRA na superficie, e deixa intacta a
/// que corre rente. Se ela ja se afasta (`into >= 0`), nada acontece: uma
/// superficie so restringe o lado dela.
[[nodiscard]] Vec2 slideAlong(const Vec2 direction, const Vec2 outward)
{
    const float into = dot(direction, outward);
    return into < 0.0f ? direction - outward * into : direction;
}

/// As superficies que tornam `landing` PIOR do que `from` ja e.
///
/// # Duas escolhas que parecem detalhe e decidem o resultado
///
/// **O criterio e PIORAR, e nao tocar.** Um passo que termina encostado, mas menos
/// enfiado do que se estava, e um passo bom — e um que sai de dentro tambem. Se o
/// criterio fosse o contato, quem nascesse dentro de um tronco nunca sairia, e
/// quem raspa a casca ficaria travado.
///
/// **A normal e medida em `from`, e nao em `landing`.** E o que garante que
/// deslizar TIRE de perto em vez de deixar raspando:
///
/// > De um ponto a distancia `d >= r` do centro, um passo de tamanho `s`
/// > perpendicular ao raio termina a `sqrt(d² + s²)`, que e **sempre maior que
/// > `d`**.
///
/// Medindo a normal no destino, o tangente era perpendicular ao raio errado, e o
/// passo terminava dentro por uma fracao — que era exatamente o que obrigava uma
/// correcao externa a existir depois.
[[nodiscard]] Blocked surfacesBetween(const Vec2 from, const Vec2 landing, const float radius,
                                      const Perception& around)
{
    Blocked blocked;

    // A CERCA, eixo a eixo. As normais dela SAO os eixos — nao ha o que medir em
    // `from`. O `heldInside()` nao move ninguem — so responde "onde isto
    // pararia?" —, e desde o degrau 05h-c ele e a UNICA coisa que o `Field.h`
    // faz com uma posicao.
    if (around.fence != nullptr)
    {
        const Vec2 held = heldInside(landing, radius, *around.fence);
        const Vec2 now = heldInside(from, radius, *around.fence);

        if (held.x != landing.x && std::abs(landing.x - held.x) > std::abs(from.x - now.x))
        {
            blocked.add(Vec2{held.x > landing.x ? 1.0f : -1.0f, 0.0f});
        }
        if (held.y != landing.y && std::abs(landing.y - held.y) > std::abs(from.y - now.y))
        {
            blocked.add(Vec2{0.0f, held.y > landing.y ? 1.0f : -1.0f});
        }
    }

    // OS SOLIDOS, pela mesma `contact()` que separa duas ovelhas e que empurra o
    // cao. E o terceiro uso dela no jogo com politica diferente: aqui ninguem e
    // movido — ela so responde de que lado a saida esta, e o quanto se esta dentro.
    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];

        // `Kin` bloqueia junto com `Solid`: para o pe, uma vizinha e tao solida
        // quanto um tronco. O que os separa e o que os OUTROS comportamentos fazem
        // com cada um — e nenhum deles mora aqui.
        if (thing.role != Role::Solid && thing.role != Role::Kin)
        {
            continue;
        }

        const Circle  solid{thing.position, thing.radius};
        const Contact ahead = contact(Circle{landing, radius}, solid);
        if (!ahead.touching)
        {
            continue; // o destino esta limpo
        }

        const Contact here = contact(Circle{from, radius}, solid);
        if (ahead.depth <= here.depth)
        {
            continue; // vai ficar igual ou melhor: nao ha o que impedir
        }

        // A normal medida em `from` — ver o cabecalho desta funcao.
        const Vec2 outward = normalized(from - thing.position);
        blocked.add(lengthSquared(outward) > kFlat ? outward : -ahead.normal);
    }

    return blocked;
}

} // namespace

Vec2 viable(const Vec2 from, const Vec2 wanted, const float radius, const Perception& around,
            const std::optional<float> tieBreak, const int attempts)
{
    const float speed = length(wanted);
    if (speed == 0.0f)
    {
        return {};
    }

    Vec2 direction = normalized(wanted);

    for (int attempt = 0; attempt < attempts; ++attempt)
    {
        const Blocked blocked = surfacesBetween(from, from + direction * speed, radius, around);
        if (blocked.count == 0)
        {
            return direction * speed; // o passo nao piora nada
        }

        for (std::size_t i = 0; i < blocked.count; ++i)
        {
            direction = slideAlong(direction, blocked.outward[i]);
        }

        // O DESEMPATE: a direcao esta determinada (rente a superficie), so falta o
        // sinal. Ver o cabecalho de `viable()`.
        if (lengthSquared(direction) < kFlat && blocked.count == 1 && tieBreak.has_value())
        {
            const Vec2  outward = blocked.outward[0];
            const Vec2  along{-outward.y, outward.x};
            const float side = dot(Vec2{std::cos(*tieBreak), std::sin(*tieBreak)}, along);

            // `side == 0` cai no lado positivo. E arbitrario, mas precisa ser
            // ESTAVEL: sortear aqui seria a tremida que este bloco evita.
            direction = side < 0.0f ? -along : along;
        }

        if (lengthSquared(direction) < kFlat)
        {
            return {}; // uma QUINA: os dois lados fechados, e nao ha rente
        }

        direction = normalized(direction);
    }

    // Orcamento esgotado sem achar saida. Ele nao anda — e o comportamento nao
    // muda, que e o que o chamador le.
    return {};
}

} // namespace fold::domain
