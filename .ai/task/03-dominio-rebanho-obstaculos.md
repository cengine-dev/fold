# 03 - Dominio: rebanho e obstaculos

- **Status:** done (2026-08-06 - validado jogando pelo dono)
- **Prioridade:** alta - e a SEGUNDA evidencia da task 22a.
- **Categoria:** Dominio
- **Depende de:** task 02 (a presenca e o folego).

## Contexto

Duas ovelhas nao cabem no mesmo lugar. Uma ovelha nao entra numa arvore. E o cao
nao atravessa nenhuma das duas.

Sao tres regras, e **as tres saem do mesmo calculo** — que e exatamente o que
este degrau existe para provar.

## A segunda evidencia da 22a, escrita na forma que vai subir

A revisao do Cue redesenhou a task 22 da engine e deixou a API pronta, com o
argumento junto:

> O `intersects(Circle, Circle)` calcula o vetor entre os centros e a distancia
> **e joga os dois fora** para devolver `bool` — e e exatamente isso que separar
> dois circulos precisa. A candidata nao e "resolucao de colisao" (que e
> politica): e **deteccao que devolve o suficiente para o jogo responder**.

O `Contact.h` deste jogo e escrito com **os mesmos nomes e a mesma assinatura**,
de proposito: no degrau 10 a extracao deve ser um MOVIMENTO, e nao uma
reescrita.

E este jogo acrescenta uma exigencia que o Cue nao tinha: **raios diferentes**.
La todas as bolas eram iguais; aqui e ovelha (9) contra arvore (17). Uma API que
so soubesse de circulos iguais nao serviria — e por isso a assinatura leva dois
`Circle`, e nao um raio comum. Ha teste para isso.

## O mecanismo e um, e as POLITICAS sao tres

O `contact()` responde a geometria e nao opina. Quem cede, e quanto, e do jogo:

| quem | quem cede |
|---|---|
| ovelha x ovelha | as duas, metade para cada |
| ovelha x obstaculo | a ovelha, sozinha |
| **cao x qualquer coisa** | **o cao, sozinho** |

**Tres politicas diferentes sobre um mecanismo so, no mesmo jogo.** E o que
prova que o corte esta no lugar certo — se o `contact()` tivesse opiniao, uma das
tres nao caberia.

## A terceira politica e a que protege a fronteira-titulo

O cao cede sempre, e nunca empurra nada — nem a ovelha, nem a arvore. Ele e
**bloqueado**, e ser bloqueado nao e empurrar: a ovelha continua se movendo so
pela propria decisao de fugir.

Isso fecha o buraco que o degrau 02 registrou (o cao ATRAVESSAVA a ovelha,
alcancava o outro lado e a mandava de volta), e o teste que documentava o buraco
virou o teste que documenta o conserto.

E rende uma consequencia que ninguem escreveu como regra: **nao da para
atravessar o rebanho em linha reta.** Quem quiser chegar do outro lado rodeia —
que e como se pastoreia, e e a mesma licao da distancia do degrau 02, chegando
por outro caminho.

## A reacao em cadeia, que tambem nao foi escrita

No degrau 02, uma ovelha fora do alcance do cao ficava parada enquanto a vizinha
passava por cima dela. Agora ela e **empurrada** — e o rebanho transmite a
pressao.

Isso e o que faz um rebanho parecer um rebanho, e nao ha uma linha de codigo
pedindo por isso: sai da geometria de nao caber duas ovelhas no mesmo lugar. **A
segunda coisa que a coesao ganha de graca**, depois de as linhas de fuga serem
paralelas a distancia.

## Sob pressao o rebanho COMPRIME; sem pressao, ele assenta

Uma passada por par, e nao em laco ate convergir — a mesma escolha do Cue. Mas
aqui a pressao e CONTINUA (o cao empurra sem parar), e por isso sobra uma
sobreposicao residual: a separacao desfaz um pouco menos do que a fuga refaz.

**Isso nao e um defeito a corrigir com mais iteracoes.** E o que um rebanho
apertado parece, e o limite importa mais que o zero — elas se comprimem, e nao se
empilham. Dois testes guardam as duas metades: sob pressao a sobreposicao fica
limitada; tirada a pressao, ela vai a zero.

Foi a suite que mostrou isso: a primeira versao do teste exigia zero sobreposicao
com o cao empurrando, e falhava por 3,5 unidades. **A afirmacao estava errada, e
nao o codigo.**

## Encalhar e o problema do JOGADOR

A ovelha nao contorna a arvore: ela empurra a arvore com o nariz e fica. O
ecossistema vetou pathfinding com contra-evidencia — zelda (`World.cpp:394`) e
delve (`Dungeon.cpp:268`) recusaram por escrito, no proprio codigo, e o delve
registrou que encalhar e ate *ferramenta do jogador*.

**Este jogo e o terceiro caso a confirmar o veto**, e aqui encalhar nao e um
defeito: e a coisa que da habilidade ao jogo. Quem quiser aquela ovelha tem de
rodear.

## Arvore e pedra sao a MESMA estrutura

A diferenca e o raio. Um `enum Kind` com um `bool` de comportamento seria a
armadilha que o Counter documentou (o `bool spoils`): duas coisas com a mesma
natureza nao precisam de dois tipos. A arte do degrau 11 desenha uma ou outra
pelo tamanho, e ninguem no dominio precisa saber qual e qual.

## A ordem das cinco passadas

`Pasture::step()` ficou com cinco passadas, e nenhuma ordem e de gosto:

1. o cao anda;
2. o cao e bloqueado pelas **ovelhas**;
3. o cao e bloqueado pelos **obstaculos**;
4. as ovelhas fogem de onde o cao **parou**;
5. as ovelhas se separam entre si, e depois saem dos **obstaculos**.

Os obstaculos vem por ULTIMO dos dois lados, porque sao a restricao dura: a
separacao entre ovelhas pode empurrar uma para dentro de uma arvore, e e a
passada dos obstaculos que garante que ninguem termina o passo dentro de uma. E a
mesma razao que punha as tabelas por ultimo no Cue.

## Criterios de Aceite

- [x] `contact()` com a assinatura que o degrau 10 vai promover, e raios
      diferentes.
- [x] Encostar nao conta; centros coincidentes nao produzem normal invalida.
- [x] Tres politicas de separacao sobre o mesmo mecanismo.
- [x] O cao e bloqueado e nunca atravessa (o buraco do degrau 02, fechado).
- [x] A vizinha e empurrada pela ovelha que foge (reacao em cadeia).
- [x] Sob pressao comprime; sem pressao assenta em zero (dois testes).
- [x] A ovelha encalha na arvore e fica — 3o caso do veto ao pathfinding.
- [x] Suite verde (46).
- [x] Build MSBuild verde (Release|x64).
- [x] Nenhum include do The-Forge em `src/fold/`.
- [x] **Validar jogando:** o cao nao atravessa ovelha nem arvore; empurrar o
      rebanho contra uma arvore o faz **rodear**; uma ovelha sozinha encalha e
      fica; o rebanho apertado se comprime sem uma entrar na outra.
