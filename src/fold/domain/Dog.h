#pragma once

#include "fold/domain/Sheep.h"

namespace fold::domain {

/// O passo da simulacao, em segundos.
///
/// Ele e uma CONSTANTE, e nao um parametro, pela mesma razao que o Cue
/// registrou: a `cengine::core::EngineManager` ja chama `update(dt)` com passo
/// fixo, e **uma funcao que ACEITA `dt` pode receber o `dt` errado; uma que nao
/// aceita nao pode.**
///
/// Aqui isso compra uma coisa concreta: "o cao fica parado neste ponto e a
/// ovelha acaba naquele" vira uma afirmacao testavel.
inline constexpr float kStep = 1.0f / 60.0f;

// --- os ATRIBUTOS do cao ---
//
// Estamina e alcance nascem AGORA porque tem leitor imediato: correr cansa, e a
// ovelha foge do alcance. **Vida e defesa nascem no degrau 05**, com o lobo, que
// e quem morde — campo que ninguem le e a antecipacao que a casa cobra das libs.

inline constexpr float kMaxStamina = 100.0f;

/// Quanto o cao ocupa. Constante do JOGO, como o raio da ovelha — ele existe para
/// o cao ser BLOQUEADO, e nao para empurrar: o cao nunca move nada.
///
/// # Ele morava escondido, e o dono viu
///
/// Ate o degrau 05d esta constante vivia no namespace anonimo do `Pasture.cpp`,
/// e era o UNICO raio do jogo que nao morava com o dono — a ovelha, o lobo, a
/// arvore e o mourao sempre declararam o seu no proprio arquivo.
///
/// Nao era so desarrumacao. Por ser privada, a cena nao conseguia importa-la e
/// **redeclarou o numero**: o cao do dominio e o cao desenhado eram dois caes que
/// coincidiam porque alguem digitou `11.0f` duas vezes. E o anti-padrao que o
/// `Field.h` registra por escrito, e ele ia cobrar no degrau 07 — o alcance e o
/// tamanho do cao sao candidatos a aprimoramento, e os dois se separariam em
/// silencio na primeira melhoria.
inline constexpr float kDogRadius = 11.0f;

/// # Como o cao resolve estar onde nao pode estar
///
/// **Ele cede INTEIRO, sempre e para todo mundo** — ovelha, arvore, pedra e
/// mourao. Nunca empurra nada.
///
/// Isto nao e detalhe de colisao: e a fronteira-titulo do jogo. O cao move o
/// rebanho pela PRESENCA e nunca pelo contato, e essa e a frase que o jogo inteiro
/// existe para sustentar. Ela vivia como uma escolha de argumentos dentro do
/// `Pasture` — `pushOut(m_dog.position, ...)` e nunca o contrario —, o que
/// significa que o dia em que alguem trocasse a ordem por engano, nada avisaria.
/// O posto do medo que ele causa, e ele e o de BAIXO.
///
/// O cao empurra e nao machuca. Diante de qualquer coisa que mate, a ovelha tem
/// mais o que fazer do que se importar com ele — e e por isso que este numero e
/// menor que o `kWolfRank`.
///
/// A consequencia e de jogo, e ela e dura: **com um lobo no alcance dela, o cao
/// para de conseguir pastorear aquela ovelha.** Espantar o lobo primeiro deixa de
/// ser boa ideia e passa a ser a unica.
inline constexpr int kDogRank = 0;

/// Quantas alternativas o desvio dele considera. Mesmo papel do da ovelha: e o
/// que faz o laco terminar.
///
/// Ele nao tem DESEMPATE, e isso e o que o separa dos outros dois: indo de frente
/// contra um tronco, o cao PARA. Sair de lado ali seria o jogo decidindo por quem
/// esta com a mao no teclado.
inline constexpr int kDogAttempts = 3;

// (Aqui morou um `kDogYieldsToSheep = 1.0f`. Ele era o argumento de uma funcao
// generica de colisao; virou a frase do `giveWay()`, la embaixo — nao ha fracao
// para calibrar quando nao ha negociacao.)

// E nao ha mais um `kDogYieldsToSolid`: ele morreu no degrau 05h-b, junto com a
// passada que o lia. O cao agora DESVIA do solido em vez de ser expulso dele —
// so a ovelha continua podendo empurra-lo, porque ela anda para cima dele sem ter
// de pedir licenca.

/// Vida e defesa nascem no degrau 05, e nao antes: o leitor delas e o LOBO, que e
/// quem morde. Campo que ninguem le e a antecipacao que a casa cobra das libs.
inline constexpr float kMaxHealth = 100.0f;

/// Teto da defesa. Ela e a FRACAO do dano absorvida, e o teto existe para que
/// nenhuma pilha de aprimoramentos torne o cao imortal — um jogo cuja corrida
/// nunca acaba nao tem placar.
inline constexpr float kMaxDefense = 0.6f;

/// Andar nao cansa; correr, sim. E o unico gasto que existe no jogo.
inline constexpr float kStaminaDrainPerSecond = 34.0f;   // ~3s de corrida cheia
inline constexpr float kStaminaRecoverPerSecond = 20.0f; // ~5s para encher

/// Quanto e preciso RECUPERAR antes de poder correr de novo, depois de zerar.
///
/// Sem este limiar o cao sem folego alterna correr/andar a cada quadro: um
/// quadro repoe um pingo de estamina, o quadro seguinte gasta, e o resultado e
/// um solavanco em vez de uma decisao. **O limiar transforma "acabou" num
/// estado, e nao num instante.**
inline constexpr float kWindedUntil = 30.0f;

/// As duas velocidades, e a relacao entre elas E o jogo.
///
/// # O numero do ANDAR foi corrigido pela suite, e o motivo vale mais que ele
///
/// A primeira versao usou 55, com o raciocinio de que "andar (55) e mais lento
/// que a fuga (70), entao andando voce perde terreno e so a corrida empurra o
/// rebanho". A primeira metade e verdade; **a segunda nao.**
///
/// Medindo, aparece um equilibrio que ninguem tinha previsto: a ovelha que
/// escapa do alcance PARA, o cao que continua andando volta a alcanca-la, e ela
/// foge de novo. Ela fica cavalgando a BORDA do alcance — e o rebanho acaba
/// empurrado na velocidade do CAO, e nao parado.
///
/// > **A velocidade com que o rebanho anda e `min(velocidade do cao, fuga da
/// > ovelha)`.** Andar empurra na velocidade de quem anda; correr empurra no
/// > teto da ovelha.
///
/// Com 55 contra 70, a corrida rendia so 27% a mais — pouco para um recurso que
/// se pretende central. Com **40**, ela rende 75% a mais no empurrao e 2,4 vezes
/// no deslocamento, e a estamina vira uma decisao de verdade.
///
/// Nenhuma regra nova foi escrita para isso: mudou um numero, porque a suite
/// mostrou o que a relacao entre eles realmente produz.
inline constexpr float kWalkSpeed = 40.0f;
inline constexpr float kRunSpeed = 95.0f;

/// A ordem do jogador para este passo.
///
/// A direcao NAO precisa ser unitaria: o dominio normaliza. Isso e de proposito
/// — a cena junta duas teclas e entrega o resultado, e "diagonal anda mais
/// rapido" (o bug classico de somar dois eixos) deixa de ser possivel aqui
/// dentro, em vez de ser evitado la fora.
struct Command
{
    Vec2 direction = {};
    bool running = false;
};

struct Dog
{
    Vec2  position = {};
    float stamina = kMaxStamina;
    float health = kMaxHealth;

    /// Fracao do dano absorvida, de 0 a `kMaxDefense`. E o "couro grosso" da
    /// lista de aprimoramentos (degrau 07).
    float defense = 0.0f;

    /// Zerou a estamina e ainda nao voltou ao limiar. Ver `kWindedUntil`.
    bool winded = false;

    /// A que distancia a ovelha comeca a fugir. E o ATRIBUTO central do jogo: a
    /// unica ferramenta do cao e estar num lugar, e este numero diz o quanto
    /// "estar num lugar" alcanca.
    float presence = 60.0f;

    /// Fica MAIS LENTO quando corre? Nao. Ver `kWalkSpeed`/`kRunSpeed`.
    float walkSpeed = kWalkSpeed;
    float runSpeed = kRunSpeed;
};

/// O cao esta correndo NESTE passo? Querer correr nao basta — e preciso ter
/// folego.
[[nodiscard]] bool running(const Dog& dog, const Command& command);

/// Gasta ou repoe folego, e devolve **o passo que ele QUER dar**.
///
/// # Ele nao move o cao, e isso mudou no degrau 05h-b
///
/// Antes se chamava `advance()` e escrevia na posicao. O cao entao andava reto
/// contra a arvore e o `Pasture` o expulsava depois — **medido: ele afundava ate
/// 1,58 unidades por quadro**, 14% do corpo, num tremor de entra-e-sai enquanto o
/// jogador segurasse a tecla.
///
/// Era o ultimo "decide e depois e corrigido" do jogo. Agora o comando passa pelo
/// `viable()` como o de qualquer bicho — o que muda nao e para onde ele vai, e sim
/// que ele nunca chega a estar onde nao pode.
///
/// A normalizacao da direcao acontece aqui dentro, e nao na cena: uma direcao de
/// duas teclas somadas tem comprimento 1,41, e sem isto a diagonal andaria 41%
/// mais rapido — o bug mais antigo dos jogos de oito direcoes.
[[nodiscard]] Vec2 stride(Dog& dog, const Command& command);

/// Ele SAI DA FRENTE de quem andou para cima dele.
///
/// # A outra metade de "o cao nunca move nada"
///
/// O `stride()` so o protege enquanto ELE se move. Uma ovelha fugindo que chega
/// num cao parado nao tem obrigacao nenhuma de desviar — ele nao e solido para
/// ela, e **essa ausencia e a fronteira-titulo do jogo**. Entao quem sai da frente
/// e ele, sempre.
///
/// # Por que isto mora aqui, e nao num arquivo de colisao
///
/// Ate o degrau 05h-c era uma chamada a `nudgeOut()` dentro do `Pasture`, com um
/// `kDogYieldsToSheep = 1.0f` como argumento. O dono viu o problema:
///
/// > "isso deveria ser um conflito resolvido entre a ovelha e o dog e nao um
/// > agente externo resolvendo (…) o Separation nao deveria existir por definicao"
///
/// Ele estava certo sobre o ENDERECO. A regra e do cao — *eu cedo, sempre e
/// inteiro* —, e nao de um modulo de colisao que serve a todos. O `Separation.h`
/// deixou de existir, e o que era o `share` virou esta frase.
///
/// O `Pasture` continua CHAMANDO, e isso nao e o mesmo que decidir: alguem tem de
/// sequenciar, e sequenciar e a unica coisa que so ele pode fazer.
///
/// Ela recebe UMA ovelha, e nao a percepcao dele: a percepcao e para escolher para
/// onde ir, e isto nao e escolha nenhuma. E tambem e o que evita o ciclo de
/// include — a `Perception.h` precisa conhecer o cao, entao o cao nao pode
/// depender dela.
///
/// # E por que nao e a ovelha que resolve
///
/// Porque duas entidades mutaveis negociando o mesmo conflito precisam ou de um
/// arbitro ou de que uma delas seja autoritativa — este projeto ja pisou nisso
/// duas vezes (ver o degrau 05c: *tres decisoes aplicadas em sequencia nao sao uma
/// decisao*). Aqui uma delas E autoritativa, e e a ovelha. O cao nao negocia:
/// ele cede.
void giveWay(Dog& dog, const Sheep& sheep);

/// Machuca o cao, descontando a defesa. Devolve o dano que de fato entrou — que e
/// o que o relatorio do passo carrega, e nao o dano bruto: o jogador precisa ver
/// o efeito do couro, e nao a intencao do lobo.
float hurt(Dog& dog, float damage);

/// O cao morreu. E o unico fim de corrida que existe.
[[nodiscard]] inline bool dead(const Dog& dog)
{
    return dog.health <= 0.0f;
}

} // namespace fold::domain
