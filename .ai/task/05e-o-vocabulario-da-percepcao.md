# 05e - O vocabulario da percepcao

- **Status:** in progress
- **Prioridade:** alta - correcao de rota, decidida pelo dono.
- **Categoria:** Dominio
- **Depende de:** task 05d.

## A correcao de rota, e o que a justificou

O dono reformulou a intencao depois de olhar o `Pasture`: cada bicho vivo tem um
cerebro, o cerebro recebe **o que ele enxerga**, e cada coisa percebida gera uma
decisao — ainda que a decisao seja nao fazer nada. O `Pasture` para de decidir e
fica so com o que so ele pode fazer.

A justificativa mais forte apareceu **medindo**, e nao no papel. Uma ovelha com um
lobo se aproximando:

| cenario | quanto ela vive |
|---|---|
| lobo chegando, cao longe | **3,05 s** |
| lobo chegando, cao do outro lado | **0,52 s** |

Seis vezes mais rapido — e quem a mata e o CAO, a ferramenta do jogador. As duas
ameacas entram como vetores unitarios de peso igual, se cancelam, e ela congela
entre elas. Congelar ali e morrer, e nao ha nada na tela que explique por que.

O conserto e o degrau 05g. Este degrau constroi o vocabulario que o torna
possivel.

## Papel, e nao especie

```cpp
enum class Role { Threat, Solid };
struct Seen { Vec2 position; float radius; Role role; };
```

O cerebro **nunca sabe o que e um lobo**. Ele sabe que ali ha uma ameaca. Quem
traduz especie -> papel e o filtro de percepcao, e ele e diferente por bicho: a
mesma ovelha sera `Kin` para outra ovelha e alvo para o lobo.

Sem isso, cada bicho novo vira um `case` novo dentro de TODO cerebro. Com isso, o
cerebro tem um punhado de papeis estaveis e a lista de especies cresce do lado de
fora. E o corte de sempre: mecanismo sem vocabulario do jogo, politica com quem a
tem.

`Kin` **nao entrou**, e o dono concordou: ele chega no 05h junto com o
comportamento que o le.

## Quem sabe o que

| | |
|---|---|
| `World` | a lista crua do que existe, sem dono e sem opiniao |
| `SheepSight` | o que ESTA ovelha enxerga, ja com os papeis — usa os atributos dela |
| `SheepBrain` | o que fazer com o que chegou |
| `Pasture` | a ORDEM, e nada mais |

O `Pasture` nao sabe o que um lobo significa para uma ovelha. Ele monta o mundo,
chama o filtro dela, chama o cerebro dela e aplica. Uma linha do passo 4 resume o
que mudou: a percepcao deixou de ser montada por ele.

## Os dois atributos novos, e por que sao atributos

**`sight`** — ate onde ela enxerga. E caracteristica, e varia entre ovelhas.

**`attempts`** — quantas alternativas ela considera antes de desistir. Este e o
ponto em que este arquivo **discordou do plano do dono e a discordancia ficou de
pe**: o plano dizia *"o laco termina com regras inteligentes dentro da propria
ovelha"*, e regra inteligente nao e condicao de parada. Um laco sem limite dentro
de um passo de 60fps trava o quadro, e a **quina da cerca e o caso real**: ali nao
existe movimento valido, e nenhuma regra encontra um.

A sintese manteve a intencao dele: o orcamento e ATRIBUTO dela — *"quanta
insistencia esta ovelha tem"* —, e assim a terminacao e estrutural em vez de ser
esperanca de quem escreveu a regra.

## Um portao novo na frente de um portao antigo

A vista criou um segundo filtro onde havia um: antes, uma ameaca contava por estar
dentro do ALCANCE dela; agora precisa, antes, estar dentro da VISTA. **Se a vista
fosse menor que o maior alcance, o lobo entraria no alcance dele sem nunca entrar
no campo de visao dela** — e ela nao fugiria, sem nada acusar o erro.

E a forma classica de anular uma regra sem tocar nela. Ha teste so para a
desigualdade `kSheepSight > kWolfMenace`.

Duas outras escolhas do filtro que a suite cobra:

- a vista mede de **borda a borda**, e nao de centro a centro: senao o que ela
  enxerga dependeria do tamanho da coisa vista;
- **vista e temperamento sao portoes diferentes**: ela enxerga o cao muito antes
  de se importar com ele. Fundir os dois faria "mansa" significar "cega".

## A arvore, que estava em aberto, foi resolvida ESTRUTURALMENTE

Com `Solid` na percepcao, ela enxerga a arvore e desvia por decisao. O que era uma
linha comentada no `Pasture` virou consequencia do desenho, e o executavel de
comparacao deixou de fazer sentido.

## A afirmacao que este jogo sustentou por tres degraus, e era falsa

O `PastureTest` tinha um teste chamado `ASheepCorneredAgainstATreeStopsRunning`
afirmando que a ovelha empurra a arvore com o nariz e fica — e que **este jogo era
o TERCEIRO caso a confirmar o veto do ecossistema ao pathfinding**.

Ele passava. E passava porque o cao, a ovelha e a arvore estavam todos em
`y = 200`: exatamente o eixo de simetria, a unica configuracao em que a componente
tangencial da fuga e zero. Medido, com a percepcao da arvore ainda DESLIGADA:

| desalinhamento | onde ela parou | andou depois |
|---|---|---|
| 0,0 (exato) | x=274, antes da arvore | **0,00** |
| 0,5 | x=307, **passou** dela | 70,00 |
| 2,0 | x=283 | 70,00 |
| 6,0 | x=277 | 70,00 |

> **Um teste montado no eixo de simetria testa a simetria.**

Mesma familia do "um teste montado na borda testa a borda", do degrau 04. **A
ovelha sempre contornou**, desde o degrau 03 — o desvio vinha do `pushOut`, que
tirava a penetracao pela normal e deixava a tangencial passar.

O veto ao pathfinding **continua de pe**: ninguem aqui planeja rota, e sair rente
a uma superficie e reacao local e sem memoria. O que era falso era este jogo ser
prova dele. Os dois testes foram reescritos para o que e verdade, com a medicao
transcrita — e o registro do ecossistema precisa perder o Fold da conta.

Uma diferenca medida entre evitar e ser expulso: o arco agora e **mais largo**
(ela sobe ate `y = 260` contra raspar o tronco), porque ela nunca chega perto o
bastante para raspar.

## Criterios de Aceite

- [x] `Role`/`Seen`/`World`/`Perception` existem, e o cerebro nao tem vocabulario do jogo.
- [x] O filtro mora com a ovelha e usa os atributos dela.
- [x] `sight` e `attempts` sao atributos; o laco termina por orcamento.
- [x] Teste para o piso da vista (`kSheepSight > kWolfMenace`).
- [x] O `Pasture` nao sabe traduzir especie em papel.
- [x] A arvore entrou na percepcao; a decisao em aberto fechou.
- [x] Os dois testes falsos reescritos, com a medicao registrada.
- [x] `Kin` NAO entrou.
- [x] Suite verde (123).
- [x] Build MSBuild verde (Release|x64).
- [ ] **Validar jogando:** o rebanho responde igual ao de sempre, e nenhuma ovelha
      trava contra tronco, pedra ou cerca.
