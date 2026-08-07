#include "ForgeGameScene.h"

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

#include "fold/app/GameRouter.h"
#include "fold/domain/Field.h"
#include "fold/domain/Graze.h"
#include "fold/domain/Obstacle.h"
#include "fold/domain/WolfBrain.h"
#include "fold/domain/WolfSight.h"
#include "fold/domain/Pen.h"
#include "fold/domain/Wolf.h"

#include "ForgeLineUi.h"
#include "ForgeUi.h"

using cengine::input::Key;
using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::grazing;
using fold::domain::kMaxStamina;
using fold::domain::kDogRadius;
using fold::domain::kRockRadius;
using fold::domain::kSheepRadius;
using fold::domain::kTreeRadius;
using fold::domain::kFieldHeight;
using fold::domain::kFieldWidth;
using fold::domain::kPostRadius;
using fold::domain::Obstacle;
using fold::domain::hunt;
using fold::domain::stalking;
using fold::domain::dead;
using fold::domain::kMaxHealth;
using fold::domain::kWolfRadius;
using fold::domain::Pen;
using fold::domain::Wolf;
using fold::domain::posts;
using fold::domain::Pasture;
using fold::domain::running;
using fold::domain::Sheep;
using fold::domain::Vec2;

namespace {

// TODAS as faixas verticais da tela, num bloco so — a licao do Counter, aplicada
// desde a primeira tela deste jogo. La os botoes escolhiam a altura num arquivo e
// os textos escolhiam a delas soltas dentro de cada `drawXxx`, e o resultado foi
// sobreposicao. A causa nao era um numero errado: era ONDE os numeros moravam.
constexpr float kTitleY = 40.0f;   // fonte 30 -> ate 70
constexpr float kVerdictY = 76.0f; // fonte 18 -> ate 94

constexpr float kStaminaY = 596.0f;
constexpr float kStaminaBarHeight = 14.0f;
constexpr float kReadoutY = 622.0f;
// `drawHints` do common desenha em (altura - 48) = 672.

/// Pixels por unidade de pasto. Um por um, por enquanto: o pasto ainda cabe na
/// tela, e a camera so chega no degrau 09 — inventar uma escala agora seria
/// escolher um numero sem ninguem para le-lo.
constexpr float kScale = 1.0f;

/// Onde o pasto aparece na janela. O TAMANHO dele subiu para `fold::domain` no
/// degrau 04, porque passou a decidir uma regra (ninguem sai) — a tela le de la e
/// so escolhe onde desenhar.
constexpr float kFieldX = 40.0f;
constexpr float kFieldY = 110.0f;


[[nodiscard]] float screenX(float unitsX)
{
    return kFieldX + unitsX * kScale;
}

[[nodiscard]] float screenY(float unitsY)
{
    return kFieldY + unitsY * kScale;
}

/// Um circulo como poligono. Nao e arte — e a unica forma de o alcance, o cao e a
/// ovelha terem RAIO na tela. A arte chega no degrau 11.
void drawCircle(float centerX, float centerY, float radius, uint32_t colorAbgr, uint32_t segments = 24)
{
    constexpr uint32_t kMaxSegments = 48;
    if (segments > kMaxSegments)
    {
        segments = kMaxSegments;
    }

    forgeline::Point points[kMaxSegments] = {};
    for (uint32_t i = 0; i < segments; ++i)
    {
        const float angle = 6.28318531f * static_cast<float>(i) / static_cast<float>(segments);
        points[i] = {centerX + radius * std::cos(angle), centerY + radius * std::sin(angle)};
    }

    forgeline::drawPolyline(points, segments, true, colorAbgr);
}

void drawBox(float x, float y, float w, float h, uint32_t colorAbgr)
{
    const forgeline::Point corners[] = {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}};
    forgeline::drawPolyline(corners, 4, true, colorAbgr);
}

/// Uma barra preenchida. O batcher so desenha linha, entao "cheio" sao alguns
/// riscos horizontais.
void drawBar(float x, float y, float width, float fraction, uint32_t colorAbgr)
{
    drawBox(x, y, width, kStaminaBarHeight, forgeui::color::kFaint);

    const float clamped = fraction < 0.0f ? 0.0f : (fraction > 1.0f ? 1.0f : fraction);
    const float filled = width * clamped;
    if (filled <= 2.0f)
    {
        return;
    }

    for (float line = y + 2.0f; line < y + kStaminaBarHeight - 1.0f; line += 2.0f)
    {
        forgeline::drawLine({x + 2.0f, line}, {x + filled - 2.0f, line}, colorAbgr);
    }
}

[[nodiscard]] std::string fixed0(float value)
{
    char buffer[32] = {};
    std::snprintf(buffer, sizeof(buffer), "%.0f", static_cast<double>(value));
    return buffer;
}

/// O rebanho do andaime: sete ovelhas.
///
/// Elas nascem pelo `grazing()`, e nao pelo construtor cru: e ele que da a cada
/// uma a propria deriva, deterministicamente a partir do indice. Um rebanho
/// montado a mao teria `wanderTurn` zero em todas, e as sete andariam em bloco
/// na mesma direcao — que e exatamente a "correnteza" que o desenho evita.
std::vector<Sheep> flock()
{
    const Vec2 places[] = {
        {620.0f, 200.0f}, {648.0f, 214.0f}, {624.0f, 232.0f}, {860.0f, 330.0f},
        {400.0f, 380.0f}, {980.0f, 180.0f}, {760.0f, 420.0f},
    };

    std::vector<Sheep> sheep;
    for (std::size_t i = 0; i < sizeof(places) / sizeof(places[0]); ++i)
    {
        sheep.push_back(grazing(places[i], i));
    }
    return sheep;
}

/// Os lobos do andaime: dois, longe do rebanho, para que a ameaca CHEGUE em vez
/// de ja estar em cima — o jogador precisa ver o lobo se aproximando para
/// aprender que da para atrai-lo.
std::vector<Wolf> pack()
{
    // Pelo `stalking()`, e nao por `Wolf{{...}}`: e ele que da a cada lobo um
    // desempate diferente, para que dois nao contornem a mesma arvore sempre pelo
    // mesmo lado e a matilha vire fila.
    return {stalking({1120.0f, 60.0f}, 0), stalking({1120.0f, 400.0f}, 1)};
}

/// O REDIL: 150 x 120 no canto esquerdo, com um vao de 60 no lado direito —
/// virado para o campo, que e de onde o rebanho vem.
constexpr Pen kPen{{80.0f, 170.0f}, {230.0f, 290.0f}, 200.0f, 260.0f};

/// Arvores e pedras do andaime. Elas existem para tres coisas ficarem visiveis:
/// o cao **bloqueado**, a ovelha **encalhada**, e o rebanho tendo de **rodear**.
///
/// A do meio (a arvore em 700,300) esta de proposito no caminho mais obvio entre
/// o cao e o rebanho.
std::vector<Obstacle> scenery()
{
    // As ESTACAS do redil entram na MESMA lista das arvores, e nada no passo
    // distingue umas das outras. Um redil que precisasse de codigo proprio para
    // bloquear seria um segundo mecanismo fazendo o trabalho do primeiro.
    std::vector<Obstacle> all = posts(kPen);

    const std::vector<Obstacle> trees = {
        Obstacle{{700.0f, 300.0f}, kTreeRadius},
        Obstacle{{520.0f, 180.0f}, kTreeRadius},
        Obstacle{{900.0f, 430.0f}, kTreeRadius},
        Obstacle{{330.0f, 250.0f}, kRockRadius},
        Obstacle{{1050.0f, 300.0f}, kRockRadius},
        Obstacle{{780.0f, 140.0f}, kRockRadius},
    };

    all.insert(all.end(), trees.begin(), trees.end());
    return all;
}

} // namespace

ForgeGameScene::ForgeGameScene(std::shared_ptr<GameRouter> gameRouter, cengine::input::Keyboard& keyboard)
    : m_gameRouter(std::move(gameRouter)), m_keyboard(keyboard)
{
}

void ForgeGameScene::onEnter()
{
    Dog dog;
    dog.position = {200.0f, 240.0f};

    m_pasture = Pasture(dog, flock(), scenery(), kPen, pack());
    m_command = Command{};
    m_lost = 0;
}

void ForgeGameScene::input()
{
    // Andar le o estado SEGURADO, e nao a fila de edges: mover e movimento
    // continuo, e a fila entrega no maximo um evento por quadro. E a mesma
    // distincao que a `cengine::input` documenta desde a task 20.
    m_command.direction = {m_keyboard.heldAxis(Key::Left, Key::Right),
                           m_keyboard.heldAxis(Key::Up, Key::Down)};
    // ESPACO para correr, e nao SHIFT: `Shift` nao existe no vocabulario da
    // `cengine::input`, que nomeia so o que os jogos usam — e pedir a engine uma
    // tecla nova por preferencia deste jogo seria o deposito que o ADR 0002
    // barra.
    //
    // E o espaco funciona AQUI porque esta e a leitura SEGURADA. Na fila de
    // edges ele nunca aparece como `Key::Space` (chega como `Key::Char` com o
    // caractere ' '), e isso ja custou tempo a tres jogos deste ecossistema — o
    // `Keyboard.hpp` documenta a armadilha desde a 0.8.0.
    m_command.running = m_keyboard.isHeld(Key::Space);

    const KeyEvent event = m_keyboard.readKey();

    if (event.key == Key::Escape)
    {
        m_gameRouter->menu();
        return;
    }

    if (event.key == Key::Char && (event.character == 'r' || event.character == 'R'))
    {
        onEnter();
    }
}

void ForgeGameScene::update(cengine::core::Seconds)
{
    // O `dt` do quadro e IGNORADO de proposito. A `EngineManager` ja chama este
    // metodo 0..N vezes por quadro, sempre com o MESMO passo fixo — entao "um
    // update = um passo" ja e a conta certa, e repassar o `dt` daria a esta cena
    // o poder de fura-lo.
    // O relatorio NASCEU no degrau 05, com o primeiro evento — e e o unico jeito
    // de saber o que aconteceu. No degrau 12 o som sai deste mesmo ponto de
    // leitura; hoje ele alimenta o contador de perdas.
    const Pasture::Report report = m_pasture.step(m_command);
    m_lost += report.sheepLost;
}

void ForgeGameScene::draw()
{
    // GEOMETRIA primeiro, texto depois: o `drawText` da flush nos lotes pendentes
    // antes de gravar qualquer glifo, entao todo o texto desta cena fica no fim.
    drawBox(kFieldX, kFieldY, kFieldWidth * kScale, kFieldHeight * kScale, forgeui::color::kFaint);

    // O retangulo do redil — a area que CONTA. Ele e desenhado por dentro das
    // estacas de proposito: e a resposta de `inside()`, e nao a parede.
    const Pen& pen = m_pasture.pen();
    drawBox(screenX(pen.min.x), screenY(pen.min.y), (pen.max.x - pen.min.x) * kScale,
            (pen.max.y - pen.min.y) * kScale,
            m_pasture.allPenned() ? forgeui::color::kSuccess : forgeui::color::kDim);

    const Dog& dog = m_pasture.dog();

    // O ALCANCE DA PRESENCA — a regra do jogo desenhada. Ele e a coisa mais
    // importante desta tela: e a linha que o jogador precisa aprender a sentir.
    drawCircle(screenX(dog.position.x), screenY(dog.position.y), dog.presence * kScale,
               running(dog, m_command) ? forgeui::color::kAccent : forgeui::color::kDim, 40);

    // Os obstaculos por BAIXO de todo mundo: eles sao o cenario, e quem se mexe
    // tem de ler por cima deles.
    for (const Obstacle& obstacle : m_pasture.obstacles())
    {
        const bool post = obstacle.radius <= kPostRadius;
        drawCircle(screenX(obstacle.position.x), screenY(obstacle.position.y), obstacle.radius * kScale,
                   post ? forgeui::color::kValue : forgeui::color::kAccent,
                   post ? 8 : (obstacle.radius > kRockRadius ? 18 : 12));
    }

    for (const Sheep& sheep : m_pasture.flock())
    {
        if (!sheep.alive)
        {
            continue; // quem morreu sai da cena, e nao vira decoracao
        }

        drawCircle(screenX(sheep.position.x), screenY(sheep.position.y), kSheepRadius * kScale,
                   forgeui::color::kText, 16);
    }

    for (const Wolf& wolf : m_pasture.wolves())
    {
        // A LINHA DA CACADA, do lobo ate a presa. E o que torna a ameaca legivel
        // ANTES de ser tarde: sem ela o jogador so descobre o alvo quando a
        // ovelha ja morreu, e a decisao de atrair o lobo chegaria atrasada.
        const fold::domain::World world{&dog,
                                        m_pasture.wolves().data(),
                                        m_pasture.wolves().size(),
                                        m_pasture.flock().data(),
                                        m_pasture.flock().size()};

        std::vector<fold::domain::Seen> seen;
        look(wolf, world, seen);

        const auto chase = hunt(wolf, fold::domain::Perception{seen.data(), seen.size()});
        if (chase.found)
        {
            // Quem sabe que aquele alvo e o CAO e a cena, e nao o lobo: para ele
            // sao todos presa. A cor e assunto de quem desenha.
            const bool comingForYou =
                fold::domain::lengthSquared(chase.target - dog.position) < 1.0f;

            forgeline::drawLine({screenX(wolf.position.x), screenY(wolf.position.y)},
                                {screenX(chase.target.x), screenY(chase.target.y)},
                                comingForYou ? forgeui::color::kAccent : forgeui::color::kTitle);
        }

        drawCircle(screenX(wolf.position.x), screenY(wolf.position.y), kWolfRadius * kScale,
                   forgeui::color::kTitle, 14);
    }

    drawCircle(screenX(dog.position.x), screenY(dog.position.y), kDogRadius * kScale,
               dog.winded ? forgeui::color::kFaint : forgeui::color::kValue, 20);

    // As DUAS barras: os dois precos do jogo, lidos sem tirar os olhos do
    // rebanho. Folego a esquerda, vida a direita.
    constexpr float kBarWidth = 260.0f;

    drawBar(kFieldX, kStaminaY, kBarWidth, dog.stamina / kMaxStamina,
            dog.winded ? forgeui::color::kTitle : forgeui::color::kSuccess);
    drawBar(kFieldX + kBarWidth + 24.0f, kStaminaY, kBarWidth, dog.health / kMaxHealth,
            forgeui::color::kAccent);

    forgeui::drawTextCentered("F O L D", kTitleY, 30.0f, forgeui::color::kTitle);
    const char* verdict = "degrau 05 — o lobo, e a ovelha que pasta";
    uint32_t    verdictColour = forgeui::color::kDim;

    if (dead(dog))
    {
        verdict = "O CAO MORREU — R para recomecar";
        verdictColour = forgeui::color::kTitle;
    }
    else if (m_pasture.allPenned())
    {
        verdict = "REBANHO NO REDIL";
        verdictColour = forgeui::color::kSuccess;
    }

    forgeui::drawTextCentered(verdict, kVerdictY, 18.0f, verdictColour);

    forgeui::drawText(std::string(dog.winded ? "SEM FOLEGO" : "folego") + "  " + fixed0(dog.stamina) + "%" +
                          (running(dog, m_command) ? "     CORRENDO" : ""),
                      kFieldX, kReadoutY, 16.0f,
                      dog.winded ? forgeui::color::kTitle : forgeui::color::kText);

    forgeui::drawText("no redil: " + std::to_string(m_pasture.penned()) + " de " +
                          std::to_string(m_pasture.alive()) +
                          (m_lost > 0 ? "     perdidas: " + std::to_string(m_lost) : ""),
                      kFieldX + 380.0f, kReadoutY, 16.0f,
                      m_lost > 0 ? forgeui::color::kTitle : forgeui::color::kValue);

    forgeui::drawHints("SETAS andar   ESPACO correr   R recomecar   ESC voltar ao menu");
}
