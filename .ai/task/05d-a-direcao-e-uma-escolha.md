# 05d - A direcao e uma escolha, e nao o residuo de um empurrao

- **Status:** done
- **Prioridade:** alta - pedido do dono, e ele achou o defeito.
- **Categoria:** Dominio
- **Depende de:** task 05c (o cerebro).

## Quem viu

O dono, olhando o `Pasture` depois do 05c:

> "não faria sentido ele estar dentro do SheepBrain?? isso nao deveria ser
> decisao da ovelha para onde correr quando estiver perto do cachorro???"

E estava certo. O cerebro escolhia "para longe do cao", e depois disso o passo 5
a expulsava da arvore em que ela tinha acabado de entrar e o passo 7 a grampeava
na cerca. **A direcao que acontecia quase nunca era a que saia do cerebro.**

O caso que prova: ovelha encurralada na cerca, cao chegando. Ela decidia "para
longe do cao" — contra a madeira —, andava para dentro dela, e o `clamp` a
devolvia. Ficava ali tremendo ate o cao passar. Uma ovelha de verdade corre
**rente** a cerca, e essa decisao nao era tomada por ninguem: era o residuo de um
grampeamento.

E ha um argumento mais forte que o realismo, que tambem e do dono: ate aqui **a
regra de prioridade estava escrita como ORDEM DOS PASSOS do `Pasture`** — a
arvore ganhava da fuga porque vinha depois. Isso e uma regra de arbitragem, num
outro arquivo, numa forma em que ninguem a reconhece como regra.

## A linha, e ela nao leva tudo para dentro do cerebro

Nem tudo o que o `Pasture` faz e decisao:

| | e decisao dela? |
|---|---|
| cerca, arvores, pedras | **sim** — ela ve, e devia escolher sabendo |
| sobreposicao com outra ovelha | **nao** |

Duas ovelhas no mesmo lugar e a correcao de um estado ja invalido, em que cada
uma cede metade. Nao e escolha de nenhuma das duas, e continua no `Pasture`. Se
isso entrasse no cerebro, ele passaria a escrever em OUTRA ovelha e deixaria de
ser por-ovelha e testavel sozinho. E por essa porta que se entra na sopa de boids.

> **O cerebro decide a INTENCAO; o mundo resolve a SOBREPOSICAO.**

## Como ela decide

Simula o passo. Se ele terminar dentro de uma superficie, remove a componente que
entra nela e **normaliza de volta a velocidade cheia**. Deslizar nao e fugir
devagar — se a velocidade caisse junto, a resposta a presenca passaria a depender
do angulo com a cerca, e a promessa do degrau 02 (dentro do alcance, exatamente
70) so valeria no meio do campo.

**O desempate.** Correndo exatamente perpendicular a cerca nao sobra componente
nenhuma, e ela travaria de cara na madeira — justamente o caso que o jogador
provoca de proposito. Ai a decisao ja nao e "para onde" e sim **para que LADO**, e
quem escolhe e a deriva dela: esta congelada durante a fuga (logo a escolha nao
muda de quadro em quadro, sem tremida) e e diferente de ovelha para ovelha (logo
duas prensadas lado a lado escapam para lados opostos, **sem sorteio nenhum**).

Numa QUINA as duas superficies fecham os dois lados: ela para, mas continua
`Fleeing`. O estado importa sem movimento — e o que o som e a arte leem.

O `contact()` responde pelas arvores, e este e o **terceiro uso dele no jogo com
politica diferente**: aqui ninguem e movido, ele so diz de que lado a saida esta.
Isso reforca a promocao do degrau 10.

## O rearranjo que veio da segunda pergunta do dono

> "onde mora essa decisão da cerca e da arvore ela fica dentro do SheepBrain?"

Moravam em lugares **diferentes**: a arvore chegava pela `Perception`, e a cerca
estava soldada dentro do cerebro, que estendia a mao e lia o `Field.h` sozinho.

A justificativa escrita para isso era: *"e a mesma para todo mundo; um campo que
sempre teria o mesmo valor nao e informacao, e cerimonia."* **Ela caiu na primeira
pergunta que alguem fez.** No instante em que "ela desvia da cerca e da arvore, ou
so da cerca?" pode ter duas respostas, a cerca deixou de ser um valor sempre igual
e virou POLITICA — e politica soldada no cerebro nao da para ver nem para mudar de
onde o jogo e montado.

Havia um sintoma antes disso, e ele foi ignorado: a `Perception` declarava *"o que
nao esta aqui, ela nao sabe"*, e a cerca era uma coisa que ela sabia sem estar la.
**O arquivo violava o contrato que ele mesmo declara.**

Agora a cerca e um `Fence` que chega pela percepcao, e o corte ficou:

| | |
|---|---|
| `SheepBrain` | *como* reagir a uma superficie — mecanismo, sem vocabulario |
| `Pasture` | *quais* superficies ela enxerga — politica, onde o jogo e montado |

Duas coisas so foram possiveis depois disso: escrever um teste com a MESMA ovelha
decidindo diferente por enxergar ou nao a cerca, e ter os testes de ameaca de fato
ISOLADOS — antes todo teste do rebanho tinha de ser armado no meio do campo para
nao esbarrar numa cerca que estava sempre ligada.

## A decisao que NAO e minha, e por que ela esta aberta

Ligar as arvores fez **dois testes do `PastureTest` cairem**, e eles nao sao
testes desatualizados: guardam uma decisao do ecossistema inteiro.

> O ecossistema vetou pathfinding com contra-evidencia (zelda e delve recusaram
> por escrito, no proprio codigo), e este jogo e o TERCEIRO caso a confirmar o
> veto — *encalhar e o problema do JOGADOR, e nao da IA*.

Eu avisei o dono sobre a cerca antes de comecar. **Nao avisei sobre isto**, porque
so apareceu quando a suite ficou vermelha.

**A cerca esta resolvida a favor do 05d**, e o `Field.h` foi corrigido junto:
prensar o rebanho continua funcionando (ninguem sai do pasto), o rebanho so escorre
ao longo da cerca em vez de se amontoar num ponto — que e como se move um rebanho
rente a uma cerca de verdade. Quem quiser parar uma ovelha de vez usa a QUINA. A
frase antiga nao foi contradita, foi refinada.

**A arvore esta DESLIGADA por padrao**, respeitando o veto ate o dono decidir o
contrario. A distincao que sustenta essa escolha: a cerca SEGURA e nao tem outro
lado — sair rente e o unico movimento que sobra; a arvore tem outro lado, e ir
para la e escolher uma ROTA, por menor que seja.

Liga-la e uma linha no `Pasture`, e a suite **diz qual dos dois jogos voce
construiu**: com ela ligada, os dois testes caem de proposito.

## Criterios de Aceite

- [x] A ovelha ve a cerca antes de correr e sai rente, na velocidade cheia.
- [x] Numa quina ela para, e continua ALARMADA.
- [x] O desempate nao treme e nao sorteia; duas prensadas escapam para lados opostos.
- [x] Com o caminho livre, a decisao e identica a de antes do degrau.
- [x] A cerca virou DADO: da para montar uma cena sem ela.
- [x] O cerebro nao inclui mais o `Field.h` para ler politica.
- [x] O `graze()` morreu; o pasto aplica duas linhas, sem ramo.
- [x] Suite verde (113).
- [x] Dois executaveis construidos para o dono comparar.
- [x] **Decisao do dono:** SIM — e a task 05e a resolveu ESTRUTURALMENTE,
      com `Solid` na percepcao, em vez de por uma linha ligada a mao.
- [x] **Validar jogando.**
