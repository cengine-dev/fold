#pragma once

#include <memory>

#include <cengine/core/IScene.hpp>
#include <cengine/core/Time.hpp>
#include <cengine/input/Keyboard.hpp>

class GameRouter;

// Splash (estado "initial"): titulo + "pressione ENTER" piscando.
//
// A cena recebe o TECLADO DA PORTA (`cengine::input::Keyboard&`) injetado, como
// os irmaos (task 20 da cengine): quem CAPTURA continua sendo a plataforma; a
// cena so LE a porta. O desenho continua vindo do forgeui global — nao existe
// porta de desenho na cengine, e nao ha evidencia que justifique invento-la.
class ForgeSplashScene final: public cengine::core::IScene
{
    std::shared_ptr<GameRouter> m_gameRouter;
    cengine::input::Keyboard&   m_keyboard;

    double m_elapsed = 0.0;

public:
    ForgeSplashScene(std::shared_ptr<GameRouter> gameRouter, cengine::input::Keyboard& keyboard);

    void onEnter() override {}
    void update(cengine::core::Seconds dt) override;
    void draw() override;
    void input() override;
    void onExit() override {}
};
