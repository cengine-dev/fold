# 05h-c - Sem arbitro externo

- **Status:** done
- **Prioridade:** alta - e a tese do dono sobre a arquitetura do jogo.
- **Categoria:** Dominio
- **Depende de:** task 05h-b.

## A tese

> "os conflitos podem ser resolvidos dentro dos proprios dominios e nao um agente
> externo como o Separation. Pra mim o Separation nao deveria existir por
> definicao. Inclusive keepInside do Field parece ter papel na posicao dos
> dominios tmb (…) o que desejo ter de ganho com isso e um jogo de exemplo com uma
> boa estrutura de comunicacao entre elementos de dominio."

A medicao deu razao a ele antes de qualquer discussao. Em 3600 passos, com o cao
empurrando na diagonal CONTRA a cerca o tempo todo:

| correcao externa | disparos |
|---|---|
| cao x cerca | **0** |
| ovelha x cerca | **0** |
| cao cede a ovelha | **0** |

As tres estavam mortas. Nao eram rede de seguranca: eram codigo que parecia rede.

## Onde a tese foi corrigida

O dono comparou com o mundo real: *"o fato de um humano tentar entrar em uma
parede nao e negado por uma regra ou entidade terceira e sim negada pelo dominio
parede que se nega a ceder espaco"*.

A imagem e boa e o modelo nao e. **A parede nao nega nada** — nao decide, nao sabe
que voce existe, nao tem estado. Quem impede a colisao e o seu sistema motor: voce
desvia. Quando voce nao desvia, a parede tambem nao negocia — a fisica resolve, e
ela e justamente o arbitro externo as duas partes.

E aqui isso nao e filosofia. Duas entidades mutaveis negociando o mesmo conflito
precisam **ou de um arbitro ou de que uma delas seja autoritativa** — nao ha
terceira opcao. E por isso que motores de fisica tem *solver*, que e o agente
externo em pessoa. Este projeto ja tropecou nisso duas vezes (degrau 05c: *tres
decisoes aplicadas em sequencia nao sao uma decisao*).

A saida e outra, e e a que os degraus 05d–05h-b construiram sem nomear:

> **O jeito de nao ter arbitro externo nao e resolver o conflito entre as partes.
> E nao ter conflito.**

Cada dominio pergunta *"posso ir para la?"* com a **propria percepcao**, e o passo
que ele devolve ja e valido. O `viable()` nao e regra externa — e a motricidade
dele, e a lista que ele consulta e a que ele mesmo montou.

Foi por isso que os tres contadores deram zero. Nao e que o arbitro seja bonzinho:
e que ele nao tem mais o que arbitrar.

## O que este degrau fez

**1. O `Separation.h` deixou de existir.** A ultima regra que ele servia era do
cao, e virou `giveWay(Dog&, const Sheep&)` no `Dog.h` — uma frase em vez de um
`share = 1.0f` passado a uma funcao generica. *"Nao ha fracao para calibrar quando
nao ha negociacao."*

O `Pasture` continua chamando, e isso nao e o mesmo que decidir: alguem tem de
sequenciar, e sequenciar e a unica coisa que so ele pode fazer.

**2. O `keepInside()` morreu, e o `Field.h` parou de mexer em posicao.** Sobrou o
`heldInside()`, que nao move ninguem — so responde *"onde isto pararia?"* —, e
quem pergunta e a percepcao de cada um. A cerca virou uma coisa que se PERGUNTA.

**3. O que elas garantiam virou afirmacao.** O
`NOBODYEverEndsAStepInsideAnything` cresceu e cobre agora solidos, vizinhas **e a
cerca**, para os tres bichos, em 2400 passos.

## O `step()` foi de SETE passadas para QUATRO

| | |
|---|---|
| 1 | o cao anda, desviando do que nao atravessa |
| 2 | cada ovelha decide |
| 3 | o cao cede a quem andou para cima dele |
| 4 | os lobos decidem, mordem e matam |

As tres que sumiram eram as correcoes. Nenhuma foi substituida.

## A unica que sobrou, e por que ela fica

A passada 3. **O cao nao tem cerebro** — quem decide e o jogador —, e uma ovelha
fugindo que chega num cao parado nao tem obrigacao de desviar dele: ele nao e
solido para ela, e essa ausencia e a fronteira-titulo do jogo.

Aqui uma das partes E autoritativa, e e a ovelha. O cao nao negocia: ele cede.

## O que isso da, e o que nao da

**Da a forma**, e ela e reutilizavel: `World` -> filtro por dominio -> `Perception`
com papeis -> cerebro -> movimento validado. Um personagem novo e um filtro e um
cerebro; nada no `Pasture` precisa saber que ele existe.

**Nao da** interacao simultanea de mao dupla — dois dominios chegando ao mesmo
ponto no mesmo instante. Isso e o problema do solver, e ele volta no dia em que
dois personagens precisarem se EMPURRAR em vez de desviar. Ai vai ser preciso um
arbitro, ou uma ordem que decide quem cede — que e um arbitro disfarcado.

Vale saber disso antes de esperar o contrario.

## Criterios de Aceite

- [x] `Separation.h/.cpp` apagados; a regra do cao mora no `Dog.h`.
- [x] `keepInside()` apagado; o `Field.h` nao move ninguem.
- [x] O `step()` tem quatro passadas, e so uma delas e correcao.
- [x] O invariante cobre solidos, vizinhas e a cerca, para os tres.
- [x] As afirmacoes do `SeparationTest` portadas para o `DogTest`.
- [x] Suite verde (136).
- [x] Build MSBuild verde (Release|x64).
- [x] **Validar jogando:** nada deve ter mudado. Este degrau nao mexeu em
      comportamento — mexeu em de quem e cada regra.
