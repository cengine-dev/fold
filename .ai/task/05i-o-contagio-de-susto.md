# 05i - O contagio de susto

- **Status:** done
- **Prioridade:** alta - fecha a correcao de rota.
- **Categoria:** Dominio
- **Depende de:** task 05h (a vizinha).

## O ultimo comportamento novo da serie

A ovelha ja evitava a vizinha desde o 05h. Faltava a outra metade do que o dono
pediu: **ela dispara porque a vizinha disparou**, mesmo sem ter visto nada.

Um comportamento novo, `Behaviour::Startled`, com uma regra a mais na mesma
arbitragem por ordem:

> 1. ameaca no alcance -> `Fleeing` (**ver** ganha de ouvir falar);
> 2. vizinha disparando por perto -> `Startled`;
> 3. silencio -> `Grazing`.

## Alinhamento, e nao coesao

Ela corre **no mesmo sentido** que a vizinha, e nao na direcao dela.

A diferenca e a cicatriz do degrau 03. Ir na direcao da vizinha aproximaria o
rebanho de graca, e a coesao deixaria de ser comprada com DISTANCIA pelo jogador —
seria a terceira regra dos boids entrando pela porta dos fundos, no ultimo degrau
da serie. Ir no mesmo sentido **mantem** a distancia entre as duas, e so aparece no
susto.

Ha teste com a vizinha a leste disparando para o norte: ela vai para o norte, e a
componente leste tem de ser zero.

## A regra do SALTO UNICO, e por que ela e a razao do desenho

Quem dispara por contagio **nao contagia mais ninguem**. E o que o campo `bolting`
guarda: ele e preenchido so por quem viu a ameaca com os proprios olhos, e sai
vazio no `Startled`.

Sem isso, duas ovelhas se assustam uma a outra **para sempre**: A corre porque B
corre, B corre porque A corre, e nao ha ameaca nenhuma no campo. O panico vira um
estado absorvente e o rebanho nunca mais pasta.

Ha teste no nivel do jogo para exatamente isso: uma ovelha comeca disparando do
nada, num pasto sem cao nem lobo, e em dois segundos ninguem mais esta alarmado.

E o que ela publica e a **intencao**, e nao o passo que sobrou depois de desviar
de um tronco — as vizinhas se contagiam do medo dela, e nao da arvore que estava
no caminho.

## O alcance do susto e menor que a vista

`kStartleReach = 55`, contra `kSheepSight = 140`. Uma ovelha correndo do outro
lado do pasto e uma coisa que ela VE, e nao uma coisa que a tira do lugar — se
fossem iguais, um susto atravessaria o campo e o rebanho viraria um interruptor.

E o `alertness` vale para os dois alcances. Uma ovelha arisca dispara antes E se
contagia de mais longe: e a mesma caracteristica, entao nao virou dois numeros.

## Um defeito que o compilador aceitou calado

O `heading` nasceu **no meio** da `Seen`, entre `role` e `rank`. A inicializacao
posicional aceitou sem uma palavra:

```cpp
Seen{position, radius, Role::Threat, kWolfRank}
//                                   ^ virou heading{1, 0}, e o posto ficou ZERO
```

**O degrau 05g inteiro parou de funcionar** — o lobo deixou de ter prioridade
sobre o cao — e nada no build acusou. Dois testes caíram e apontaram para o lugar
certo; sem eles, seria um jogo em que o medo perdeu o posto e ninguem saberia por
que.

O campo foi para o fim da struct, e a `Seen` ganhou a nota: **campo novo entra no
FIM**. Vale para qualquer agregado que alguem inicializa por posicao.

## Criterios de Aceite

- [x] `Behaviour::Startled` existe e tem implementacao.
- [x] Ela corre no MESMO SENTIDO da vizinha, e nao na direcao dela.
- [x] Salto unico: quem dispara por contagio nao publica `bolting`.
- [x] O panico morre sozinho num pasto sem ameaca (teste no nivel do jogo).
- [x] Ver ganha de ouvir falar: com ameaca no alcance, a vizinha nao entorta nada.
- [x] O alcance do susto e menor que a vista, e o `alertness` vale para os dois.
- [x] O campo novo foi para o fim da `Seen`, com a nota que explica por que.
- [x] Suite verde (146).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** aproxime-se de UMA ovelha do rebanho — as vizinhas
      dela devem sair junto, na mesma direcao, e o rebanho deve **voltar a
      pastar** depois que voce se afastar. Se o susto ficar preso, e bug.
