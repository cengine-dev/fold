# Fold (pastoreio)

Decimo quarto jogo de estudo sobre a
[cengine](https://github.com/cengine-dev/cengine), com a plataforma The-Forge
via
[platform-theforge-common](https://github.com/cengine-dev/platform-theforge-common).

Um cao, um rebanho, e lobos. Voce nunca empurra nada: chega perto, e as coisas
cedem. Leve todas as ovelhas ao redil antes que os lobos as alcancem — e
sobreviva.

O nome tem dois sentidos, e os dois valem: *the fold* e o **redil**, e *to fold*
e **dobrar, ceder** — que e o que o rebanho faz ao redor do cao.

## Por que este jogo

A revisao do Cue deixou uma pergunta afiada e uma candidata pronta:

- **task 22a (`contact()` para circulos): 1 de 2, com a API ja desenhada.** A
  separacao entre ovelhas e o mecanismo central deste jogo, e ovelha contra
  arvore e o MESMO calculo com outro significado — dois usos no mesmo jogo.
  **A extracao acontece COM o consumidor** (degrau 10).
- **`camera2d` e `anim` dormem desde o zelda, o 6o jogo.** Usa-los nao fecha
  candidata nenhuma: **responde a pergunta que a revisao do Cue deixou aberta** —
  eles envelheceram bem? Sete jogos e tempo suficiente para uma API mentir sem
  ninguem notar.

E o eixo que escolheu este jogo e o que aquela revisao corrigiu: nao e
"continuo x discreto", e sim **o mundo e maior que a tela? as coisas tem
quadros?** As duas respostas aqui sao sim.

## Fronteiras que este jogo persegue

**Fronteira-titulo: o CONTROLE INDIRETO.**

> **O jogador tem um recurso so, e ele e a propria POSICAO.** A ovelha foge da
> presenca, o lobo recua dela, e o cao so pode estar num lugar de cada vez. **Ele
> nunca empurra nada — mas pode ser mordido.**

Nos treze jogos anteriores o jogador sempre moveu o que queria mover, ou nao
moveu nada (o Cue, que so assiste). Aqui o objeto do controle e o objeto do jogo
sao **coisas diferentes**.

**O dominio fala de um GRUPO.** *O rebanho esta no redil?* nao e uma pergunta
sobre uma entidade — e a resposta exige decidir o que conta. Aqui: **todas
dentro ao mesmo tempo**, e o redil **nao retem**. Dai sai a tensao inteira do
jogo: empurrar a ultima para dentro pode empurrar a primeira para fora.

**Progressao que atravessa rodadas.** Bulwark teve economia (gastar para
construir) e Tactics teve orcamento de acao, mas nenhum jogo teve as
**capacidades do proprio jogador mudando de forma permanente**.

**A ROTACAO de habilidades.** O cao **nao tem ataque de fabrica** — todo dano vem
de habilidade, e habilidade tem recarga. Duas habilidades de dano com recargas
diferentes criam a decisao de qual guardar. E vale a distincao: o ecossistema ja
vetou "cooldown" como candidata a lib (o do som de tiro, no bulwark), mas aquele
era **politica de apresentacao**; este e uma **REGRA** — quantas vezes a acao e
legal.

## Escopo FECHADO

Um cao, ovelhas, lobos, um campo grande (cerca de madeira nos lados curtos, mata
fechada nos longos), arvores e pedras que bloqueiam, um redil sem porta. XP por
ovelha entregue; ao subir de nivel, **tres opcoes e o jogador escolhe uma**. A
fase acaba com o rebanho no redil; a corrida acaba quando o cao morre. Placar =
fases aguentadas.

**Dez aprimoramentos, cobrindo QUATRO formas:**

| forma | quais |
|---|---|
| muda um numero do cao | `alcance` `velocidade` `vida` `couro` `folego` |
| acrescenta um verbo com recarga | `latido` `patada` `mordida` `uivo` |
| **muda uma regra do MUNDO** | `porteira` (o redil passa a reter) |

*(A quarta forma — passivo com relogio — fica no bolso com a `regeneracao`.)*

**No bolso:** faro, pastoreio manso, regeneracao. **Fora de escopo:** dia/noite,
economia, mais de um mapa, tosquia, multiplos caes, chefes. Se algum parecer
irresistivel no meio do caminho, a resposta e a dos treze jogos anteriores: **e
outro jogo.**

## As formas obvias que erram, nomeadas ANTES da primeira linha

**1. Boids.** Tres forcas somadas com pesos ajustaveis. E um modelo de
APARENCIA — o Reynolds fez aquilo para animacao, em 1986, e nao para
jogabilidade. Com pesos, o jogador deixa de prever o rebanho, e um jogo de
habilidade em que nao da para prever vira jogo de sorte. E nao e testavel: um
teste so poderia afirmar "a soma deu este vetor", que e reescrever o codigo.

O certo sao **duas regras geometricas e verificaveis**: a ovelha foge do cao
abaixo de uma distancia, e duas ovelhas nao se sobrepoem.

E a coesao? **Ela nao cai de graca — e comprada com DISTANCIA** (medido no degrau
02, corrigindo a previsao do plano). Cada ovelha foge pela SUA linha ate o cao: de
longe as linhas sao quase paralelas e o rebanho anda junto; de perto elas se abrem
em leque, e com o cao no meio o rebanho se rasga.

A terceira regra dos boids continua fora, e agora por um motivo melhor: **e o
jogador quem fornece a coesao, com a propria posicao.** Se ela fosse automatica,
empurrar o rebanho seria apontar e andar.

**2. O cao empurrar por colisao.** Mataria a fronteira-titulo: viraria empurrar
caixas. A ovelha reage a PRESENCA, nunca ao contato.

**3. Pathfinding para a ovelha contornar a arvore.** Vetado no ecossistema com
contra-evidencia — zelda e delve recusaram por escrito, no proprio codigo. A
ovelha encalha na arvore, e **encalhar e o problema do JOGADOR**, nao da IA. Este
jogo vira o terceiro caso a confirmar o veto.

**4. Uma interface `Ability` com `apply()` virtual.** Hierarquia de quatro
implementacoes e mais cerimonia que um `switch` de quatro casos — e o `switch` e
testavel de fora.

## Estrutura

```
src/main_theforge.cpp             entry point + composition root
src/fold/domain/                  regras puras — nasce no degrau 02
src/fold/app/                     GameRouter + estados (navegacao)
src/platform/theforge/            cenas, atlas, audio
  PC_VS2019/FoldForge.sln         build MSBuild (Release|x64)
test/fold/domain/                 suite CMake/CTest do dominio
.ai/task/                         o plano, um arquivo por degrau
```

Includes qualificados (`#include "fold/domain/..."`), include dir em `src`.

## Build

Pre-requisitos: a solution `Unit_Tests` do The-Forge buildada na mesma
Configuration, e os checkouts irmaos `../cengine` (>= 0.15.0) e
`../platform-theforge-common` (>= 0.12.0).

```
MSBuild src/platform/theforge/PC_VS2019/FoldForge.sln -p:Configuration=Release -p:Platform=x64
```

A suite do dominio (CMake/CTest) nasce junto com a primeira regra, no degrau 02.

## Estado

Degraus 01 (casco) e 02 (presenca e folego) done. O plano completo esta em
[`.ai/task/README.md`](.ai/task/README.md).
