# 05h-b - O cao tambem decide

- **Status:** done
- **Prioridade:** media - fecha o ultimo "decide e depois e corrigido".
- **Categoria:** Dominio
- **Depende de:** task 05h.

## A pergunta do dono

> "pode me explicar o motivo da posicao do dog estar alterando nos dois primeiros
> loops do step?"

Eram duas regras, e as duas deliberadas: o passo 2 tirava o cao de dentro das
ovelhas (a fronteira-titulo: ele nunca empurra ninguem) e o passo 3, de dentro dos
solidos.

Ele era o unico ainda corrigido depois de andar, e havia uma razao boa: **ele nao
tem cerebro**. Quem decide e o jogador, e nao da para pedir ao jogador que evite a
arvore antes de encostar nela.

Mas medindo o custo, ele deixou de ser aceitavel: correndo de frente contra um
tronco, o cao **afundava ate 1,58 unidades por quadro** — 14% do corpo — num
tremor de entra-e-sai enquanto a tecla estivesse apertada.

## O que mudou

O comando passa pelo `viable()` antes de o cao andar, como o de qualquer bicho. O
`advance()` virou `stride()`: gasta folego e **devolve o passo que ele quer dar**,
sem escrever em nada.

Nasceu o `DogSight`, e ele tem duas coisas proprias:

**A ovelha e `Solid` para ele.** Do lado dele ela e uma parede; do lado dela, ele
nao existe como obstaculo. **A assimetria e o jogo inteiro**, e ate aqui era um
`pushOut` com os argumentos numa ordem e nunca na outra.

**Ele nao tem vista.** A ovelha e o lobo tem `sight` porque decidem *o que fazer*
com o que veem. O cao nao decide nada — quem decide e o jogador, que enxerga a
tela inteira. Dar um raio a ele seria inventar uma limitacao que o jogador nao
tem. O corte que existe (`kCloseEnough`) e de custo, e nao de regra.

**E ele nao tem DESEMPATE** (`std::nullopt`), que e a unica diferenca em relacao
aos outros dois. Sair de lado quando o jogador aperta para a frente e o jogo
decidindo por ele: ninguem pediu para ir de lado. Ele PARA, como em qualquer jogo
quando se anda de frente contra uma parede. Escorregar continua acontecendo quando
a direcao chega torta — ai a componente rente e do jogador, e nao inventada.

## O buraco que isso abriu, e so a suite mostrou

Apagar as duas correcoes juntas foi errado, porque elas **nao eram a mesma coisa**:

| | quem cede |
|---|---|
| o cao anda contra a ovelha | **ele desvia**, no passo 1 |
| a ovelha anda contra o cao PARADO | **ele cede**, no passo 5 |

O desvio so protege enquanto ele se move. Uma ovelha fugindo que chega num cao
parado nao tem obrigacao nenhuma de desviar — ele nao e solido para ela, e essa
ausencia e a fronteira-titulo.

Sem a segunda, ela **atravessava** o cao. E o efeito nao era cosmetico: o lobo
chegava ate o cao parado, a distracao dele tomava conta, e a ovelha **sobrevivia
os 20 segundos inteiros do teste** em vez de 3,05 s.

> Uma regra de colisao sumindo virou um jogo mais facil, em silencio.

A correcao voltou, e mudou de lugar: vem **depois** das ovelhas, para ele ceder a
onde elas estao agora, e nao a onde estavam no quadro passado. Ha teste para ela.

## O `Separation.h` quase morreu

Com o passo 3 apagado, `nudgeOut` ficou com um chamador so — este. E ele fica para
sempre, pelo mesmo motivo de sempre: o cao nao tem cerebro.

Sobraram `kDogYieldsToSheep` e nada mais: o `kDogYieldsToSolid` morreu com o passo
3, porque agora o cao **desvia** do solido em vez de ser expulso dele.

## Criterios de Aceite

- [x] O comando do cao passa pelo `viable()`; `advance()` virou `stride()`.
- [x] `DogSight`: a ovelha viva e `Solid` para ele, e ele nao tem vista.
- [x] Sem desempate: de frente contra o tronco ele PARA.
- [x] O cao continua cedendo a quem anda para cima dele, e ha teste.
- [x] `kDogYieldsToSolid` apagada com o passo 3.
- [x] Suite verde (140).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** correndo de frente contra tronco/pedra/ovelha, o cao
      **para limpo**, sem tremer; chegando torto, ele escorrega; e empurrar o
      rebanho continua exatamente como era.
