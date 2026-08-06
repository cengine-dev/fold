#include "ForgeGameScene.h"

#include <utility>

#include "fold/app/GameRouter.h"

#include "ForgeUi.h"

using cengine::input::Key;

ForgeGameScene::ForgeGameScene(std::shared_ptr<GameRouter> gameRouter, cengine::input::Keyboard& keyboard)
    : m_gameRouter(std::move(gameRouter)), m_keyboard(keyboard)
{
}

void ForgeGameScene::draw()
{
    const float h = forgeui::screenHeight();

    forgeui::drawTextCentered("F O L D", h * 0.30f, 40.0f, forgeui::color::kTitle);
    forgeui::drawTextCentered("casco de pe — o cao e a ovelha chegam no degrau 02", h * 0.44f,
                              20.0f, forgeui::color::kDim);

    forgeui::drawHints("ESC voltar ao menu");
}

void ForgeGameScene::input()
{
    if (m_keyboard.readKey().key == Key::Escape)
    {
        m_gameRouter->menu();
    }
}
