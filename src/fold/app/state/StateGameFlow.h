#pragma once

#include <cengine/routing/IState.hpp>

class GameRouter;

// Estado da maquina de fluxo do jogo (mesmo desenho dos irmaos): estados sem
// dados, cada transicao valida despacha a proxima cena via GameRouter;
// transicoes invalidas sao no-ops explicitos.
//
// O vocabulario cresce por degrau. O CASCO (task 01) so precisa de
// menu/game/exit — o fluxo minimo que prova a plataforma de ponta a ponta.
// Nada de estado sem cena que o consuma: recordes estao FORA DE ESCOPO neste
// jogo, e o fim de batalha so ganha estado proprio se alguma tela precisar.
//
// Mora em src/fold/app/ (nao src/fold/domain/): e ciclo de vida da
// SESSAO (navegacao entre telas), nao regra de jogo.
//
// Licao dos dois ultimos jogos, trazida de proposito: quando a progressao da
// batalha chegar (turnos, combate, desfecho), ela vai para o DOMINIO e nao
// para ca — decidir quando a batalha acaba e regra, nao navegacao.
class StateGameFlow: public cengine::routing::IState
{
public:
    StateGameFlow() = default;
    ~StateGameFlow() override = default;

    [[nodiscard]] std::string getCode() const override = 0;
    [[nodiscard]] std::string getName() const override = 0;

    virtual void menu(const GameRouter& game) const = 0;
    virtual void game(const GameRouter& game) const = 0;
    virtual void exit(const GameRouter& game) const = 0;
};
