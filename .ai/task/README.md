# Plano de trabalho - Fold (pastoreio)

Decimo quarto jogo do ecossistema cengine.

A revisao do Cue fechou **sem divida**, mas com duas coisas na mesa: uma
candidata com a API ja desenhada, e uma pergunta em aberto sobre a engine.

## O que este jogo fecha, e o que ele VALIDA

Sao naturezas diferentes, e vale separar.

**FECHA — task 22a (`contact()` para circulos): 1 de 2.** A revisao do Cue
redesenhou a task 22 e deixou a API escrita:

```cpp
struct Contact { bool touching; Vec2 normal; float depth; };
[[nodiscard]] Contact contact(const Circle& a, const Circle& b);
```

Aqui a separacao entre ovelhas e o mecanismo central, e ovelha contra arvore e o
MESMO calculo com outro significado — **dois usos no mesmo jogo**, o que torna a
evidencia mais forte que a do Cue sozinho. A extracao acontece no degrau 10, COM
o consumidor.

**VALIDA — `camera2d` e `anim`, parados desde o zelda (6o jogo).** Usa-los nao
fecha candidata nenhuma. Responde a pergunta que a revisao do Cue deixou aberta:
**eles envelheceram bem?** Sete jogos e tempo suficiente para uma API mentir sem
ninguem notar, e ninguem descobre isso lendo o header.

E o eixo que escolheu este jogo e o que aquela revisao **corrigiu**: nao e
"continuo x discreto" — e *o mundo e maior que a tela? as coisas tem quadros?*

## As fronteiras

**Fronteira-titulo: o CONTROLE INDIRETO.**

> **O jogador tem um recurso so, e ele e a propria POSICAO.** A ovelha foge da
> presenca, o lobo recua dela, e o cao so pode estar num lugar de cada vez. **Ele
> nunca empurra nada — mas pode ser mordido.**

Nos treze jogos anteriores o jogador sempre moveu o que queria mover, ou nao
moveu nada (Cue). Aqui o objeto do controle e o objeto do jogo sao coisas
diferentes — e o cao **nao tem ataque de fabrica**, o que mantem a presenca como
unica ferramenta ate a primeira habilidade chegar.

**O dominio fala de um GRUPO.** *O rebanho esta no redil?* nao e pergunta sobre
uma entidade. Aqui: todas dentro AO MESMO TEMPO, e o redil nao retem — dai a
tensao de empurrar a ultima para dentro e perder a primeira.

**Progressao que atravessa rodadas.** Nenhum jogo teve as capacidades do proprio
jogador mudando de forma permanente.

**A ROTACAO de habilidades.** Duas de dano com recargas diferentes criam a
decisao de qual guardar. E o `cooldown` daqui e **regra** (quantas vezes a acao e
legal), e nao a *politica de apresentacao* que o bulwark vetou (quantos tiros por
segundo o ouvido aguenta).

## Degraus

Um validado por vez (validado JOGANDO, sem automacao); nada entra nas libs antes
de o consumidor forcar (ADR 0002).

| # | Task | Status | Categoria | A pergunta que ele isola |
|---|------|--------|-----------|--------------------------|
| 01 | [Bootstrap do casco](01-bootstrap-casco.md) | done | Plataforma | o molde do Cue, sem novidade — de proposito |
| 02 | [Dominio: o cao cansa, a ovelha foge](02-dominio-presenca-estamina.md) | done | Dominio | **presenca** e **estamina** |
| 03 | [Dominio: rebanho e obstaculos](03-dominio-rebanho-obstaculos.md) | done | Dominio | **2a evidencia da 22a**, em dois usos |
| 04 | [Dominio: a cerca e o redil](04-dominio-cerca-redil.md) | done | Dominio | **a pergunta do GRUPO** |
| 05 | [Dominio: o lobo](05-dominio-o-lobo.md) | done | Dominio | a 2a IA; vida e defesa nascem aqui |
| 05b | [A ovelha que pasta](05b-a-ovelha-que-pasta.md) | done | Dominio | *(fora do plano — pedido do dono)* movimento ocioso |
| 05c | [O cerebro da ovelha](05c-o-cerebro-da-ovelha.md) | done | Dominio | *(fora do plano — pedido do dono)* **onde a decisao acontece** |
| 05d | [A direcao e uma escolha](05d-a-direcao-e-uma-escolha.md) | done | Dominio | *(fora do plano — o dono achou o defeito)* **intencao vs sobreposicao** |
| 05e | [O vocabulario da percepcao](05e-o-vocabulario-da-percepcao.md) | done | Dominio | *(correcao de rota)* **papel, e nao especie** |
| 05f | [O cerebro do lobo](05f-o-cerebro-do-lobo.md) | done | Dominio | a ultima IA sai do `Pasture` |
| 05f-b | [O lobo olha por onde anda](05f-b-o-lobo-olha-por-onde-anda.md) | done | Dominio | fecha a divida do 05f; **a 2a afirmacao falsa** |
| 05g | [O medo tem posto](05g-o-medo-tem-posto.md) | done | Dominio | **o 0,52 s**: lobo ganha do cao |
| 05h | [A vizinha](05h-a-vizinha.md) | done | Dominio | `Kin` evitada; **a separacao morre** |
| 05h-b | [O cao tambem decide](05h-b-o-cao-tambem-decide.md) | done | Dominio | o ultimo "decide e depois e corrigido" |
| 05h-c | [Sem arbitro externo](05h-c-sem-arbitro-externo.md) | done | Dominio | `Separation` e `keepInside` MORREM |
| 05i | [O contagio de susto](05i-o-contagio-de-susto.md) | done | Dominio | **salto unico**; alinhamento, nao coesao |
| 05j | [Espremida, ela sai pelo lado](05j-espremida-ela-sai-pelo-lado.md) | in progress | Dominio | achado JOGANDO; a perpendicular |
| 06 | Dominio: a fase e a corrida | todo | Dominio | o loop, a morte do cao, a escalada |
| 07 | Dominio: XP, nivel e a oferta | todo | Dominio | **progressao entre rodadas** |
| 08 | Dominio: habilidades e recarga | todo | Dominio | **a rotacao** |
| 09 | O mundo maior que a tela | todo | Plataforma | **`camera2d` acorda** |
| 10 | O `contact()` SOBE | todo | Engine | a extracao acontece COM o consumidor |
| 11 | Arte procedural | todo | Pipeline | **`anim` acorda** |
| 12 | Audio e fechamento | todo | Politica do jogo | |
| 13 | Revisao de candidatas | todo | Ecossistema | as duas metades envelheceram bem? |

**Sete degraus de dominio, e nao quatro**, porque o dominio de fato cresceu — e
cada um continua isolando UMA pergunta que se valida jogando sozinha. **E o maior
jogo do ecossistema** (os anteriores tiveram 9 a 10), e isso e deliberado.

**Uma disciplina que vale escrever:** cada campo nasce no degrau em que alguem o
LE. A estamina tem leitor imediato (correr cansa) e o alcance tambem (a fuga);
**vida e defesa nascem no degrau 05**, com o lobo, que e quem morde. Campo que
ninguem le e a antecipacao que a casa cobra das libs.

**O degrau 10 e uma promocao PLANEJADA**, e nao uma esperanca — a regra do ADR
0002 continua valendo: se o consumidor pedir mudanca na API que o Cue desenhou, a
mudanca acontece ali. E se a forma nao servir, o degrau vira parecer em vez de
release.

## Escopo FECHADO

Um cao, ovelhas, lobos, um campo grande (cerca nos lados curtos, mata nos
longos), arvores e pedras que bloqueiam, um redil sem porta. XP por ovelha
entregue; ao subir de nivel, tres opcoes e o jogador escolhe uma. A fase acaba
com o rebanho no redil; a corrida acaba quando o cao morre. Placar = fases.

**Dez aprimoramentos, cobrindo QUATRO formas:**

| forma | quais |
|---|---|
| muda um numero do cao | `alcance` `velocidade` `vida` `couro` `folego` |
| acrescenta um verbo com recarga | `latido` `patada` `mordida` `uivo` |
| muda uma regra do MUNDO | `porteira` |

Nao sao dez porque dez e bonito: sao **as que cobrem as formas**, com mais de um
exemplo onde a forma e comum. Com as formas provadas, acrescentar a decima
primeira e uma linha — que e a mesma logica que a casa usa para as libs, aplicada
para dentro do jogo.

**No bolso:** faro, pastoreio manso, regeneracao.
**Fora:** dia/noite, economia, mais de um mapa, tosquia, multiplos caes, chefes.

## As formas obvias que erram, nomeadas ANTES da primeira linha

**1. Boids.** Tres forcas com pesos ajustaveis. Modelo de APARENCIA (Reynolds,
1986, feito para animacao), nao de jogabilidade: com pesos, o jogador nao preve o
rebanho, e o jogo vira sorte. E nao e testavel — um teste so poderia afirmar "a
soma deu este vetor".

> O certo sao **duas regras geometricas**: fugir do cao, e nao se sobrepor. **A
> coesao NAO cai de graca — ela e comprada com DISTANCIA.**

*(Corrigido no degrau 02, medindo.* O plano dizia que a coesao caia de graca
porque "ovelhas empurradas pelo mesmo cao vao para o mesmo lado". **Isso vale so a
distancia:** cada ovelha foge pela SUA linha ate o cao, e de perto essas linhas se
abrem em leque — com o cao entre duas, elas vao para lados opostos. Nenhuma
quantidade de presenca conserta: e geometria.

**E a correcao melhora o jogo.** Se a coesao fosse automatica, empurrar o rebanho
seria apontar e andar; assim, e o JOGADOR quem fornece a coesao, com a propria
posicao — a fronteira-titulo fazendo o que promete. A terceira regra dos boids
continua fora, e agora por um motivo melhor.*)

**2. O cao empurrar por colisao.** Mataria a fronteira-titulo. A ovelha reage a
PRESENCA, nunca ao contato.

**3. Pathfinding para contornar a arvore.** Vetado no ecossistema com
contra-evidencia (zelda `World.cpp:394`, delve `Dungeon.cpp:268`). A ovelha
encalha, e **encalhar e o problema do jogador**. Este jogo vira o 3o caso a
confirmar o veto.

**4. Uma interface `Ability` com `apply()` virtual.** Hierarquia de quatro
implementacoes e mais cerimonia que um `switch` de quatro casos, e o `switch` e
testavel de fora.

## Nota de contexto

Se o teclado bastar para o jogo inteiro — o cao anda com as setas, as habilidades
sao teclas, a oferta cabe em 1/2/3 — este sera **o primeiro jogo desde o delve
sem uma linha de ponteiro**. Isso e informacao para o degrau 13, e nao lacuna: o
Tactics ja registrou que um jogo completo pode nao usar modulos disponiveis, e
que medir um modulo por quantos jogos o linkam mediria a coincidencia de generos.
