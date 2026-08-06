#pragma once

// Fachada de navegacao de dominio do jogo sobre o roteador da cengine. Aqui so
// existe o VOCABULARIO: a mecanica (guardar o router, castar o estado atual,
// delegar o agendamento) vem do FlowRouter da cengine — asteroids, breakout,
// mario, zelda, starforce, delve e bulwark ja consomem; este e o nono.

#include <cengine/routing/FlowRouter.hpp>

#include "state/StateGameFlow.h"

class GameRouter final: public cengine::routing::FlowRouter<StateGameFlow>
{
public:
    using FlowRouter::FlowRouter;

    // As transicoes despacham sobre o estado ATUAL do router.
    void menu() const { current().menu(*this); }
    void game() const { current().game(*this); }
    void exit() const { current().exit(*this); }
};
