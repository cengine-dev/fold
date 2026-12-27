# 05j - Espremida ela sai pelo lado, e a borda para de tremer

- **Status:** in progress
- **Prioridade:** alta - o dono achou jogando, e a ovelha morria por causa disso.
- **Categoria:** Dominio
- **Depende de:** task 05i.

## Achado JOGANDO, com print

O dono viu uma ovelha ladeada travar e mandou a tela. A leitura dele do mecanismo
estava certa; a identificacao das duas ameacas e que era a explicacao anterior ao
degrau 05g. Varrendo as configuracoes:

| | andou |
|---|---|
| cao + lobo alinhados | 1,1667 |
| **dois lobos alinhados** | **0,0000** |
| dois lobos 1 grau torto | 1,1667 |
| tres lobos em volta | 1,1667 |

O posto resolveu o cao contra o lobo (05g). O que sobrou foi **duas ameacas do
MESMO posto em lados opostos** — e o pasto tem dois lobos.

## O teste antigo afirmava o defeito

Havia um `PinnedBetweenTwoThreatsSheIsStillALARMED` cobrando que ela ficasse
**parada**. Era coerente com a regra da epoca, e eu tinha defendido isso por
escrito:

> "ela esta encurralada, e nao ha para onde correr"

**Nao era verdade.** Ha para onde correr: pelo lado. A linha que une as duas
ameacas e a unica direcao ruim; qualquer coisa rente a ela afasta das duas ao
mesmo tempo. Um bicho espremido nao congela esperando ser comido.

Um detalhe que vale registrar: o `CorneredSheRunsPERPENDICULAR` tinha esse nome
desde o degrau 05c e **testava que ela nao andava**. So agora o nome ficou
verdadeiro.

## O conserto veio de dentro, como o dono previu

> "se adicionarmos mais inteligencia a ovelha, provavelmente esse gap se
> resolveria de dentro da ovelha para fora"

Nenhum agente externo precisou existir. Quando a soma dos unitarios da zero, ela
escapa pela **perpendicular**, e o lado e desempatado pela deriva dela — o mesmo
desempate do deslize na cerca, e pelas mesmas duas razoes: congelada durante a
fuga (estavel, sem tremida) e diferente entre ovelhas (duas espremidas lado a
lado saem para lados opostos).

## Um erro meu que ensinou a regra

Escrevi um teste supondo que ameacas a distancias diferentes **nao** cancelariam —
uma a 20 e outra a 75. Elas cancelam exatamente igual, porque as duas entram como
vetores de comprimento 1. **A distancia nao desempata**; ela so decide se a ameaca
conta ou nao.

Isso torna a escapada mais importante do que parecia no desenho: ela nao cobre um
caso simetrico e raro — cobre **qualquer par oposto**, em qualquer distancia. Que
e exatamente por que o dono topou com isso jogando, e nao eu lendo o codigo.

## E o tremor, que era OUTRA coisa

Consertada a pinca, o dono voltou: *"o comportamento se mantem da mesma maneira,
inclusive consigo (cao) encostar na ovelha, ela fica presa (…) com um leve
tremilico"*.

Nao era a pinca nem o posto. Tracando quadro a quadro, com o cao empurrando ela
contra a cerca e o lobo distraido pelo cao:

```
lobo a 80,1 DENTRO -> dx = -1,167   (foge)
lobo a 82,7 fora   -> dx = +0,117   (pasta, e a deriva a traz de volta)
lobo a 82,0 DENTRO -> foge de novo
```

Ela **cavalgava a borda** dos 82. E o mesmo fenomeno que o degrau 02 ja tinha
medido no cao — e que obrigou a mudar o `kWalkSpeed` de 55 para 40. La ele e util
(o rebanho anda na velocidade de quem empurra); presa na cerca, vira vibracao.

**A escolha do dono foi histerese**, e ela nao suaviza nada: continuam duas linhas
DURAS, e nao uma curva. Comeca a fugir a 82, so para a ~90. A promessa do degrau
02 fica intacta para quem esta parada — o jogador continua aprendendo UM numero
para "quando ela dispara"; o segundo so diz quando ela sossega.

O estado que decide qual linha vale ja existia: o `bolting`, que ela publica desde
o 05i. Nada de novo na ovelha.

### O numero saiu de medir DUAS coisas

A histerese briga com a decisao central do jogo: ela faz o cao que ANDA empurrar
por mais tempo, e isso fecha a distancia entre andar e correr.

| `kKeepRunning` | trocas em 8s | vantagem de correr |
|---|---|---|
| 1,00 (sem) | **77** | 24,15 |
| 1,05 | 25 | 21,00 |
| **1,10** | **11** | **24,15** |
| 1,15 | 7 | 17,85 |
| 1,25 | 5 | 18,90 |

85% menos trocas, e a vantagem de correr intacta.

### Duas notas de metodo, e as duas sao erro meu

**O primeiro medidor nao enxergava nada.** Eu media DISTANCIA — andou muito, saiu
pouco — e pastar em circulo faz exatamente isso, por desenho. O medidor certo e
**quantas vezes ela muda de ideia**.

**E a primeira reproducao pegou um cadaver.** A ovelha "presa" do meu probe estava
morta havia trinta quadros; morto nao anda, e a cena nem desenha. Eu quase
diagnostiquei um defeito num corpo.

## Criterios de Aceite

- [x] Espremida entre duas ameacas opostas, ela anda — na velocidade cheia.
- [x] A direcao e perpendicular a linha que as une.
- [x] Duas ovelhas espremidas igual saem para lados opostos.
- [x] Entre iguais nao opostas, a soma continua sendo a regra.
- [x] Os dois testes que afirmavam o congelamento foram reescritos.
- [x] A histerese tirou o tremor da borda (77 trocas -> 11) sem custar a
      vantagem de correr.
- [x] A linha de COMECAR a fugir continua sendo 82 para quem esta parada.
- [x] A de continuar tem fim: ela nao foge para sempre.
- [x] Suite verde (151).
- [x] Build MSBuild verde (Release|x64).
- [ ] **Validar jogando:** ladeie uma ovelha com os dois lobos (ou com um lobo e
      a cerca) — ela tem de escapar pelo lado em vez de esperar. E o rebanho nao
      deve ficar mais dificil de conduzir: a perpendicular so entra quando a soma
      zera.
