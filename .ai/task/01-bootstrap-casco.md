# 01 - Bootstrap do casco

- **Status:** done (2026-08-05 - validado jogando pelo dono)
- **Prioridade:** alta - nada mais anda sem a plataforma de pe.
- **Categoria:** Plataforma
- **Depende de:** nada.

## Contexto

Decimo quarto jogo, e o casco continua sendo o unico degrau onde NAO se quer
novidade. O molde do Cue (que veio do Counter, que veio do Klondike, que veio do
Tactics, que veio do Bulwark, que veio do Delve) funciona: janela, fluxo de
telas, teclado pela porta da cengine, e um `game` que so prova que a plataforma
esta de pe.

Copiar um casco que funciona nao e preguica — e o que mantem o custo por jogo em
9-16 commits, contra os 52 do 8puzzle, que apanhou junto com a engine nascendo.

## Objetivo

`splash -> menu -> game -> exit` rodando numa janela, com o split `domain`/`app`
ja no lugar, e nada de pastoreio ainda.

## Escopo

1. `src/fold/app/`: `GameRouter` (sobre o `FlowRouter`) + estados
   initial/menu/game/exit.
2. `src/fold/domain/`: ainda VAZIO. A primeira regra nasce no degrau 02, e com
   ela a suite CMake/CTest.
3. `src/platform/theforge/`: composition root, factory de cenas, e as quatro
   cenas do fluxo.
4. `PC_VS2019/FoldForge.sln|.vcxproj`, `PathStatement.txt`, `gpu.cfg`.

## Decisoes

**App = `FoldForge`, pacote `src/fold/`.** Mesma convencao dos irmaos.

**Os DOIS batchers desligados; vcxproj so com core + routing + input.** O casco e
so de texto. O `forgesprite` liga no degrau 11 (arte); o `forgeline`, no degrau
em que aparecer geometria que precise de POSICAO EXATA — a cerca, o redil, o raio
de presenca do cao. O Cue aprendeu isso da forma cara, e a licao esta no
`ForgeUi.h` desde o Delve: **borda desenhada com texto nao mede o que se pede,
porque a fonte nao e monoespacada.**

**Sem `collision2d`, sem `camera2d` e sem `anim` no vcxproj.** Os tres VAO entrar
— este jogo foi escolhido para puxar exatamente esses — mas cada um entra no
degrau que o forca: `collision2d` no 03, `camera2d` no 09, `anim` no 11. Linkar
um modulo que ninguem chama e a antecipacao que o ADR 0002 proibe nas libs, e o
jogo nao se permite o que cobra da engine.

**O `Mouse.cpp` esta no vcxproj, e nao e um consumidor.** Ele entra porque o
`ForgeUi` do common guarda a instancia da porta — nenhuma cena deste jogo deve
le-lo. Se isso se confirmar ate o fim, este sera **o primeiro jogo desde o delve
sem uma linha de ponteiro**, e isso e informacao para o degrau 13.

**`src/fold/domain/` nasce vazio, e isso e proposital.** O casco nao inventa a
forma do dominio antes de existir uma regra — e aqui QUATRO formas obvias que
erram ja estao identificadas no plano, o que e mais um motivo para nao antecipar
nada.

**GUID novo na solution, e o slot do TIPO corrigido.** O molde veio por copia, e
dois projetos com o mesmo GUID brigam quando as duas solutions estao abertas na
mesma maquina — que e o caso, com catorze checkouts irmaos.

De quebra, uma esquisitice herdada foi corrigida em vez de propagada: o sln do
Cue tinha um GUID **aleatorio** no slot do *tipo de projeto*, onde deveria estar
o padrao do C++ (`{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}`). Buildava assim mesmo,
mas num repo novo vale nascer certo — copiar um molde nao obriga a copiar os
defeitos dele.

## Criterios de Aceite

- [x] Build MSBuild verde (Release|x64).
- [x] `splash -> menu -> game -> exit` navegavel pelo teclado.
- [x] ESC no jogo volta ao menu; ESC no menu sai; o X fecha o jogo.
- [x] Nenhum include do The-Forge em `src/fold/`.
- [x] **Validar jogando:** a janela abre, o fluxo inteiro anda, e fechar
      funciona.
