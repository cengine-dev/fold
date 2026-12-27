#include "fold/domain/SheepBrain.h"

#include <cmath>

#include "fold/domain/Avoidance.h" // viable
#include "fold/domain/Dog.h"       // kStep
#include "fold/domain/Graze.h"     // kGrazeSpeed

namespace fold::domain {
namespace {

/// Esta ameaca assusta ESTA ovelha, agora?
///
/// O TEMPERAMENTO entra aqui, e so aqui: ele estica ou encolhe o alcance
/// PERCEBIDO. Uma ovelha mansa (`alertness < 1`) deixa o cao chegar mais perto;
/// uma arisca dispara antes. Com o valor padrao (1), o alcance e exatamente o do
/// degrau 02.
///
/// Encostar no limite nao conta, e estar em cima dela tampouco — nao ha direcao
/// para fugir, e quem chama so precisa nao receber um vetor invalido.
[[nodiscard]] bool scares(const Sheep& sheep, const Seen& threat)
{
    // A HISTERESE: quem ja esta fugindo continua fugindo por mais um pedaco. Ver
    // `kKeepRunning` — inclusive o tremor que ela existe para consertar, e o que
    // ela custa.
    const bool running = lengthSquared(sheep.bolting) > 0.0f;

    const float reach =
        threat.radius * sheep.temperament.alertness * (running ? kKeepRunning : 1.0f);
    const float distanceSquared = lengthSquared(sheep.position - threat.position);

    return distanceSquared < reach * reach && distanceSquared != 0.0f;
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
    // # O MEDO TEM POSTO (degrau 05g)
    //
    // Ate aqui todo medo pesava igual, e o resultado era medido: uma ovelha entre
    // o cao e o lobo tinha os dois vetores cancelados e **congelava**. Ela vivia
    // **0,52 s**, contra **3,05 s** com o mesmo lobo e o cao longe — e quem a
    // matava era a ferramenta do jogador.
    //
    // A saida obvia seria dar peso ao lobo e somar tudo. Este jogo recusa pesos
    // desde o degrau 02, e a razao continua valendo. A arbitragem e por ORDEM,
    // como a de "medo ganha do pasto": **so o posto mais alto e ouvido**.
    //
    // Sao duas passadas sobre a mesma lista, e nao uma com peso — o que garante
    // que nao ha nada para calibrar.
    int highest = 0;
    bool anyone = false;

    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];
        if (thing.role != Role::Threat || !scares(sheep, thing))
        {
            continue;
        }

        if (!anyone || thing.rank > highest)
        {
            highest = thing.rank;
            anyone = true;
        }
    }

    Vec2  away;
    int   scaring = 0;
    Vec2  fromNearest;
    float nearest = 0.0f;

    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];

        // As de posto menor nem entram na conta: nao ha mistura. E o que faz o
        // jogador conseguir dizer de quem a ovelha esta fugindo olhando a tela.
        if (thing.role != Role::Threat || thing.rank != highest || !scares(sheep, thing))
        {
            continue;
        }

        const Vec2  gap = sheep.position - thing.position;
        const float distance = lengthSquared(gap);

        if (scaring == 0 || distance < nearest)
        {
            fromNearest = normalized(gap);
            nearest = distance;
        }

        away += normalized(gap);
        ++scaring;
    }

    const int attempts = sheep.temperament.attempts;

    // MEDO GANHA DE TUDO. A arbitragem e por ordem, e o `if` e ela por inteiro:
    // havendo ameaca no alcance, o pasto nem e consultado.
    if (scaring > 0)
    {
        Vec2 direction = normalized(away);
        Vec2 move;

        if (lengthSquared(direction) >= 1e-6f)
        {
            move = viable(sheep.position, direction * (kSheepFleeSpeed * kStep), kSheepRadius, around,
                          sheep.wander, attempts);
        }
        else
        {
            // # ESPREMIDA: a soma deu ZERO, e ela sai PELO LADO
            //
            // Duas ameacas em lados exatamente opostos se cancelam. Ate o degrau
            // 05j a ovelha parava ali, e o dono achou isso jogando — com os dois
            // lobos do pasto ladeando uma ovelha, ela ficava travada esperando ser
            // comida.
            //
            // > "se adicionarmos mais inteligencia a ovelha, provavelmente esse
            // > gap se resolveria de dentro da ovelha para fora"
            //
            // Ele estava certo, e o conserto nao precisou de ninguem de fora.
            // **Bicho espremido entre dois nao congela: ele escapa pela
            // perpendicular.** A linha que une as duas ameacas e a unica direcao
            // ruim; qualquer coisa rente a ela afasta das duas ao mesmo tempo.
            //
            // A perpendicular sai da ameaca mais proxima. Com um par oposto da no
            // mesmo — e ele e o caso comum, porque **a distancia nao desempata**:
            // dois opostos cancelam esteja um a 20 e outro a 75, ja que ambos
            // entram como vetores de comprimento 1.
            const Vec2  sideways{-fromNearest.y, fromNearest.x};
            const float side = dot(Vec2{std::cos(sheep.wander), std::sin(sheep.wander)}, sideways);

            // O lado preferido e desempatado pela deriva DELA — estavel durante a
            // fuga, e diferente entre ovelhas, entao duas espremidas lado a lado
            // saem para lados opostos.
            direction = side < 0.0f ? -sideways : sideways;
            move = viable(sheep.position, direction * (kSheepFleeSpeed * kStep), kSheepRadius, around,
                          sheep.wander, attempts);

            // # E SE ESSE LADO ESTIVER FECHADO, ELA TENTA O OUTRO
            //
            // A segunda coisa que o dono achou jogando, e a que de fato prendia a
            // ovelha: espremida entre dois lobos **e encostada na cerca**, um dos
            // sentidos da perpendicular aponta para dentro da madeira e o outro
            // para o campo livre. A deriva escolhe as cegas, e quando escolhia o
            // fechado ela desistia ali — com um tremor, porque a cada quadro
            // tentava de novo o mesmo lado bloqueado.
            //
            // Os dois sentidos afastam igualmente das ameacas: nao ha razao para
            // preferir um deles quando o outro esta livre. Isto nao e uma segunda
            // regra — e a primeira, olhando a alternativa antes de desistir.
            if (lengthSquared(move) < 1e-6f)
            {
                direction = -direction;
                move = viable(sheep.position, direction * (kSheepFleeSpeed * kStep), kSheepRadius,
                              around, sheep.wander, attempts);
            }
        }

        // A deriva NAO avanca enquanto ela foge: ela volta a pastar de onde
        // parou, e o desempate do `viable()` fica estavel durante a corrida.
        //
        // E ela PUBLICA a direcao — a intencao, e nao o que sobrou dela depois de
        // desviar de um tronco. As vizinhas se contagiam do medo dela, e nao da
        // arvore que estava no caminho.
        return {Behaviour::Fleeing, move, sheep.wander, direction};
    }

    // # NAO VIU NADA, MAS A VIZINHA DISPAROU (degrau 05i)
    //
    // A arbitragem continua por ORDEM, e esta e a segunda linha dela: **ver ganha
    // de ouvir falar**. Se ha ameaca no alcance ela foge do que viu, e o que as
    // vizinhas estao fazendo nao entra na conta.
    //
    // A direcao e a soma das disparadas das vizinhas, em unitarios e sem peso —
    // a mesma regra da fuga. Ela nao sabe do que estao fugindo; sabe so para onde
    // estao indo, e vai junto.
    //
    // **Isso e alinhamento, e nao coesao.** Ir na direcao da vizinha aproximaria
    // o rebanho de graca e desfaria o achado do degrau 03 (*a coesao e comprada
    // com DISTANCIA, pelo jogador*). Ir na MESMA direcao que ela mantem a
    // distancia entre as duas e so aparece no susto.
    Vec2 along;
    int  bolting = 0;

    for (std::size_t i = 0; i < around.count; ++i)
    {
        const Seen& thing = around.seen[i];
        if (thing.role != Role::Kin || lengthSquared(thing.heading) == 0.0f)
        {
            continue; // nao e vizinha, ou nao esta disparando
        }

        const float reach = kStartleReach * sheep.temperament.alertness;
        if (lengthSquared(sheep.position - thing.position) >= reach * reach)
        {
            continue; // longe demais para o susto pegar
        }

        along += normalized(thing.heading);
        ++bolting;
    }

    if (bolting > 0)
    {
        const Vec2 wanted = normalized(along) * (kSheepFleeSpeed * kStep);

        // A deriva NAO avanca, como na fuga: ela volta a pastar de onde parou.
        //
        // E o `bolting` sai VAZIO. Quem disparou por contagio nao contagia mais
        // ninguem — o susto anda um salto, e nao vira corrente. Sem isto, duas
        // ovelhas se assustariam uma a outra para sempre num pasto vazio.
        return {Behaviour::Startled,
                viable(sheep.position, wanted, kSheepRadius, around, sheep.wander, attempts),
                sheep.wander, {}};
    }

    // Silencio: ela pasta. Gira um pouco a direcao e anda um pingo nela — e
    // desvia do solido em vez de entrar nele e ser expulsa depois.
    const float wander = sheep.wander + sheep.wanderTurn * kStep;
    const Vec2  wanted = Vec2{std::cos(wander), std::sin(wander)} * (kGrazeSpeed * kStep);

    return {Behaviour::Grazing, viable(sheep.position, wanted, kSheepRadius, around, wander, attempts),
            wander, {}};
}

} // namespace fold::domain
