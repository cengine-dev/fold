#include "fold/domain/SheepBrain.h"

#include <cmath>

#include "fold/domain/Dog.h"   // kStep
#include "fold/domain/Graze.h" // kGrazeSpeed

namespace fold::domain {
namespace {

/// Abaixo disto uma direcao e considerada NULA. Ela chega aqui vinda de uma
/// subtracao entre unitarios quase opostos, e o que importa nao e o valor exato:
/// e nao normalizar ruido de arredondamento e sair correndo numa direcao que
/// ninguem escolheu.
inline constexpr float kFlat = 1e-6f;

/// Quantas superficies cabem numa tentativa. A cerca contribui com no maximo duas
/// (os dois eixos de uma quina), e o resto sao solidos encostados ao mesmo tempo.
inline constexpr std::size_t kMaxSurfaces = 8;

/// As superficies que impedem um passo de TERMINAR onde ele terminaria.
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
/// que corre rente a ela. Se ja se afasta (`into >= 0`), nada acontece: uma
/// superficie so restringe o lado dela.
[[nodiscard]] Vec2 slideAlong(const Vec2 direction, const Vec2 outward)
{
    const float into = dot(direction, outward);
    return into < 0.0f ? direction - outward * into : direction;
}

[[nodiscard]] Blocked surfacesAt(const Vec2 landing, const Perception& around)
{
    Blocked blocked;

    // A CERCA, eixo a eixo, e so se ele a enxerga. As normais dela SAO os eixos.
    // Perguntar ao `heldInside()`, a mesma conta do `keepInside()` do passo final,
    // e o que garante que ninguem discorde sobre onde a cerca esta — duas contas
    // parecidas discordariam justamente na quina, que e o caso raro.
    if (around.fence != nullptr)
    {
        const Vec2 held = heldInside(landing, kSheepRadius, *around.fence);

        if (held.x != landing.x)
        {
            blocked.add(Vec2{held.x > landing.x ? 1.0f : -1.0f, 0.0f});
        }
        if (held.y != landing.y)
        {
            blocked.add(Vec2{0.0f, held.y > landing.y ? 1.0f : -1.0f});
        }
    }

    // OS SOLIDOS, pela mesma `contact()` que separa duas ovelhas e que empurra o
    // cao. Este e o TERCEIRO uso dela no jogo, e o terceiro com politica
    // diferente: aqui ninguem e movido — ela so responde de que lado a saida esta.
    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];
        if (thing.role != Role::Solid)
        {
            continue;
        }

        const Contact touch = contact(Circle{landing, kSheepRadius}, Circle{thing.position, thing.radius});
        if (touch.touching)
        {
            blocked.add(-touch.normal); // a normal vai dela PARA o solido
        }
    }

    return blocked;
}

/// O deslocamento que ela consegue de fato fazer, na velocidade cheia do
/// comportamento que a escolheu.
///
/// # Propor, verificar, corrigir — e um ORCAMENTO
///
/// Uma correcao pode jogar dentro de outro solido, e por isso a verificacao se
/// repete. O que a faz terminar nao e a esperteza da regra: e o `attempts` da
/// ovelha. **Na quina nao existe movimento valido**, e nenhuma quantidade de
/// tentativas encontra um — o orcamento e o que transforma isso em "ela para" em
/// vez de "o quadro trava".
[[nodiscard]] Vec2 viable(const Vec2 from, const Vec2 wanted, const Perception& around, const float drift,
                          const int attempts)
{
    const float speed = length(wanted);
    if (speed == 0.0f)
    {
        return {};
    }

    Vec2 direction = normalized(wanted);

    for (int attempt = 0; attempt < attempts; ++attempt)
    {
        const Blocked blocked = surfacesAt(from + direction * speed, around);
        if (blocked.count == 0)
        {
            return direction * speed; // o caminho esta livre
        }

        for (std::size_t i = 0; i < blocked.count; ++i)
        {
            direction = slideAlong(direction, blocked.outward[i]);
        }

        // O DESEMPATE. Correndo exatamente perpendicular a uma superficie nao
        // sobra componente nenhuma e ela travaria de cara nela — que e o pior caso
        // possivel, porque e justamente o que o jogador faz de proposito.
        //
        // Aqui a decisao ja nao e "para onde" e sim **para que LADO**: a direcao
        // esta determinada (rente a superficie), e so falta o sinal. Quem o
        // escolhe e a deriva DELA, que esta congelada durante a fuga — logo a
        // escolha nao muda de quadro em quadro — e e diferente de ovelha para
        // ovelha, entao duas prensadas lado a lado escapam para lados opostos.
        //
        // Ela sai RENTE, e nao "na direcao da deriva": deixar a deriva decidir o
        // vetor inteiro poderia manda-la para longe da superficie, que e
        // exatamente para onde a ameaca esta.
        if (lengthSquared(direction) < kFlat && blocked.count == 1)
        {
            const Vec2  outward = blocked.outward[0];
            const Vec2  along{-outward.y, outward.x};
            const float side = dot(Vec2{std::cos(drift), std::sin(drift)}, along);

            // `side == 0` (deriva perpendicular a superficie) cai no lado
            // positivo. E arbitrario, mas precisa ser ESTAVEL: sortear aqui seria
            // a tremida que este bloco existe para evitar.
            direction = side < 0.0f ? -along : along;
        }

        if (lengthSquared(direction) < kFlat)
        {
            return {}; // uma QUINA: os dois lados fechados, e nao ha rente
        }

        direction = normalized(direction);
    }

    // Orcamento esgotado sem achar saida. Ela nao anda — e o comportamento nao
    // muda, que e o que o chamador le.
    return {};
}

} // namespace

Decision decide(const Sheep& sheep, const Perception& around)
{
    // A SOMA DAS FUGAS, em vetores unitarios e sem peso nenhum.
    //
    // Cada ameaca contribui com uma direcao, e so. Uma ameaca perto nao empurra
    // mais que uma longe — quem decide se ela conta e o alcance, que ja e uma
    // linha dura. Dar peso por distancia seria trocar a linha por uma curva, e o
    // jogador deixaria de conseguir prever o rebanho.
    //
    // Peso por ORIGEM e outra coisa, e chega no degrau 05g: o lobo mata e o cao
    // nao, e hoje ela trata os dois como iguais — entre os dois ela congela, e
    // congelar ali e morrer. Medido: **0,52 s de vida contra 3,05 s** com o cao
    // longe.
    Vec2 away;
    int  scaring = 0;

    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];
        if (thing.role != Role::Threat)
        {
            continue;
        }

        // O TEMPERAMENTO entra aqui, e so aqui: ele estica ou encolhe o alcance
        // percebido. Uma ovelha mansa (alertness < 1) deixa o cao chegar mais
        // perto; uma arisca dispara antes. Com o valor padrao (1), o alcance e
        // exatamente o do degrau 02.
        const float reach = thing.radius * sheep.temperament.alertness;

        const Vec2  gap = sheep.position - thing.position;
        const float distanceSquared = lengthSquared(gap);

        if (distanceSquared >= reach * reach || distanceSquared == 0.0f)
        {
            continue; // fora do alcance, na borda dele, ou em cima dela
        }

        away += normalized(gap);
        ++scaring;
    }

    const int attempts = sheep.temperament.attempts;

    // MEDO GANHA DE TUDO. A arbitragem e por ordem, e o `if` e ela por inteiro:
    // havendo ameaca no alcance, o pasto nem e consultado.
    if (scaring > 0)
    {
        // A soma pode dar ZERO: duas ameacas em lados exatamente opostos se
        // cancelam. Ela esta encurralada, e nao ha para onde correr — entao ela
        // nao corre, mas continua ASSUSTADA. O estado importa mesmo sem
        // movimento: e o que o som e a arte leem, e o que impede a ovelha de
        // pastar tranquila entre dois lobos.
        const Vec2 wanted = normalized(away) * (kSheepFleeSpeed * kStep);

        // A deriva NAO avanca enquanto ela foge: ela volta a pastar de onde
        // parou, e o desempate do `viable()` fica estavel durante a corrida.
        return {Behaviour::Fleeing, viable(sheep.position, wanted, around, sheep.wander, attempts),
                sheep.wander};
    }

    // Silencio: ela pasta. Gira um pouco a direcao e anda um pingo nela — e
    // desvia do solido em vez de entrar nele e ser expulsa depois.
    const float wander = sheep.wander + sheep.wanderTurn * kStep;
    const Vec2  wanted = Vec2{std::cos(wander), std::sin(wander)} * (kGrazeSpeed * kStep);

    return {Behaviour::Grazing, viable(sheep.position, wanted, around, wander, attempts), wander};
}

} // namespace fold::domain
