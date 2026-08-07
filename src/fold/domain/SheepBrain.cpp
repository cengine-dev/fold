#include "fold/domain/SheepBrain.h"

#include <cmath>

#include "fold/domain/Avoidance.h" // viable
#include "fold/domain/Dog.h"       // kStep
#include "fold/domain/Graze.h"     // kGrazeSpeed

namespace fold::domain {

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
        return {Behaviour::Fleeing, viable(sheep.position, wanted, kSheepRadius, around, sheep.wander, attempts),
                sheep.wander};
    }

    // Silencio: ela pasta. Gira um pouco a direcao e anda um pingo nela — e
    // desvia do solido em vez de entrar nele e ser expulsa depois.
    const float wander = sheep.wander + sheep.wanderTurn * kStep;
    const Vec2  wanted = Vec2{std::cos(wander), std::sin(wander)} * (kGrazeSpeed * kStep);

    return {Behaviour::Grazing, viable(sheep.position, wanted, kSheepRadius, around, wander, attempts), wander};
}

} // namespace fold::domain
