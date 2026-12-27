#pragma once

#include "fold/domain/Vec2.h"

namespace fold::domain {

/// Ate onde ela ENXERGA.
///
/// O filtro de percepcao usa este raio, e nada fora dele chega ao cerebro.
///
/// # Ele tem um piso, e ele nao e opcional
///
/// Ha DOIS portoes agora: o que ela ve, e o alcance de cada ameaca. Se a vista for
/// menor que o maior alcance que a assusta (`kWolfMenace`, 82), o lobo entra no
/// alcance dele **sem nunca entrar no campo de visao dela** — e ela nao foge, sem
/// que nada acuse o erro. Ha teste so para esta desigualdade.
inline constexpr float kSheepSight = 140.0f;

/// Quantas alternativas ela considera antes de desistir de se mexer.
///
/// # E o que faz o desvio TERMINAR
///
/// O cerebro propoe um movimento, verifica se ele e valido e corrige — e uma
/// correcao pode jogar dentro de outro obstaculo, o que pede outra volta. Sem
/// orcamento isso e um laco sem fim, e a quina da cerca e o caso real: ali **nao
/// existe** movimento valido, e nenhuma regra, por mais esperta, encontra um.
///
/// O orcamento e atributo dela e nao constante do laco por escolha: "quanta
/// insistencia esta ovelha tem" e uma caracteristica, do mesmo tipo que a
/// vista e o temperamento — e assim a terminacao e estrutural em vez de ser
/// esperanca de quem escreveu a regra.
inline constexpr int kSheepAttempts = 3;

/// Os parametros com que o cerebro decide.
///
/// Todas as ovelhas pensam igual — o que muda de uma para outra sao os NUMEROS
/// que entram na mesma conta. E a forma que o dono pediu, e ela tem uma
/// propriedade que vale registrar: **o valor padrao preserva o jogo de hoje**.
/// O parametro existe, o lugar esta pronto, e nada muda ate alguem dar outro
/// valor a uma ovelha.
///
/// Cada campo aqui nasceu com o comportamento que o LE, e nunca antes: o
/// `alertness` com a fuga (degrau 02), a `sight` e o `attempts` com a percepcao
/// filtrada e o desvio (05e). O proximo previsto e a coragem, com o contagio de
/// susto do 05i.
struct Temperament
{
    /// Multiplica o alcance PERCEBIDO de uma ameaca. Menor que 1, ela deixa o
    /// cao chegar mais perto (a "ovelha temperamental" que o plano previu como
    /// escalada de fase); maior que 1, ela dispara antes.
    float alertness = 1.0f;

    /// Ate onde ela enxerga. Ver `kSheepSight` — inclusive o piso que ele tem.
    float sight = kSheepSight;

    /// Quanta insistencia ela tem para achar por onde passar. Ver `kSheepAttempts`.
    int attempts = kSheepAttempts;
};

/// Quanto uma ovelha ocupa. Constante do JOGO, e nao campo da ovelha: o escopo
/// fechou em ovelhas IGUAIS, e um raio por ovelha guardaria o mesmo numero N
/// vezes. Ele ganha leitor no degrau 03, com a separacao — mas ja nasce aqui
/// porque a fuga precisa saber de onde ela sai.
inline constexpr float kSheepRadius = 9.0f;

// --- E COMO ELA RESOLVE ESTAR ONDE NAO PODE ESTAR? Ela nao chega la ---
//
// Ate o degrau 05h havia aqui um `kSheepYieldsToSheep = 0.5f` (metade cada) e um
// `kSheepYieldsToSolid = 1.0f`, e os dois morreram com as linhas que os liam.
//
// A ovelha passou a EVITAR a vizinha, e nao a ser acomodada depois. Com isso
// morreu a separacao — a ultima coisa no passo que a movia sem ela ter escolhido —
// e, junto, a correcao que a tirava das arvores, que so existia para consertar a
// separacao.
//
// **Nao ha mais nada para calibrar porque nao ha mais empurrao.** A frase que o
// `0.5` guardava — *duas ovelhas sao iguais, nenhuma tem prioridade* — continua
// verdadeira e mudou de forma: cada uma desvia da outra, o que e simetrico por
// construcao em vez de por um numero.
//
// E nunca houve um `kSheepYieldsToDog`, de proposito: **o cao nao e solido para a
// ovelha**. Ela nunca e empurrada por ele, so foge dele — e a fronteira-titulo
// inteira do jogo esta nessa ausencia. O `kDogYields*` sobrevive na `Dog.h`, e vai
// sobreviver sempre: o cao nao tem cerebro, e quem o dirige e o jogador.

/// A velocidade da fuga, e ela e CONSTANTE — nao acelera quando o cao chega
/// perto.
///
/// A alternativa (fugir mais rapido quanto mais perto) e a escolha comum, e ela
/// foi recusada pelo mesmo motivo que os boids: **o jogador tem de conseguir
/// prever o rebanho.** Com velocidade constante, o alcance do cao e uma LINHA
/// dura — de um lado nada acontece, do outro a ovelha vai embora a 70 — e o
/// jogador aprende exatamente onde ela esta. Com resposta gradual, ele
/// aprenderia uma curva.
///
/// E o numero e maior que `kWalkSpeed` (55) e menor que `kRunSpeed` (95): andar
/// perde terreno, correr ganha.
inline constexpr float kSheepFleeSpeed = 70.0f;

/// De quao longe a disparada de uma vizinha assusta.
///
/// Menor que a vista (140): uma ovelha correndo do outro lado do pasto e uma
/// coisa que ela VE, e nao uma coisa que a tira do lugar. Se fosse igual, um
/// susto atravessaria o campo inteiro e o rebanho viraria um interruptor.
///
/// O `alertness` multiplica este alcance tambem, e nao so o das ameacas — uma
/// ovelha arisca dispara antes E se contagia de mais longe. Sao a mesma
/// caracteristica, entao nao viram dois numeros.
inline constexpr float kStartleReach = 55.0f;

/// Quanto o alcance de uma ameaca CRESCE para quem ja esta fugindo dela.
///
/// # Duas linhas duras em vez de uma, e o defeito que obrigou a isso
///
/// O dono achou jogando: uma ovelha presa contra a cerca, com o lobo distraido
/// pelo cao, ficava **vibrando no lugar**. Medido, em um segundo ela andava 13,3
/// unidades e saia 0,7 do lugar:
///
/// ```
/// lobo a 80,1 DENTRO -> dx = -1,167   (foge)
/// lobo a 82,7 fora   -> dx = +0,117   (pasta, e a deriva a traz de volta)
/// lobo a 82,0 DENTRO -> foge de novo
/// ```
///
/// Ela **cavalgava a borda** do alcance. E o mesmo fenomeno que o degrau 02 ja
/// tinha medido no cao — e que obrigou a mudar o `kWalkSpeed` de 55 para 40. La
/// ele e util (o rebanho anda na velocidade de quem empurra); presa na cerca, ele
/// vira tremor.
///
/// # Por que histerese, e nao resposta gradual
///
/// Suavizar a fuga perto da borda seria a resposta GRADUAL que o degrau 02
/// recusou por escrito: ela troca a linha dura por uma curva, e o jogador deixa de
/// conseguir prever o rebanho.
///
/// A histerese nao suaviza nada. Continuam sendo linhas duras — sao **duas**:
/// ela comeca a fugir a 82 e so para quando estiver claramente fora, a ~94.
/// Fugir vira um compromisso: comecou, vai ate sair de perto.
///
/// O custo, dito por inteiro: o alcance deixa de ser UM numero. "Chego a 82 e ela
/// corre" continua valendo igual; "ela para" passou a depender de ela ja estar
/// correndo. E meio grau menos legivel, e foi decisao do dono pagar por isso.
///
/// O estado que decide qual linha vale ja existia: o `bolting`, que ela publica
/// desde o degrau 05i para as vizinhas se contagiarem. Nada de novo na ovelha.
///
/// # O numero foi escolhido MEDINDO duas coisas ao mesmo tempo
///
/// Ele briga com a decisao central do jogo: a histerese faz o cao que ANDA
/// empurrar por mais tempo, e isso fecha a distancia entre andar e correr — que e
/// exatamente o que o degrau 02 abriu ao trocar o `kWalkSpeed` de 55 para 40.
///
/// | valor | trocas de comportamento em 8s | vantagem de correr |
/// |---|---|---|
/// | 1,00 (sem histerese) | **77** | 24,15 |
/// | 1,05 | 25 | 21,00 |
/// | **1,10** | **11** | **24,15** |
/// | 1,15 | 7 | 17,85 |
/// | 1,25 | 5 | 18,90 |
///
/// **85% menos trocas, e a vantagem de correr intacta.** A coluna da direita
/// oscila ~3 unidades porque o caso "andando" e ele mesmo um vaivem e a fase
/// importa; afinar mais que isso seria ajustar ruido.
///
/// E uma nota de metodo: a primeira medicao do tremor usou DISTANCIA (andou muito,
/// saiu pouco) e nao enxergou nada — porque pastar em circulo tambem anda sem sair
/// do lugar, e isso e o desenho. O medidor certo e **quantas vezes ela muda de
/// ideia**.
inline constexpr float kKeepRunning = 1.10f;

/// Uma ovelha: onde ela esta.
///
/// Nao ha velocidade aqui, e isso e escolha. A ovelha nao tem inercia — ela foge
/// enquanto o cao esta perto e para no instante em que ele sai do alcance. Dar
/// inercia a ela seria dar um terceiro numero para o jogador prever, e a
/// fronteira deste jogo e justamente que a resposta a presenca seja legivel.
///
/// O que ela tem e uma DERIVA lenta para quando ninguem esta por perto — e ela
/// nunca se soma a fuga. Ver `Graze.h`.
struct Sheep
{
    Vec2 position = {};

    /// Morta por um lobo. A ovelha continua no vetor, e o passo inteiro a pula.
    ///
    /// Um `bool` aqui merece a mesma defesa que o `pocketed` do Cue: ele diz o
    /// ESTADO de uma coisa so, e nao que TIPO de coisa ela e — e e consultado num
    /// lugar so, as passadas do `Pasture::step()`. Tira-la do vetor custaria os
    /// indices, e a contagem do redil precisa saber quantas EXISTIAM.
    bool alive = true;

    /// A direcao da deriva quando ninguem esta por perto, em radianos, e quanto
    /// ela gira por segundo. Ver `Graze.h` — inclusive por que a ovelha NAO
    /// pasta enquanto foge.
    float wander = 0.0f;
    float wanderTurn = 0.0f;

    /// Para onde ela esta disparando de uma ameaca que ELA viu — nulo quando nao
    /// esta fugindo, ou quando esta fugindo por contagio.
    ///
    /// E a unica coisa que uma ovelha publica para as outras, e a razao de ela
    /// existir e o contagio de susto (degrau 05i). Quem dispara por contagio
    /// **nao** preenche isto: o susto anda UM SALTO, e nao vira corrente.
    Vec2 bolting = {};

    /// Com que numeros o cerebro decide por esta ovelha. Ver `SheepBrain.h`.
    Temperament temperament;
};

} // namespace fold::domain
