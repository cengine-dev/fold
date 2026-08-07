#pragma once

#include "fold/domain/Vec2.h"

namespace fold::domain {

/// O lobo: onde ele esta, e nada mais.
///
/// **Sem estado**, como a ovelha. Ele nao tem "modo cacando" nem "modo fugindo":
/// a cada passo ele olha o mundo e escolhe. Uma maquina de estados aqui seria
/// memoria que o jogador nao ve — e um inimigo cujo comportamento depende do que
/// aconteceu antes e um inimigo que nao da para prever.
/// Ate onde o lobo enxerga.
///
/// # Este numero cobre o pasto inteiro, e isso e uma DIVIDA declarada
///
/// A diagonal do campo e ~1285, entao na pratica o lobo e onisciente: ele acha a
/// ovelha mais proxima esteja ela onde estiver. Nao e desenho — e o comportamento
/// que ja existia antes do degrau 05f, quando a escolha de alvo varria o rebanho
/// inteiro sem limite nenhum.
///
/// O degrau prometeu **nao mudar comportamento**, entao o numero preserva o que
/// havia em vez de consertar de contrabando. Mas a pergunta fica escrita: um lobo
/// que PERDE o rebanho de vista e um jogo diferente — daria para atrai-lo para
/// longe e ele nao voltar sozinho, o que muda o valor da distracao pelo cao.
///
/// Reduzir isto e uma decisao de jogo, e ela pede um comportamento novo junto:
/// *o que faz um lobo que nao ve ninguem?*
inline constexpr float kWolfSight = 1400.0f;

struct Wolf
{
    Vec2 position = {};

    /// Ate onde ele enxerga. Ver `kWolfSight` — inclusive a divida que ele carrega.
    float sight = kWolfSight;
};

inline constexpr float kWolfRadius = 12.0f;

/// # Como o lobo resolve estar onde nao pode estar
///
/// **Contra arvore e pedra, ele cede inteiro** — a mesma restricao dura que vale
/// para todo mundo.
inline constexpr float kWolfYieldsToSolid = 1.0f;

/// **Contra outro lobo, ele nao cede nada: dois lobos se ATRAVESSAM.**
///
/// Este zero e a razao de este bloco existir. Ate o degrau 05d nao havia decisao
/// nenhuma aqui — havia uma AUSENCIA: o passo 6 simplesmente nao separava lobos, e
/// ninguem conseguia notar que isso tinha sido escolhido, muito menos discordar.
///
/// Continua sendo o comportamento de hoje, e continua **em aberto**: dois lobos
/// empilhados parecem um lobo so, e o jogador nao consegue contar a ameaca que ve.
/// Mudar isso e trocar este numero — e uma pergunta para quem joga, e nao para
/// quem escreve.
inline constexpr float kWolfYieldsToWolf = 0.0f;

/// A velocidade dele, e ela esta entre as outras tres de proposito:
///
/// | | |
/// |---|---|
/// | cao andando | 40 |
/// | ovelha fugindo | 70 |
/// | **lobo** | **86** |
/// | cao correndo | 95 |
///
/// - **maior que a fuga da ovelha**, senao o lobo nunca alcancaria nada e seria
///   decoracao. E maior por QUANTO importa: a suite mediu 78 e mostrou que
///   fechar 100 unidades levava oito segundos — tempo demais para virar urgencia.
///   Com 86 leva tres, que e o intervalo em que da para reagir sem ignorar;
/// - **menor que a corrida do cao**, senao nao daria para atrai-lo e leva-lo
///   embora — e essa e a unica ferramenta que o cao tem contra ele antes das
///   habilidades. A margem e de NOVE, e ela e estreita de proposito: segurando a
///   corrida o cao faz ~60 de media (o ciclo do folego), o que e MENOS que 86.
///   **Fugir de lobo exige administrar o folego, e nao so apertar a tecla;**
/// - **maior que o cao andando**, senao dava para escapar de graca. Fugir de lobo
///   custa folego, e e por isso que o lobo pressiona o mesmo recurso que o
///   pastoreio.
inline constexpr float kWolfSpeed = 86.0f;

/// A que distancia a ovelha ja tem medo do lobo. MAIOR que o alcance do cao
/// (60): o lobo espalha o rebanho mais do que o cao junta, e isso e o que faz um
/// lobo solto no meio do pasto ser um desastre e nao um incomodo.
inline constexpr float kWolfMenace = 82.0f;

/// A que distancia o lobo TROCA de alvo e vem atras do cao.
///
/// # Esta e a decisao de desenho do degrau
///
/// O lobo nao foge do cao (viraria decoracao) e nao ignora o cao (o jogador nao
/// teria ferramenta nenhuma antes das habilidades). Ele **troca de alvo**: chegue
/// perto e ele vem atras de voce.
///
/// O que isso compra:
///
/// - **o cao continua com uma ferramenta so, a POSICAO.** Nao ha verbo novo, nao
///   ha botao: voce chega perto e o lobo muda de ideia;
/// - **da para ATRAIR o lobo para longe do rebanho** — e essa e a jogada. Como o
///   cao corre mais que o lobo, atrair funciona; como correr custa folego,
///   atrair tem preco;
/// - **e o preco e a fronteira-titulo cobrando de novo**: enquanto voce leva o
///   lobo embora, ninguem esta empurrando o rebanho. Voce so pode estar num
///   lugar.
///
/// A alternativa (o lobo recuar da presenca, como a ovelha) foi recusada porque
/// tornaria o cao um escudo estatico: bastaria parar ao lado do rebanho, e o jogo
/// pararia junto.
inline constexpr float kWolfDistraction = 90.0f;

/// Dano por segundo enquanto o lobo esta encostado no cao.
///
/// Ele e por SEGUNDO, e nao por mordida com recarga, e isso e escolha: sem
/// recarga nao ha estado nenhum no lobo, e o jogador le a situacao pela distancia
/// em vez de por um relogio invisivel. **Encostado dói; longe, nao.**
inline constexpr float kWolfDamagePerSecond = 26.0f;

} // namespace fold::domain
