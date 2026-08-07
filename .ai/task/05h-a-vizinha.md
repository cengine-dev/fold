# 05h - A vizinha

- **Status:** done
- **Prioridade:** alta - fecha a correcao de rota no dominio da ovelha.
- **Categoria:** Dominio
- **Depende de:** task 05g.

## O degrau foi PARTIDO em dois

O plano dizia *"`Kin`: contagio de susto e espacamento"*. Sao duas coisas de
naturezas diferentes:

- **espacamento** nao e comportamento novo — e a vizinha entrando na percepcao e
  o desvio que ja existe fazendo o resto. Contido, e mata a separacao;
- **contagio de susto** e um comportamento de verdade: pede estado novo na ovelha
  e uma regra de propagacao que nao vire realimentacao sem fim.

Este arquivo entrega o primeiro. O contagio virou o **05i**, e a razao e a de
sempre: um degrau isola UMA pergunta que se valida jogando sozinha.

## O que morreu

```
5. E se acomodam: primeiro entre si, depois fora das arvores.
```

A passada inteira. Com a vizinha na percepcao, a ovelha **desvia** dela em vez de
ser acomodada depois — e a separacao era a ultima coisa no passo que movia uma
ovelha sem ela ter escolhido.

E a correcao contra as arvores foi junto, porque so existia para consertar a
separacao (duas se acomodando podiam empurrar uma para dentro de um tronco). Sem
uma, a outra nao tem o que fazer.

Com elas, morreram `kSheepYieldsToSheep` e `kSheepYieldsToSolid`: constante sem
leitor e a antecipacao que a casa cobra das libs. A frase que o `0.5` guardava —
*duas ovelhas sao iguais, nenhuma tem prioridade* — continua verdadeira e mudou de
forma: **cada uma desvia da outra, o que e simetrico por construcao em vez de por
um numero**.

O `Separation.h` sobreviveu com um chamador so: o cao. E ele fica para sempre —
nao tem cerebro, e quem o dirige e o jogador. Nao da para pedir ao jogador que
evite a arvore antes de encostar nela.

## O que o `Pasture::step()` virou

| passada | o que faz |
|---|---|
| 1-3 | o cao anda, e e segurado pelas ovelhas e pelos solidos |
| 4 | **cada ovelha decide** |
| 5 | *(nao existe mais)* |
| 6 | os lobos decidem, e mordem |
| 7 | a cerca segura o cao |

Decisao de um lado, consequencia do outro, e nada no meio.

## A pergunta que ficou de verdade respondida

O dono perguntou, dois degraus atras, por que o `nudgeOut` da ovelha ainda vivia.
A resposta foi *"a separacao pode empurra-la para dentro de uma arvore"* —
**plausivel, e nao medida**: o contador dava zero. Agora nao ha separacao, entao
nao ha o que consertar, e a linha caiu sem precisar da hipotese.

Sobrou uma segunda hipotese minha, e essa foi medida e **refutada**: eu ia
argumentar que evitar impede ENTRAR mas nao sabe SAIR, e por isso quem nascesse
sobreposta ficaria travada. Tres ovelhas quase no mesmo ponto:

| passos | par mais proximo |
|---|---|
| 0 | 3,16 |
| 60 | 10,25 |
| 300 | **39,05** |

A deriva do pasto desfaz o no sozinha, porque afastar-se sempre e permitido (o
criterio e piorar, e nao tocar). Virou teste, porque o degrau 06 recoloca o
rebanho a cada fase.

O que fica registrado e o **transiente**: cerca de dois segundos embaralhadas
antes de se soltarem. Se um dia incomodar, o conserto e a COLOCACAO — e nao um
empurrao de volta no passo.

## `Kin` e evitada, e nao temida

A distincao que o papel guarda, e ela e a cicatriz do degrau 03. Se a vizinha
chegasse como `Threat`, o rebanho se espalharia sozinho e o achado iria junto:

> A coesao nao e de graca: ela e comprada com DISTANCIA, **pelo jogador**.

Ha teste: sem ameaca nenhuma, uma vizinha encostada nao tira a ovelha do pasto.

## Criterios de Aceite

- [x] `Role::Kin`; a vizinha viva entra na percepcao, a morta nao, e ela nao se ve.
- [x] `Kin` bloqueia junto com `Solid`, e nao assusta.
- [x] A passada 5 do `Pasture` nao existe mais.
- [x] `kSheepYieldsToSheep` e `kSheepYieldsToSolid` apagadas com seus leitores.
- [x] O invariante cobre ovelha x ovelha, e nao so ovelha x solido.
- [x] Nascer sobreposta se desfaz sozinho, com teste.
- [x] Suite verde (139).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** o rebanho nao se atravessa e nao trava; e o que mudou
      de SENSACAO — antes um grupo comprimido se empurrava para fora, agora ele
      simplesmente nao se comprime. Se ficar duro demais, o numero a olhar e o
      `kSheepRadius`.
