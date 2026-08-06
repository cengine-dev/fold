#include "fold/domain/SheepBrain.h"

#include <cmath>

#include "fold/domain/Dog.h"   // kStep
#include "fold/domain/Graze.h" // kGrazeSpeed

namespace fold::domain {

Decision decide(const Sheep& sheep, const Perception& around)
{
    // A SOMA DAS FUGAS, em vetores unitarios e sem peso nenhum.
    //
    // Cada ameaca contribui com uma direcao, e so. Uma ameaca perto nao empurra
    // mais que uma longe — quem decide se ela conta e o alcance, que ja e uma
    // linha dura. Dar peso por distancia seria trocar a linha por uma curva, e o
    // jogador deixaria de conseguir prever o rebanho.
    Vec2 away;
    int  scaring = 0;

    for (std::size_t i = 0; i < around.threatCount; ++i)
    {
        const Threat& threat = around.threats[i];

        // O TEMPERAMENTO entra aqui, e so aqui: ele estica ou encolhe o alcance
        // percebido. Uma ovelha mansa (alertness < 1) deixa o cao chegar mais
        // perto; uma arisca dispara antes. Com o valor padrao (1), o alcance e
        // exatamente o do degrau 02.
        const float reach = threat.radius * sheep.temperament.alertness;

        const Vec2  gap = sheep.position - threat.position;
        const float distanceSquared = lengthSquared(gap);

        if (distanceSquared >= reach * reach || distanceSquared == 0.0f)
        {
            continue; // fora do alcance, na borda dele, ou em cima dela
        }

        away += normalized(gap);
        ++scaring;
    }

    if (scaring > 0)
    {
        const Vec2 direction = normalized(away);

        // A soma pode dar ZERO: duas ameacas em lados exatamente opostos se
        // cancelam. Ela esta encurralada, e nao ha para onde correr — entao ela
        // nao corre, mas continua ASSUSTADA. O estado importa mesmo sem
        // movimento: e o que o som e a arte leem, e o que impede a ovelha de
        // pastar tranquila entre dois lobos.
        return {Behaviour::Fleeing, direction * (kSheepFleeSpeed * kStep)};
    }

    // Silencio. O deslocamento do pasto sai do proprio estado dela, e por isso o
    // cerebro nao o calcula aqui — quem gira a deriva e o `graze()`, que e quem
    // tem o direito de escrever no `wander`.
    return {Behaviour::Grazing, {}};
}

} // namespace fold::domain
