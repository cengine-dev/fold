# 04 - Dominio: a cerca e o redil

- **Status:** done (2026-08-06 - validado jogando pelo dono)
- **Prioridade:** alta - traz a pergunta do GRUPO.
- **Categoria:** Dominio
- **Depende de:** task 03 (rebanho e obstaculos).

## Contexto

O pasto ganha limites, e o jogo ganha um **objetivo**. Com ele vem a pergunta que
este degrau existe para fazer, e que nenhum dos treze jogos anteriores fez:

> **O rebanho esta no redil?**

Nao e uma pergunta sobre uma entidade. E sobre o grupo, e a resposta exige
decidir o que conta.

## A resposta: todas dentro AO MESMO TEMPO

A alternativa obvia — contar cumulativamente quem ja passou pelo redil — seria um
jogo diferente e pior: cada ovelha entregue ficaria entregue, e a unica
dificuldade restante seria caminhar.

Sendo **instantanea**, a ultima ovelha e sempre a mais dificil, porque empurra-la
para dentro passa perto de quem ja esta la. E dai vem a tensao inteira:

> **Empurrar a ultima para dentro pode empurrar a primeira para fora.**

E o redil **nao retem** — nao ha porteira (ela e um aprimoramento, do degrau 07).
A boca do redil e o lugar mais perigoso do mapa, e o jogador tem de aprender a
entrar por um angulo que nao varra o que ja esta dentro.

*(Rebanho vazio responde `true`, e nao e caso de canto por acaso: "todas dentro" e
verdade quando nao ha nenhuma, e a alternativa travaria uma fase sem ovelhas para
sempre. Mesma escolha que a mesa vazia do Cue.)*

## As paredes do redil sao ESTACAS, e a parede EMERGE do espacamento

Uma parede retangular exigiria colisao circulo-x-retangulo: uma segunda
geometria, um segundo mecanismo, e um caso que a `contact()` da task 22a nao
cobre — e que atrapalharia a evidencia que este jogo esta construindo.

Em vez disso o redil e uma fileira de **estacas**: circulos pequenos, espacados
10 com raio 6, de modo que as bordas se sobrepoem e nao cabe ovelha entre elas.

Isso nao e esperteza; e o mesmo criterio de sempre. **O jogo ganhou uma QUARTA
politica sobre o mesmo mecanismo em vez de um mecanismo novo** — e, de quebra, um
redil de estacas e o que um redil de verdade e.

E as estacas entram na **mesma lista** das arvores. Nada no passo distingue umas
das outras: um redil que precisasse de codigo proprio para bloquear seria um
segundo mecanismo fazendo o trabalho do primeiro.

Dois testes guardam o que a geometria promete: as estacas vizinhas **se
sobrepoem**, e as **quinas estao fechadas** — uma quina aberta e um buraco, e ela
e o lugar mais facil de esquecer.

## A cerca resolve EIXO A EIXO, e o Cue explicou por que isso e certo

A revisao do Cue deixou a frase que decide:

> **O erro nunca foi usar os eixos: foi usa-los quando a normal nao e um deles.**

Quatro cercas perpendiculares sao quatro restricoes independentes, e as normais
delas SAO os eixos. Por isso o `Field.cpp` nao usa o `contact()` — usa-lo aqui
seria aplicar a ferramenta da normal arbitraria a um caso que nao tem normal
arbitraria. E ha teste para a quina: a ordem entre os dois eixos nao muda o
resultado.

**E a cerca nao devolve: ela SEGURA.** Uma ovelha prensada contra ela para — e
usar isso a favor (prensar o rebanho contra a cerca) e a primeira tatica que o
jogo ensina. Mesma familia do encalhe do degrau 03: *encalhar e o problema do
jogador*, e a cerca e o encalhe maior que existe.

## Tres testes falharam quando a cerca chegou, e o defeito era o CENARIO

Ate o degrau 03 a origem `(0,0)` era um lugar como outro qualquer, e metade dos
testes do `Pasture` montava a cena ali. A partir do 04 ela e a **quina da
cerca** — e a cerca passou a entrar em toda medicao sem ninguem pedir.

O conserto foi mover os cenarios para o meio do pasto, e a licao ficou escrita no
arquivo:

> **Um teste montado na borda testa a borda**, e nao o que ele afirma.

## O que subiu para o dominio

As dimensoes do pasto eram constantes de TELA ate o degrau 03 (um pedaco
desenhado) e subiram agora, no momento em que passaram a decidir uma regra
(ninguem sai). A tela le de la e so escolhe onde desenhar.

E o mapa **ainda cabe na tela**. Ele cresce no degrau 09, junto com a camera —
crescer antes seria esconder metade do jogo sem ninguem para mostra-la.

## Criterios de Aceite

- [x] Cerca grampeando os quatro lados, eixo a eixo, com teste de quina.
- [x] Redil com abertura, feito de estacas que se sobrepoem; quinas fechadas.
- [x] As estacas entram na mesma lista das arvores.
- [x] `penned()` e `allPenned()` — a pergunta do GRUPO, instantanea.
- [x] O redil NAO retem, e ha teste para a ovelha que sai.
- [x] Rebanho vazio responde `true`.
- [x] Cenarios de teste movidos para fora da cerca.
- [x] Suite verde (64).
- [x] Build MSBuild verde (Release|x64).
- [x] Nenhum include do The-Forge em `src/fold/`.
- [x] **Validar jogando:** ninguem sai do pasto; o redil segura pelas estacas e
      so deixa passar pelo vao; o contador "no redil: N de M" sobe e **desce**;
      com todas dentro o retangulo acende e o titulo muda; **empurrar a ultima
      para dentro faz a primeira sair.**
