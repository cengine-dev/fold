#pragma once

#include <memory>

#include <cengine/core/IScene.hpp>
#include <cengine/core/Time.hpp>
#include <cengine/input/Keyboard.hpp>

#include "fold/domain/Pasture.h"

class GameRouter;

// ANDAIME do degrau 02: um pedaco de pasto, o cao e quatro ovelhas.
//
// O que ele existe para deixar validavel A OLHO:
//
// - **o alcance da presenca e um CIRCULO desenhado.** E a regra do jogo em
//   forma, e nao decoracao: sem ver onde a linha esta, o jogador nao tem como
//   aprender onde ela esta;
// - **andar empurra devagar; correr empurra no teto da ovelha** — e a barra de
//   folego mostra o preco;
// - **de longe o rebanho anda junto; de perto ele se rasga.** Este e o achado do
//   degrau, e a razao de o jogo ter habilidade: a coesao nao e de graca, ela e
//   comprada com DISTANCIA;
// - **o cao ATRAVESSA a ovelha, e isso e um buraco conhecido.** O degrau 03 vai
//   fecha-lo bloqueando o cao — que nao e empurrar.
//
// Nao ha cerca nem redil (04), nem lobo (05). O pasto e infinito, e a camera nao
// existe: o mundo maior que a tela chega no degrau 09.
class ForgeGameScene final: public cengine::core::IScene
{
public:
    ForgeGameScene(std::shared_ptr<GameRouter> gameRouter, cengine::input::Keyboard& keyboard);

    void onEnter() override;
    void update(cengine::core::Seconds) override;
    void draw() override;
    void input() override;
    void onExit() override {}

private:
    std::shared_ptr<GameRouter> m_gameRouter;
    cengine::input::Keyboard&   m_keyboard;

    fold::domain::Pasture m_pasture{fold::domain::Dog{}, {}};

    /// A ordem do quadro, lida no `input()` e consumida no `update()`.
    ///
    /// Ela e ESTADO, e nao evento: andar e uma tecla SEGURADA, e o `update` roda
    /// 0..N vezes por quadro enquanto o `input` roda uma. Guardar a ordem e o que
    /// faz os N passos do quadro usarem a mesma direcao — que e a diferenca entre
    /// o cao andar e o cao tremer.
    fold::domain::Command m_command;

    /// Quantas ovelhas os lobos levaram nesta partida. Sai do RELATORIO do passo —
    /// o unico jeito de saber, e que so pode ser lido uma vez.
    int m_lost = 0;
};
