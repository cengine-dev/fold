# 02 - Dominio: o cao cansa, a ovelha foge

- **Status:** done (2026-08-06 - validado jogando pelo dono)
- **Prioridade:** alta - e a primeira regra, e com ela nasce a suite.
- **Categoria:** Dominio
- **Depende de:** task 01 (o casco).

## Contexto

`src/fold/domain/` deixa de ser vazio com as duas coisas de que tudo o resto
depende: **a presenca** (a ovelha foge do cao) e **o folego** (correr custa).

A suite CMake/CTest nasce junto, como nos irmaos.

## A regra da fuga cabe em oito linhas, e o tamanho e o ponto

A forma obvia que erra estava nomeada antes da primeira linha do jogo: **boids**,
tres forcas somadas com pesos ajustaveis. Recusada por dois motivos, e nenhum de
gosto:

1. **e um modelo de APARENCIA** — o Reynolds fez aquilo em 1986 para animacao. Com
   pesos, o jogador deixa de prever o rebanho, e um jogo de habilidade em que nao
   da para prever vira um jogo de sorte;
2. **nao e testavel** — um teste sobre a soma de tres forcas so pode afirmar "a
   soma deu este vetor", que e reescrever o codigo dentro do teste.

No lugar: **fugir** (aqui) e **nao se sobrepor** (degrau 03). E duas escolhas
pequenas que so aparecem escrevendo:

- **velocidade de fuga CONSTANTE**, e nao maior quando o cao chega perto. A
  resposta gradual e a escolha comum, e foi recusada pelo mesmo motivo dos boids:
  com velocidade constante o alcance e uma **linha dura**, e o jogador aprende
  exatamente onde ela esta. Com resposta gradual, ele aprenderia uma curva;
- **a ovelha nao tem inercia** — ela para no instante em que o cao sai do
  alcance. Inercia seria um terceiro numero para prever.

## O achado do degrau: a COESAO NAO cai de graca

O plano deste jogo afirmava, antes da primeira linha, que a terceira regra dos
boids nao precisaria existir:

> A coesao cai de graca — ovelhas empurradas pelo mesmo cao vao para o mesmo
> lado.

**Isso e verdade so a DISTANCIA**, e a suite mostrou. Cada ovelha foge pela SUA
linha ate o cao: de longe essas linhas sao quase paralelas e o rebanho anda
junto; de perto elas se abrem em leque, e o rebanho se rasga. Com o cao ENTRE
duas ovelhas, elas vao para lados opostos.

Nenhuma quantidade de presenca conserta isso. E geometria.

> **A coesao nao e de graca: ela e comprada com DISTANCIA.** E por isso que
> pastoreio de verdade se faz de longe, em arcos largos — e e o jogador quem
> fornece a coesao, com a propria posicao.

E isso e a fronteira-titulo fazendo exatamente o que promete. **A correcao
melhora o jogo**: se a coesao fosse automatica, empurrar o rebanho seria so
apontar e andar. O erro estava na previsao, e nao no desenho — e a
`WalkingINTOTheMiddle`/`FromFAR` da suite guarda os dois lados.

*(O plano e o README foram corrigidos. Uma previsao errada que se descobre no
segundo degrau e barata; a mesma previsao sobrevivendo ate a revisao seria uma
mentira no ledger.)*

## A suite corrigiu uma CONSTANTE, e o motivo vale mais que ela

`kWalkSpeed` nasceu 55, com o raciocinio de que "andar (55) e mais lento que a
fuga (70), entao andando voce perde terreno e so a corrida empurra o rebanho".

A primeira metade e verdade. **A segunda nao**, e medindo aparece um equilibrio
que ninguem tinha previsto: a ovelha que escapa do alcance PARA, o cao que
continua andando volta a alcanca-la, e ela foge de novo. Ela cavalga a **borda**
do alcance, e o rebanho vai sendo empurrado na velocidade do cao.

> **A velocidade com que o rebanho anda e `min(velocidade do cao, fuga da
> ovelha)`.**

Com 55 contra 70, correr rendia so 27% a mais — pouco para um recurso que se
pretende central. Com **40**, rende 75% no empurrao e 2,4 vezes no deslocamento.
Nenhuma regra nova foi escrita: mudou um numero, porque a suite mostrou o que a
relacao entre eles produz de verdade.

## Tres testes que custaram versoes, e o que cada erro ensinou

O `RunningKeepsTheSheepInREACH` levou tres tentativas, e as tres falhas foram
informacao:

1. **60 passos, ovelha perto: EMPATE EXATO.** A fuga tem velocidade constante —
   dentro do alcance, correr nao empurra mais forte;
2. **300 passos: INVERTIDO.** A essa altura o cao que corre ja tinha
   **ultrapassado** a ovelha, e ela voltava por onde veio;
3. **e o terceiro erro era de MODELO**, e virou a mudanca do `kWalkSpeed` acima.

O segundo virou teste proprio (`ADogThatRunsTOOFARSendsTheSheepBACK`), e ele
expoe um buraco conhecido: **hoje o cao ATRAVESSA a ovelha.** O degrau 03 fecha
isso, e a correcao certa nao e o cao empurrar (mataria a fronteira-titulo) — e o
cao ser **bloqueado** por ela. Ser bloqueado nao e empurrar, e reforca a licao da
distancia: nao da para atravessar o rebanho em linha reta.

## O limiar do folego existe para impedir um bug

Sem `kWindedUntil`, o cao sem folego alterna correr/andar a cada quadro — um
quadro repoe um pingo, o seguinte gasta. O resultado nao seria "correr devagar":
seria um solavanco, e o jogador nao teria como saber que acabou. **O limiar
transforma "acabou" num estado, e nao num instante.**

E ele produz uma consequencia boa que ninguem escreveu: segurar a corrida da um
**ciclo** de ~1/3 de corrida. Quem administra o folego (recuperando ate o topo)
ganha muito mais que quem segura a tecla — e esse e o degrau de habilidade do
movimento, sem uma regra dizendo isso.

## O `forgeline` ligou aqui, e nao no degrau que o plano previa

O plano dizia "o `forgeline` liga no degrau em que aparecer geometria que precise
de posicao exata". **Era este**: o alcance da presenca e um circulo, e ele nao e
decoracao — **e a regra do jogo desenhada**. Sem ver onde a linha esta, o jogador
nao tem como aprender onde ela esta, e o degrau nao teria como ser validado
jogando.

Mesmo padrao do Cue, onde o batcher chegou tres degraus antes do previsto porque
o consumidor chegou antes.

## Duas decisoes de plataforma

**ESPACO para correr, e nao SHIFT.** `Shift` nao existe no vocabulario da
`cengine::input`, que nomeia so o que os jogos usam — pedir a engine uma tecla
nova por preferencia deste jogo seria o deposito que o ADR 0002 barra. E o espaco
funciona porque esta e a leitura SEGURADA: na fila de edges ele nunca aparece
como `Key::Space`, armadilha que ja custou tempo a tres jogos e que o
`Keyboard.hpp` documenta desde a 0.8.0.

**A ordem do quadro e ESTADO na cena**, e nao evento. O `update` roda 0..N vezes
por quadro e o `input` roda uma; guardar a ordem e o que faz os N passos usarem a
mesma direcao — a diferenca entre o cao andar e o cao tremer.

## O `Vec2` e a SEGUNDA copia, e ela e deliberada

O Cue escreveu a primeira, e a revisao dele previu: *se a `contact()` da 22a
subir, a pergunta volta junto — e provavelmente a resposta e que o vetor da
ENGINE cresce.* Aqui esta o segundo consumidor.

E o degrau 10 vai encontrar um motivo mais forte que a contagem: **a `contact()`
devolve `Vec2 normal`**, e um jogo que recebe uma normal sem poder multiplica-la
recebeu meia resposta. As duas coisas sobem juntas, ou a API chega torta.

## Criterios de Aceite

- [x] `Dog` com folego, limiar de esgotamento e duas velocidades.
- [x] A diagonal nao anda mais rapido (normalizacao no DOMINIO).
- [x] `flee()` com velocidade constante e a borda do alcance de fora.
- [x] O cao anda ANTES das ovelhas, e ha teste para a ordem.
- [x] Os dois lados da coesao guardados por teste (de longe junta, de perto
      rasga).
- [x] Suite CMake/CTest nascida e verde (27).
- [x] Build MSBuild verde (Release|x64).
- [x] Nenhum include do The-Forge em `src/fold/`.
- [x] **Validar jogando:** as setas andam e o espaco corre; a barra de folego
      esvazia e a corrida para sozinha; o circulo de presenca mostra o alcance;
      **chegar de longe leva o rebanho junto, e entrar no meio dele o rasga**.
