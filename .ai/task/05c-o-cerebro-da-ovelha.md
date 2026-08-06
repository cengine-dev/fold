# 05c - O cerebro da ovelha

- **Status:** in progress
- **Prioridade:** alta - pedido do dono; e a forma em que os comportamentos futuros
  vao caber.
- **Categoria:** Dominio
- **Depende de:** task 05b (a deriva).

## O que o dono pediu

> "Ao inves de movimentar em circulos vamos criar o comportamento da ovelha e do
> rebanho. Nao vamos criar uma logica complexa, apenas desenhar o sistema para
> perguntar para esse cerebro como a ovelha deve se comportar."

E, sobre os parametros:

> "Como todas as ovelhas pensam parecidos o BrainSheep poderia receber parametros
> de dentro da Sheep.h para valorizar ou diminuir algum impacto na decisao."

O pedido nao e um comportamento novo. E **um lugar onde a decisao acontece** —
com os comportamentos de hoje dentro dele, prontos para receber os de amanha
(agrupar, contagio de susto, a ovelha temperamental).

## O defeito que so apareceu quando o lugar existiu

Antes deste arquivo, o `Pasture::step()` chamava a fuga **uma vez por ameaca**, e
cada chamada movia a ovelha um passo inteiro. Tres ameacas produziam tres
deslocamentos aplicados em sequencia.

Medido, com a ovelha a 40 unidades do cao (`kSheepFleeSpeed * kStep` = 1,1667):

| situacao                   | quanto ela andou |
| -------------------------- | ---------------- |
| a promessa do degrau 02    | 1,1667           |
| uma ameaca                 | 1,1667           |
| tres em volta              | **0,1514**       |
| tres do mesmo lado         | **3,5001**       |

Os dois numeros errados sao o **mesmo** defeito visto de dois angulos: cercada,
ela quase paralisava (os passos se desfaziam um ao outro); alinhada, ela disparava
ao triplo da velocidade. Nenhum dos dois e um numero mal escolhido:

> **Tres decisoes aplicadas em sequencia nao sao uma decisao.**

Vale registrar que a previsao daqui **errou a direcao**: eu esperava so o
empilhamento (o triplo), e a sonda mostrou primeiro o caso que quase parava. A
suite corrigiu a expectativa antes de o codigo mudar — como no "a coesao e de
graca" do degrau 03 e no "a bola nunca chega" do Cue.

## A forma

```cpp
struct Threat { Vec2 position; float radius; };
struct Perception { const Threat* threats; std::size_t threatCount; };

enum class Behaviour { Grazing, Fleeing };
struct Decision { Behaviour behaviour; Vec2 move; };

[[nodiscard]] Decision decide(const Sheep& sheep, const Perception& around);
```

Tres decisoes de desenho, e cada uma tem um motivo:

**A funcao e PURA e nao move nada.** Ela devolve o que fazer; quem escreve na
ovelha e o `Pasture`. Um cerebro que mexe no mundo enquanto pensa e um cerebro que
nao da para testar sem o mundo — e o `SheepBrainTest` roda sem pasto, sem lobo e
sem cerca.

**Um comportamento, UM deslocamento.** O `Pasture` faz um `switch` sobre o
comportamento e aplica exatamente um movimento. E a regra que conserta o defeito
acima, e ela vale para os comportamentos que ainda nao existem: quando "agrupar"
chegar, ele nao vai poder se somar a fuga por construcao.

**O cao e o lobo entram do mesmo jeito.** A percepcao nao diz quem e quem, so
onde esta e de quanto longe assusta. Medo e medo. Foi o que permitiu apagar o
`Presence.h`: a "mesma regra, dois chamadores" virou *uma* regra, *um* chamador.

## A soma das fugas: vetores unitarios, sem peso

Cada ameaca dentro do alcance contribui com **uma direcao de comprimento 1**, e a
decisao e a soma normalizada. Uma ameaca perto nao empurra mais que uma longe.

E deliberado. Peso por distancia trocaria a **linha dura** do degrau 02 por uma
curva, e a linha dura e a unica coisa que o jogador consegue aprender com
precisao. O que decide se uma ameaca conta e o alcance; passou da linha, ela conta
igual a todas.

Duas consequencias que a suite cobra:

- **Entre dois lobos ela sai pelo LADO**, e nao para o mais proximo — fugir so do
  mais proximo a faria correr direto para o outro e trocar de ideia a cada quadro:
  um tremor, e nao uma decisao.
- **Encurralada entre dois exatamente opostos, ela nao anda — mas continua
  `Fleeing`.** O estado importa mesmo sem movimento: e o que o som e a arte vao
  ler, e e o que impede a ovelha de pastar tranquila entre dois lobos.

## O temperamento

`Sheep::temperament` guarda os numeros com que o cerebro decide por *aquela*
ovelha. Ha **um** por enquanto, e nao cinco:

```cpp
struct Temperament { float alertness = 1.0f; };
```

Ele multiplica o **alcance percebido** — e nao a velocidade. Uma ovelha mansa
deixa o cao chegar mais perto; uma arisca dispara antes. Do outro lado da linha,
toda ovelha foge a exatamente 70: *o temperamento muda ONDE a linha esta, e nao o
que acontece depois dela*.

Duas disciplinas da casa aparecem aqui:

- **O valor padrao preserva o jogo de hoje.** Com `alertness = 1`, o alcance e
  exatamente o do degrau 02 — ha teste so para isso. O parametro existe e nada
  muda ate alguem dar outro valor a uma ovelha.
- **Um campo que ninguem le e a antecipacao que a casa cobra das libs.** Os
  proximos nascem junto com o comportamento que os consulta: a sociabilidade com
  o "agrupar", a coragem com o contagio de susto.

A "ovelha temperamental" que o plano previu como escalada de fase ja e possivel, e
ela e um **numero** e nao um tipo — a armadilha do `bool spoils` que o Counter
documentou.

## O que morreu

`Presence.h/.cpp` e `PresenceTest.cpp` foram **apagados**. O cerebro absorveu a
regra da fuga, e o `flee()` ficou sem nenhum chamador de producao — vivo apenas
nos proprios testes.

> **Codigo morto com testes verdes e pior que codigo morto: parece vivo.**

As quatro afirmacoes que so viviam la (velocidade igual perto ou longe; o lobo
assusta de mais longe que o cao; alcance maior alcanca mais; a ovelha em cima da
ameaca nao explode) foram **portadas** para o `SheepBrainTest`, e nao descartadas.

## Criterios de Aceite

- [x] Existe UM lugar onde a ovelha decide, sem pasto, lobo ou cerca por perto.
- [x] `decide()` e pura: devolve a decisao, nao move ninguem.
- [x] N ameacas deslocam **exatamente** o mesmo que uma (o defeito medido).
- [x] Encurralada ela sai pelo lado; entre dois opostos fica parada e ALARMADA.
- [x] O temperamento entra pela `Sheep`, mexe no alcance e o padrao nao muda nada.
- [x] Sem memoria: a mesma situacao devolve a mesma escolha.
- [x] `Presence` apagado e suas afirmacoes portadas.
- [x] Suite verde (103).
- [x] Build MSBuild verde (Release|x64).
- [ ] **Validar jogando:** chegar perto continua produzindo a mesma fuga de
      sempre; com o cao e um lobo pressionando a mesma ovelha ela **nao dispara**
      mais rapido que o normal; e uma ovelha entre duas ameacas nao treme.
