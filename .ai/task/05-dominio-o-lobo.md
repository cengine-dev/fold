# 05 - Dominio: o lobo

- **Status:** done (2026-08-06 - validado jogando pelo dono)
- **Prioridade:** alta - a segunda IA, e a pressao que o jogo nao tinha.
- **Categoria:** Dominio
- **Depende de:** task 04 (a cerca e o redil).

## Contexto

Ate aqui o jogo era so trabalho: levar o rebanho, sem ninguem contra. O lobo e a
**pressao**, e ele traz junto a vida e a defesa do cao — os atributos que
nasceram agora porque so agora existe quem morda.

## A decisao de desenho: o lobo TROCA DE ALVO

Havia tres caminhos, e dois estavam errados:

- **o lobo foge da presenca do cao** (como a ovelha): viraria decoracao. Bastaria
  parar ao lado do rebanho, e o jogo pararia junto;
- **o lobo ignora o cao**: o jogador nao teria ferramenta nenhuma contra ele
  antes das habilidades, e a fase viraria um relogio.

O terceiro: **chegue perto e ele vem atras de VOCE.** Com isso,

> **o cao continua tendo uma ferramenta so, a POSICAO** — nao ha verbo novo, nao
> ha botao. Voce chega perto e o lobo muda de ideia.

E dai sai a jogada do degrau: **atrair o lobo para longe do rebanho.** Ela
funciona porque o cao corre mais que o lobo, e custa porque correr gasta folego —
e porque, enquanto voce leva o lobo, ninguem esta empurrando o rebanho. **A
fronteira-titulo cobrando de novo: voce so pode estar num lugar.**

## O lobo nao tem MEMORIA

Nenhuma maquina de estados: a cada passo ele olha o mundo e escolhe o alvo. Um
inimigo cujo comportamento depende do que aconteceu antes e um inimigo que o
jogador nao consegue prever — e e a mesma razao que recusou boids na ovelha, no
degrau 02.

Ha teste para isso: a mesma situacao devolve a mesma escolha, e ele volta atras
sem hesitar.

## As quatro velocidades, e a suite corrigiu uma

| | |
|---|---|
| cao andando | 40 |
| ovelha fugindo | 70 |
| **lobo** | **86** |
| cao correndo | 95 |

Cada relacao decide uma coisa: maior que a ovelha (senao e decoracao), menor que
a corrida (senao nao da para atrair), maior que o passo (senao escapar sai de
graca).

**O numero comecou em 78 e a suite mostrou que estava errado**: fechar 100
unidades levava oito segundos, e um perigo que demora oito segundos nao e um
perigo, e um aviso. Com 86 leva tres.

E a margem para o cao e de NOVE, estreita de proposito: segurando a corrida o cao
faz ~60 de media (o ciclo do folego do degrau 02), o que e **menos que 86**.
**Fugir de lobo exige administrar o folego, e nao so apertar a tecla.**

## A mordida e por SEGUNDO, e nao por recarga

Sem recarga nao ha estado nenhum no lobo, e o jogador le a ameaca pela
**distancia** em vez de por um relogio invisivel: encostado dói, longe nao.

*(A recarga como REGRA chega no degrau 08, com as habilidades — e la ela e
informacao que o jogador precisa ver. Aqui seria informacao escondida.)*

E a defesa e a **fracao absorvida**, com teto: nenhuma pilha de aprimoramentos
torna o cao imortal, porque uma corrida que nunca acaba nao tem placar. O
relatorio carrega o dano que **de fato entrou** — o bruto nao interessa a
ninguem, e o jogador precisa ver o efeito do couro.

## A punicao e ECONOMICA, e nunca um impasse

Perder uma ovelha custa o XP dela, e nao a corrida. E — a parte que importa —
**uma ovelha morta nao segura a fase**: `allPenned()` compara com as VIVAS.

Sem isso, um lobo sortudo tornaria a fase impossivel de terminar, e o jogador
ficaria preso num pasto sem saida esperando algo que nunca vem. **Uma punicao que
vira impasse deixa de ser punicao.**

## Um comportamento que ninguem escreveu

O lobo nao alcanca a ovelha em campo aberto: ele a **encurrala na cerca**. A fuga
em linha reta encontra um limite, e o limite entrega a presa.

E o mesmo tipo de coisa que a reacao em cadeia do degrau 03 — sai da geometria, e
nao de uma regra.

## O quarto caso do veto ao pathfinding

O lobo anda em linha reta e **encalha na arvore**, como todo mundo. Zelda e delve
recusaram busca em grade por escrito; este jogo ja era o terceiro caso, e o lobo
e o quarto.

E aqui isso vira tatica em vez de defeito: **da para enganar um lobo com uma
arvore.**

## O relatorio NASCEU aqui

Ate o degrau 04 o `step()` nao devolvia nada, e isso era a disciplina de sempre —
relatorio sem evento e um campo que ninguem le. Agora ha dois eventos (ovelha
morta, cao mordido), e ele nasce com eles.

E e o **unico** jeito de saber: um valor de retorno tem um ponto de leitura por
construcao. A Emenda 2c do ledger da engine, na forma mais forte que ela pode
ter.

## Na tela: a LINHA DA CACADA

Cada lobo desenha uma linha ate a presa que escolheu. Sem ela, o jogador so
descobre o alvo quando a ovelha ja morreu — e a decisao de atrair o lobo chegaria
sempre atrasada. **A linha e o que torna a ameaca legivel antes de ser tarde**, e
a cor diz se ele vem atras de voce ou do rebanho.

## Criterios de Aceite

- [x] `chooseTarget()` sem memoria: cao perto ganha prioridade, senao a ovelha
      viva mais proxima.
- [x] Ovelha morta nao e presa, e nao segura a fase.
- [x] A mordida e por segundo; a defesa e fracao, com teto.
- [x] O cao morre — o unico fim de corrida.
- [x] Correndo da para escapar; andando, nao.
- [x] O lobo encalha na arvore (4o caso do veto ao pathfinding).
- [x] O relatorio nasce com o primeiro evento, e vem vazio num passo calmo.
- [x] Suite verde (83).
- [x] Build MSBuild verde (Release|x64).
- [x] Nenhum include do The-Forge em `src/fold/`.
- [x] **Validar jogando:** a linha mostra quem cada lobo persegue; **chegar perto
      traz o lobo atras de voce**, e correndo da para leva-lo embora; andando ele
      alcanca e a barra de vida cai; uma ovelha sozinha e encurralada na cerca e
      morre; a fase ainda pode ser terminada com o rebanho que sobrou.
