# 05f-b - O lobo olha por onde anda

- **Status:** done
- **Prioridade:** alta - fecha a divida declarada no 05f.
- **Categoria:** Dominio
- **Depende de:** task 05f.

## O dono perguntou, e a medicao respondeu

> "o `nudgeOut` (…) tem acao decisiva sobre o comportamento da ovelha e do lobo.
> Isso nao deveria estar dentro do Brain? Esse ponto e sobre escorregar no
> objeto?"

Era sobre escorregar, e a resposta era **diferente para cada bicho**. Contando os
disparos em 1800 passos de uma cena apertada (7 ovelhas, 4 obstaculos, 2 lobos,
cao empurrando):

| correcao | disparos |
|---|---|
| ovelha x solido | **0** |
| ovelha x ovelha | 359 |
| lobo x solido | **118** |

A ovelha ja estava certa: o cerebro dela evita tao bem que a correcao **nunca**
precisa acontecer — ela ja era a rede de seguranca que nao dispara. Os 359 entre
ovelhas sao sobreposicao de verdade, e nao decisao (isso muda no 05h, quando
`Kin` entrar).

Os 118 do lobo eram o dono estando certo: **o empurrao dirigia o lobo**, e ele
estava exatamente onde a ovelha estava antes do 05d.

## O que mudou

`Solid` (e a cerca) entraram na percepcao dele, e o evitar saiu do namespace
anonimo do `SheepBrain` para um `Avoidance.h` compartilhado — e mecanismo, e
agora tem dois leitores.

O lobo ganhou os atributos que faltavam para a simetria: `attempts` (o orcamento
que faz o desvio terminar) e `bias` (o angulo que desempata para que lado
contornar). O `stalking()` sorteia o `bias` pelo indice, deterministicamente —
irmao do `grazing()`, e pelo mesmo motivo pratico: **dois lobos com o mesmo
desempate contornam sempre pelo mesmo lado, e a matilha vira fila**.

## Um defeito que dois testes vermelhos revelaram

O `viable()` bloqueava por **encostar**, e nao por o movimento **entrar**.

Contornando um tronco, o passo seguinte continua encostado nele. A versao
anterior tratava isso como bloqueio, gastava o orcamento inteiro deslizando
contra uma superficie da qual ja estava saindo, e devolvia "nao anda" — o lobo
travava de frente para a arvore.

> **O que bloqueia nao e o contato: e o contato COM a direcao entrando nele.**

O defeito era **latente na ovelha desde o 05d** e nunca apareceu: os passos dela
sao menores e ela desvia mais cedo, entao nunca chegava a raspar por tantos
quadros seguidos. Foi o lobo — mais rapido, mais gordo — que o tirou do esconderijo.

## A SEGUNDA afirmacao falsa do mesmo tipo

O `PastureTest` tinha um `ATreeStopsAWolfToo` afirmando ser **o QUARTO caso do
veto ao pathfinding**: *"um lobo pode ser enganado por uma arvore, o que e uma
tatica e nao um defeito"*.

Falso, e pelo mesmo motivo do teste da ovelha no 05e: lobo, arvore e ovelha
estavam todos em `y = 200`. Medido, com o codigo antigo:

| desalinhamento | onde o lobo parou | a ovelha |
|---|---|---|
| 0,0 (exato) | x=471, encalhado | **VIVA** |
| 0,5 | x=1039, passou | **morta** |
| 3,0 | x=1096 | **morta** |

**Enganar um lobo com uma arvore nunca funcionou no jogo.** Funcionava numa
configuracao de medida nula que ninguem alcanca jogando.

Somando com o 05e: este repo oferecia **duas** evidencias para o veto ao
pathfinding, e as duas eram artefatos de cenario. O veto continua de pe — sair
rente e reacao local e sem memoria, e ninguem aqui planeja rota —, mas **o Fold
nao e prova dele, nem como terceiro nem como quarto caso**.

## E um teste meu que nao fez o trabalho

O 05f deixou um `ItDoesNotSeeSOLIDS_AndThatIsTheDEBTOfThisStep`, escrito para
**cair no dia em que alguem desse olhos ao lobo** e obrigar a decisao. Esse dia
chegou neste degrau, e ele passou verde: a percepcao que ele montava so tinha
presas, entao nunca houve um solido para o lobo ignorar.

> **Um teste que descreve uma divida precisa CONTER a divida.**

Terceira forma do mesmo erro neste jogo, junto com *"verde depois de acrescentar
nao e verde por causa do que se acrescentou"* (05b) e *"um teste montado no eixo
de simetria testa a simetria"* (05e). Nos tres, o cenario nao continha o que a
afirmacao dizia medir.

## O aperto, e as guardas que morreram com ele

O dono perguntou se os `nudgeOut` podiam sair. A primeira resposta foi **nao**, e
ela estava certa por um motivo constrangedor: o conserto do "encostar != entrar"
tinha acabado de tornar legal terminar o passo TOCANDO a superficie — e tocar e
sobrepor um pouco. Medido logo depois:

| correcao | antes do 05f-b | depois do conserto |
|---|---|---|
| ovelha x solido | 0 | **131** |
| lobo x solido | 118 | 66 |

Ou seja: consertar o lobo travando transformou uma rede adormecida em peca de
trabalho, sem ninguem pedir. **Uma correcao externa completando a decisao** — o
arranjo que o 05d passou inteiro desfazendo.

O aperto sao duas linhas de criterio, e as duas importam:

**Bloquear e PIORAR, e nao tocar.** Um passo que termina encostado, mas menos
enfiado do que se estava, e bom — e um que sai de dentro tambem. Com o contato
como criterio, quem nascesse dentro de um tronco nunca sairia.

**A normal e medida em `from`, e nao em `landing`.** E o que faz o deslize afastar:

> De um ponto a distancia `d >= r` do centro, um passo de tamanho `s`
> perpendicular ao raio termina a `sqrt(d² + s²)`, **sempre maior que `d`**.

Medindo a normal no destino, o tangente era perpendicular ao raio errado e o passo
terminava dentro por uma fracao — que era exatamente o que obrigava a correcao
externa a existir.

Depois disso, em 3600 passos de uma cena apertada: **ovelha x solido = 0, lobo x
solido = 0, ovelha x cerca = 0, lobo x cerca = 0.**

E ai deu para separar o que e guarda do que e cadaver:

| | destino | por que |
|---|---|---|
| lobo x solido, lobo x cerca, lobo x lobo | **apagadas** | nada mais no passo move o lobo — nao eram rede de nada |
| ovelha x solido, ovelha x cerca | **ficam** | a SEPARACAO ainda a move sem ela ter escolhido, e pode empurra-la para dentro de um tronco |
| cao x tudo | **ficam** | o cao nao tem cerebro: quem o dirige e o jogador |

As da ovelha mudaram de dono, e o comentario diz isso: elas nao consertam mais a
decisao dela — consertam a separacao. **Morrem no 05h**, junto com a separacao,
quando `Kin` entrar e ela passar a evitar a vizinha.

Com as linhas do lobo, morreram tambem `kWolfYieldsToSolid` e `kWolfYieldsToWolf`:
constante sem leitor e a antecipacao que a casa cobra das libs. A decisao que o
zero guardava — *dois lobos se atravessam* — mudou de endereco e virou a **ausencia
de outro lobo na percepcao dele**, que e onde ela pertence.

No lugar das guardas entrou o invariante que elas garantiam, dito direto:
`NOBODYEverEndsAStepInsideAnything`, 2400 passos numa cena apertada. Se o evitar
tiver um buraco, e ele que aponta — e nao um empurrao mudo consertando por baixo.

## Criterios de Aceite

- [x] `Avoidance.h/.cpp` compartilhado; o evitar deixou de ser privado da ovelha.
- [x] O lobo percebe `Solid` e a cerca, e desvia por decisao.
- [x] `attempts` e `bias` no lobo; `stalking()` sorteia o desempate.
- [x] O defeito do "encostar != entrar" corrigido, com teste.
- [x] A afirmacao falsa do quarto caso reescrita, com a medicao transcrita.
- [x] O teste que nao fez o trabalho substituido pelo que de fato afirma.
- [x] O evitar ficou ESTRITO: ninguem termina um passo dentro de nada.
- [x] As guardas do lobo apagadas; as da ovelha ficam, e o comentario diz por que.
- [x] `kWolfYieldsToSolid` e `kWolfYieldsToWolf` apagadas com seus leitores.
- [x] O invariante entrou como teste, em 2400 passos.
- [x] Suite verde (128).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** os lobos contornam arvores e pedras em vez de raspar
      nelas; dois lobos nao contornam a mesma arvore pelo mesmo lado; nenhum lobo
      trava de frente para um tronco; e **ninguem mais raspa a casca** — o
      contorno passa a deixar um fio de folga, que e a mudanca visivel do aperto.
