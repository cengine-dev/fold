#pragma once

#include <memory>

#include <cengine/core/IScene.hpp>
#include <cengine/core/Time.hpp>
#include <cengine/input/Keyboard.hpp>

class GameRouter;

// PLACEHOLDER do casco (task 01). Nao ha cao, ovelha nem campo — o dominio
// nasce vazio de proposito, e a primeira regra chega no degrau 02.
//
// O que esta cena prova: que o estado `game` carrega, desenha e devolve o
// controle ao menu. So isso, e e o suficiente para o casco estar de pe.
//
// Ela le o TECLADO, e o teclado deve bastar para o jogo inteiro: o cao anda com
// as setas, as habilidades sao teclas, e a oferta de aprimoramento cabe em
// 1/2/3. Se isso se confirmar, este e o primeiro jogo desde o delve sem uma
// linha de ponteiro — e sera informacao para a revisao, e nao lacuna.
class ForgeGameScene final: public cengine::core::IScene
{
public:
    ForgeGameScene(std::shared_ptr<GameRouter> gameRouter, cengine::input::Keyboard& keyboard);

    void onEnter() override {}
    void update(cengine::core::Seconds) override {}
    void draw() override;
    void input() override;
    void onExit() override {}

private:
    std::shared_ptr<GameRouter> m_gameRouter;
    cengine::input::Keyboard&   m_keyboard;
};
