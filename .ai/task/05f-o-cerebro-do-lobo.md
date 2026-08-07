# 05f - O cerebro do lobo

- **Status:** done
- **Prioridade:** alta - correcao de rota (05e -> 05h).
- **Categoria:** Dominio
- **Depende de:** task 05e (o vocabulario).

## A assimetria era acidental

A ovelha ganhou cerebro no 05c porque um defeito medido forcou. O lobo nunca
teve, e a IA dele ficou escrita inline no passo 6 do `Pasture` — **nao por
decisao de projeto**, mas porque o `Pasture` possui o estado, e possuir o estado
e um ima: qualquer coisa que precise do cao, do rebanho e dos lobos ao mesmo
tempo vai parar onde eles estao.

Nao houve escolha entre dar cerebro a um e nao ao outro. Houve um defeito que
forcou um lado.

Pior: a decisao do lobo estava **partida em dois**. O `chooseTarget()` escolhia o
alvo num arquivo, e o passo que seguia esse alvo estava escrito a tres linhas de
distancia dentro do laco do pasto. Meia decisao em cada lugar.

## A escolha de alvo, sem uma palavra sobre especie

Era um `if` sobre o cao:

```cpp
if (distancia(cao) < kWolfDistraction) return o cao;
return a ovelha viva mais proxima;
```

Virou uma regra sobre numeros, com o cao chegando ao cerebro como `Prey` de
**roubo 90** e as ovelhas como `Prey` de roubo **0**:

1. entre as presas dentro do proprio raio de roubo, vence a mais proxima;
2. nao havendo nenhuma, vence a mais proxima de todas.

Isso da exatamente o comportamento de sempre — e agora cabe uma presa que roube
de 200, ou um cao cujo roubo suba com um aprimoramento, **sem tocar no cerebro**.

Duas regras mudaram de casa, e as duas para o lugar certo:

| | onde estava | onde esta |
|---|---|---|
| *o cao perto vem antes* | `if` sobre especie | numero no `Seen`, comparado pelo cerebro |
| *quem morreu nao e presa* | dentro da escolha | no **filtro** — a morta nao chega a ser percebida |

A segunda e o corte de sempre: o cerebro decide entre o que existe para ele, e *o
que existe para ele* e outra pergunta.

## O que o lobo NAO decide

**A mordida.** Ela escreve na ovelha e no cao, entao nao e algo que ele aplica
sozinho: e consequencia, e consequencia e do sequenciador. Fica no `Pasture`.

**Por onde passar.** Ele nao percebe solido nenhum: anda reto, entra na arvore, e
o `Pasture` o expulsa depois. E **exatamente o estado em que a ovelha estava
antes do 05d**, quando a direcao dela era o residuo de um empurrao.

Preservado de proposito — o degrau prometeu nao mexer em comportamento. Mas agora
e uma **ausencia escrita**, com teste que cai no dia em que alguem der olhos ao
lobo e obriga a decisao. Antes era uma ausencia que ninguem conseguia notar.

## Uma divida declarada: o lobo e onisciente

`kWolfSight` cobre o pasto inteiro (a diagonal e ~1285). Nao e desenho — e o que
ja existia, quando a escolha varria o rebanho sem limite nenhum.

A pergunta fica escrita: **um lobo que PERDE o rebanho de vista e um jogo
diferente** — daria para atrai-lo para longe e ele nao voltar sozinho, o que muda
o valor da distracao pelo cao. Reduzir o numero pede um comportamento novo junto:
*o que faz um lobo que nao ve ninguem?*

## A mudanca de comportamento que escapou, e que ficou

O degrau prometeu zero, e teve uma. **A suite nao pegou** — foi notada relendo a
regra antiga contra a nova.

Antes, o cao so era considerado dentro dos 90. Sem ovelha viva e com o cao longe,
nao havia presa e o lobo ficava parado. Agora o cao e presa como qualquer outra
enquanto estiver na vista, entao ele vem — de onde estiver.

**Manteve-se**, por duas razoes:

- entregar o cao ao cerebro so quando ele ja venceu seria esconder a regra no
  FILTRO, que e o erro que o 05d passou inteiro consertando;
- o estado nao existe no jogo: `allPenned()` responde `true` com o rebanho vazio,
  entao a fase acaba no mesmo passo em que a ultima ovelha morre.

Ha teste nomeando isso. Uma mudanca silenciosa e pior que uma mudanca errada.

## A cena tambem perdeu o vocabulario

Ela desenha a linha de caca em cor diferente quando o lobo vem atras do jogador.
Isso era `prey.isDog`. Agora **a cena compara o alvo com a posicao do cao** — quem
sabe que aquilo e o cao e quem desenha, e nao o lobo: para ele sao todos presa.

## Criterios de Aceite

- [x] `WolfSight` e `WolfBrain` existem; `Hunt.h/.cpp` apagados.
- [x] O `Pasture::step()` nao tem mais nenhuma regra de comportamento.
- [x] A prioridade do cao e um NUMERO, e nao um `if` sobre especie.
- [x] "Morta nao e presa" mora no filtro.
- [x] As oito afirmacoes do `HuntTest` foram portadas, e nao descartadas.
- [x] A divida (o lobo nao ve solidos) tem teste que a nomeia.
- [x] A mudanca de comportamento que escapou esta registrada e testada.
- [x] Suite verde (127).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** os lobos cacam igual ao de sempre, a linha de caca
      continua aparecendo, e chegar perto de um lobo continua trazendo-o atras de
      voce — na mesma distancia de antes.
