# 05b - A ovelha que pasta

- **Status:** done
- **Prioridade:** media - pedido do dono, fora do plano original.
- **Categoria:** Dominio
- **Depende de:** task 05 (o lobo).

## Contexto

O dono perguntou se movimento ocioso das ovelhas estava mapeado. **Nao estava** —
e o degrau 02 tinha decidido a coisa vizinha (a ovelha nao tem inercia), o que
nao e a mesma pergunta.

A recomendacao daqui foi **nao** fazer no dominio, e resolver na arte com um
clipe de pastar no degrau 11. **O dono decidiu o contrario**, e este arquivo
registra a decisao dele e a disciplina com que ela foi construida.

## A objecao, e por que ela foi levantada

O jogo prometeu, no degrau 02, que **o alcance e uma LINHA DURA**: de um lado
nada acontece, do outro a ovelha vai embora a exatamente 70. E a fronteira-titulo
diz que **a sua posicao e a unica causa**.

Uma ovelha que se move sozinha e uma ovelha cuja posicao nao e culpa do jogador —
e isso arranha as duas coisas de uma vez. Somado a isso, "quao rapido, com que
frequencia, por quanto tempo" sao os **pesos dos boids em miniatura**, que o plano
nomeou como a forma que erra.

## A regra que torna a decisao segura

Ela e uma linha, e mora no `Pasture::step()`:

> **A ovelha so pasta quando NAO fugiu neste passo.**

O `flee()` passou a devolver se realmente moveu, e o pasto so chama `graze()`
quando nenhuma fuga aconteceu — nem do cao, nem de lobo nenhum.

> **Nota da task 05c:** a regra sobreviveu, o `flee()` nao. O cerebro absorveu a
> fuga, e "so pasta quando nao fugiu" virou um `switch` sobre o comportamento
> escolhido — *um* comportamento, *um* deslocamento. A promessa continua a mesma;
> agora ela e verdade por construcao, e nao por cuidado do chamador.

Com isso, **dentro do alcance a ovelha faz exatamente o que fazia antes deste
degrau**. A promessa do degrau 02 fica intacta: a linha continua dura, e a
resposta a presenca continua sendo 70 e nada mais. A deriva vive so no silencio.

Ha teste para isso, e ele e o mais importante do arquivo: com o cao parado dentro
do alcance, a ovelha anda **exatamente** `kSheepFleeSpeed * kStep`, e nem um pingo
a mais.

## Duas escolhas que evitam as armadilhas conhecidas

**A direcao GIRA, e nao e fixa.** Uma direcao fixa levaria toda ovelha ate a cerca
e a deixaria la — o pasto viraria uma moldura de ovelhas. Girando, cada uma traca
um arco largo e **volta**: em quatro minutos ela nao esta a quatro minutos de
distancia, esta no proprio circulo. Ha teste que roda 240 segundos e cobra que ela
nunca se afaste mais de 300 unidades (contra as 1680 que andaria em linha reta).

**A deriva NAO converge para o rebanho.** A tentacao obvia — derivar em direcao ao
centro do grupo — seria a terceira regra dos boids entrando pela porta dos fundos,
e desfaria o achado do degrau 02: *a coesao e comprada com DISTANCIA, pelo
jogador*. Cada ovelha deriva pela propria conta, e o rebanho se abre com o tempo.

**E o giro alterna de sinal entre vizinhas na lista.** Se todas curvassem para o
mesmo lado, a deriva viraria uma **correnteza** — o rebanho inteiro migrando junto
para um canto.

## Sem gerador nenhum

O "sorteio" da deriva e uma conta sobre o indice (razao aurea para a fase, ciclo
de cinco para o giro). Um passo com RNG dentro tornaria *"a mesma situacao da o
mesmo resultado"* uma frase falsa — e essa e a disciplina que o passo fixo do
degrau 02 ja tinha pago.

## O que isso acrescenta ao jogo

O rebanho deixa de ser estacionavel: **o que voce arrumou se desarruma sozinho**,
devagar. E uma segunda pressao sobre o tempo, mais fraca e mais lenta que o lobo,
e ela empurra na mesma direcao — nao da para largar o rebanho e resolver outra
coisa com calma.

## Uma nota de metodo

A suite ficou verde (83) assim que a deriva entrou, e **isso nao provava nada**:
os testes existentes constroem `Sheep{{x,y}}`, que nasce com `wanderTurn` zero.
Eles passaram por nao tocarem no codigo novo.

> **Verde depois de acrescentar nao e verde por causa do que se acrescentou.**

Os onze testes do `GrazeTest` sao o que de fato cobre a regra — e o da cena, que
passou a montar o rebanho pelo `grazing()`, e o que faz a deriva ter variacao de
verdade em vez de sete ovelhas andando em bloco.

## Criterios de Aceite

- [x] A ovelha deriva devagar quando ninguem esta perto.
- [x] **Fugir e pastar nao se somam** (o teste que protege o degrau 02).
- [x] A direcao gira: a deriva e limitada e volta.
- [x] Vizinhas na lista giram para lados opostos; nada converge para o grupo.
- [x] Deterministico, sem gerador.
- [x] Ovelha morta nao pasta; a deriva respeita cerca, arvores e separacao.
- [x] Suite verde (94).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** o rebanho parado se mexe, devagar e sem sair correndo;
      um rebanho arrumado se **desarruma** com o tempo; e chegar perto continua
      produzindo a mesma fuga de sempre, sem tremida.
