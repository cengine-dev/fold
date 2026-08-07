# 05g - O medo tem posto

- **Status:** done
- **Prioridade:** alta - conserta um defeito medido.
- **Categoria:** Dominio
- **Depende de:** task 05e (o vocabulario).

## O defeito, medido antes de virar regra

| cenario | quanto a ovelha vive |
|---|---|
| lobo se aproximando, cao longe | 3,05 s |
| lobo se aproximando, cao do outro lado | **0,52 s** |

**Seis vezes menos — e quem a matava era a ferramenta do jogador.** Os dois medos
entravam como vetores unitarios de peso igual, se cancelavam, e ela congelava
entre os dois. Parar ali e morrer, e nao havia nada na tela que explicasse.

Depois deste degrau os dois cenarios dao **3,05 s**: o cao deixou de ser cumplice.

## Posto, e nao peso

A saida obvia seria dar peso ao lobo e somar tudo. Este jogo recusa pesos desde o
degrau 02, e a razao continua valendo: peso vira calibragem, e calibragem e o que
torna o rebanho imprevisivel.

A arbitragem e a mesma do resto do cerebro — **por ordem**:

> So a ameaca de maior posto e ouvida. As de posto menor nem entram na conta.

Sao duas passadas sobre a mesma lista: uma acha o posto mais alto entre quem
assusta, a outra soma so esses. Nao ha nada para ajustar, e o jogador consegue
dizer de quem a ovelha esta fugindo olhando a tela.

`Seen` ganhou `rank`; os valores moram com quem os tem (`kDogRank = 0` na
`Dog.h`, `kWolfRank = 1` na `Wolf.h`), e o cerebro continua sem saber o que e um
lobo.

**Entre iguais nada mudou.** Dois lobos continuam somando — e continuam se
cancelando quando estao em lados opostos, que e a resposta certa: nao ha para onde
correr. O posto so decide entre DIFERENTES.

## A armadilha que quase entrou

Se o posto fosse consultado **antes** do alcance, um lobo do outro lado do mapa
calaria o cao — e o rebanho viraria pedra na frente do jogador, sem nada
explicar. E a mesma familia do *portao novo na frente do portao antigo* do 05e.

O alcance vem primeiro; o posto so arbitra entre quem **ja** assusta. Ha teste so
para isso.

## A consequencia de jogo, tambem medida

Cinco ovelhas, cao empurrando por 5 segundos:

| | quanto a primeira andou | vivas |
|---|---|---|
| sem lobo por perto | **+91,6** | 5 |
| lobo a frente do rebanho | **-71,8** | 4 |

Com um lobo no alcance dela, **o cao para de conseguir pastorear aquela ovelha** —
ela foge do lobo, o que muitas vezes significa vir para cima do jogador.

Nao e efeito colateral: e a regra fazendo o que diz. E ela muda a prioridade do
jogo — espantar o lobo primeiro deixa de ser boa ideia e passa a ser a unica, e a
distracao pelo cao (o `kWolfDistraction`, do degrau 05) vira a ferramenta central
em vez de um truque.

**E o item que mais precisa de validacao jogando desta serie inteira**, porque nao
e estrutura: e sensacao.

## Uma nota de metodo, pela terceira vez

A suite ficou verde assim que a regra entrou, e **isso nao provava nada**: os
testes de pinca montam `Seen` a mao, sem posto — todos empatados em zero. Eles
mediam o caso do empate, que nao mudou.

> Terceira aparicao do mesmo erro neste jogo. O cenario precisa CONTER o que a
> afirmacao mede.

Os testes novos usam ajudantes (`dogAt`, `wolfAt`) que trazem o posto junto, e sao
eles que de fato cobram a regra.

## Criterios de Aceite

- [x] `Seen::rank`, com os valores morando com quem os tem.
- [x] A arbitragem e por ordem: o posto menor nao entra na conta, nem com peso.
- [x] O alcance e consultado ANTES do posto (ha teste).
- [x] Entre iguais, o comportamento do 05c esta intacto.
- [x] O 0,52 s virou 3,05 s, e ha teste no nivel do jogo.
- [x] Os testes contem o posto, e nao so a regra.
- [x] Suite verde (134).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** uma ovelha entre voce e um lobo nao trava mais; e o
      rebanho **vem para cima de voce** quando ha lobo do outro lado — se isso
      ficar frustrante em vez de tenso, o numero a revisar e o alcance do lobo
      (`kWolfMenace`), e nao o posto.
