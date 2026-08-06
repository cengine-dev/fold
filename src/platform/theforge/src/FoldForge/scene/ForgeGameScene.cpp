#include "ForgeGameScene.h"

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

#include "fold/app/GameRouter.h"
#include "fold/domain/Presence.h"

#include "ForgeLineUi.h"
#include "ForgeUi.h"

using cengine::input::Key;
using fold::domain::Command;
using fold::domain::Dog;
using fold::domain::kMaxStamina;
using fold::domain::kSheepRadius;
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

/// O pasto do andaime: o pedaco que a tela mostra. Nao e do dominio, e nao pode
/// ser — no degrau 02 nao existe cerca, e nada nas regras consulta uma borda. As
/// dimensoes sobem para `fold::domain` no degrau 04, quando passarem a decidir
/// alguma coisa.
constexpr float kFieldX = 40.0f;
constexpr float kFieldY = 110.0f;
constexpr float kFieldWidth = 1200.0f;
constexpr float kFieldHeight = 460.0f;

constexpr float kDogRadius = 11.0f;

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

[[nodiscard]] std::string fixed0(float value)
{
    char buffer[32] = {};
    std::snprintf(buffer, sizeof(buffer), "%.0f", static_cast<double>(value));
    return buffer;
}

/// O rebanho do andaime: quatro ovelhas espalhadas de proposito, para que as
/// duas licoes do degrau aparecam sem preparacao.
///
/// Duas ficam PERTO uma da outra (para ver o rebanho andar junto quando o cao
/// chega de longe, e se rasgar quando ele entra no meio) e duas ficam soltas,
/// para dar o que recolher.
std::vector<Sheep> flock()
{
    return {
        Sheep{{620.0f, 200.0f}},
        Sheep{{660.0f, 214.0f}},
        Sheep{{840.0f, 330.0f}},
        Sheep{{420.0f, 360.0f}},
    };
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

    m_pasture = Pasture(dog, flock());
    m_command = Command{};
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
    m_pasture.step(m_command);
}

void ForgeGameScene::draw()
{
    // GEOMETRIA primeiro, texto depois: o `drawText` da flush nos lotes pendentes
    // antes de gravar qualquer glifo, entao todo o texto desta cena fica no fim.
    drawBox(kFieldX, kFieldY, kFieldWidth, kFieldHeight, forgeui::color::kFaint);

    const Dog& dog = m_pasture.dog();

    // O ALCANCE DA PRESENCA — a regra do jogo desenhada. Ele e a coisa mais
    // importante desta tela: e a linha que o jogador precisa aprender a sentir.
    drawCircle(screenX(dog.position.x), screenY(dog.position.y), dog.presence * kScale,
               running(dog, m_command) ? forgeui::color::kAccent : forgeui::color::kDim, 40);

    for (const Sheep& sheep : m_pasture.flock())
    {
        drawCircle(screenX(sheep.position.x), screenY(sheep.position.y), kSheepRadius * kScale,
                   forgeui::color::kText, 16);
    }

    drawCircle(screenX(dog.position.x), screenY(dog.position.y), kDogRadius * kScale,
               dog.winded ? forgeui::color::kFaint : forgeui::color::kValue, 20);

    // A barra de FOLEGO. Ela e o preco da corrida, e precisa ser lida sem tirar
    // os olhos do rebanho — por isso barra, e nao numero.
    constexpr float kBarWidth = 260.0f;
    const float     filled = kBarWidth * (dog.stamina / kMaxStamina);

    drawBox(kFieldX, kStaminaY, kBarWidth, kStaminaBarHeight, forgeui::color::kFaint);
    if (filled > 1.0f)
    {
        // Preenchida com linhas horizontais: o batcher so desenha linha, e um
        // retangulo cheio sao oito delas.
        for (float y = kStaminaY + 2.0f; y < kStaminaY + kStaminaBarHeight - 1.0f; y += 2.0f)
        {
            forgeline::drawLine({kFieldX + 2.0f, y}, {kFieldX + filled - 2.0f, y},
                                dog.winded ? forgeui::color::kTitle : forgeui::color::kSuccess);
        }
    }

    forgeui::drawTextCentered("F O L D", kTitleY, 30.0f, forgeui::color::kTitle);
    forgeui::drawTextCentered("degrau 02 — o cao cansa, a ovelha foge", kVerdictY, 18.0f,
                              forgeui::color::kDim);

    forgeui::drawText(std::string(dog.winded ? "SEM FOLEGO" : "folego") + "  " + fixed0(dog.stamina) + "%" +
                          (running(dog, m_command) ? "     CORRENDO" : ""),
                      kFieldX, kReadoutY, 16.0f,
                      dog.winded ? forgeui::color::kTitle : forgeui::color::kText);

    forgeui::drawHints("SETAS andar   ESPACO correr   R repor   ESC voltar ao menu");
}
