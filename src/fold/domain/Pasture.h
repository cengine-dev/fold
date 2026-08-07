#pragma once

#include <cstddef>
#include <vector>

#include "fold/domain/Perception.h"

#include "fold/domain/Dog.h"
#include "fold/domain/Field.h"
#include "fold/domain/Obstacle.h"
#include "fold/domain/Pen.h"
#include "fold/domain/Sheep.h"
#include "fold/domain/Wolf.h"

namespace fold::domain {

/// O pasto: o cao, o rebanho, os lobos, o que atrapalha todos, a cerca e o redil.
///
/// # A intencao dele, escrita no degrau 05d porque nao existia
///
/// Ate aqui a frase acima era tudo o que havia — e ela e um INVENTARIO, e nao uma
/// intencao: diz o que ele guarda, e nao para que serve. Toda outra peca do
/// dominio abre com uma afirmacao (*"a cerca nao devolve ninguem: ela SEGURA"*,
/// *"encostar nao conta"*, *"medo e medo"*); esta abria com uma lista.
///
/// Havia prova de que ninguem o lia como contrato: a documentacao do `step()`
/// dizia "CINCO passadas" e listava sete, e afirmava "ele nao devolve nada" desde
/// o degrau 05, quando passou a devolver `Report`. Duas frases envelheceram
/// sozinhas sem incomodar ninguem.
///
/// A intencao e uma so:
///
/// > **Este e o unico lugar do dominio onde a ORDEM importa.**
///
/// Todo o resto e funcao pura e sem ordem — `decide()`, `contact()`,
/// `nudgeOut()`, `hunt()`, `heldInside()`, `grazing()`. Da para chama-las
/// em qualquer sequencia. Ele e o SEQUENCIADOR, e os argumentos de ordenacao do
/// `step()` sao a parte mais bem defendida deste arquivo.
///
/// Disso sai o teste do que pertence aqui: **isto precisa acontecer num momento
/// especifico em relacao a outra coisa?** O cao antes das ovelhas, sim. A cerca
/// por ultimo, sim. *Quanto* uma ovelha cede para outra, nao — e por isso essa
/// politica saiu daqui no 05d e foi morar com quem cede.
///
/// # E ele tem uma SEGUNDA intencao, que e o proprio problema
///
/// Ele tambem POSSUI o estado. E possuir o estado e um ima: qualquer coisa que
/// precise do cao, do rebanho e dos lobos ao mesmo tempo tem de vir para onde eles
/// estao — nao por pertencer aqui, mas por nao ter outro endereco. Foi assim que a
/// IA do lobo inteira acabou escrita inline no passo 6 enquanto a da ovelha ganhou
/// arquivo proprio: nao houve decisao entre as duas.
///
/// *(A do lobo saiu no degrau 05f. **O `step()` nao tem mais nenhuma regra de
/// comportamento** — so a ordem, e as consequencias que escrevem em mais de um
/// bicho. O ima continua ali, e e o que vai puxar a proxima.)*
class Pasture
{
public:
    /// O que aconteceu num passo.
    ///
    /// **Ele nasce AQUI, no degrau 05**, e nao antes — porque so agora existe um
    /// evento para relatar. Ate o degrau 04 o `step()` nao devolvia nada, e isso
    /// era a disciplina de sempre: relatorio sem evento e um campo que ninguem le.
    ///
    /// E ele e o UNICO jeito de saber. Um valor de retorno tem um ponto de leitura
    /// por construcao — ninguem consegue le-lo duas vezes nem esquecer de
    /// drena-lo, que e a Emenda 2c do ledger da engine na forma mais forte que ela
    /// pode ter.
    struct Report
    {
        /// Ovelhas mortas NESTE passo. Elas sao a penalidade do jogo — perder uma
        /// nao encerra a corrida, encerra o XP que ela valia.
        int sheepLost = 0;

        /// Dano que de fato entrou no cao, ja descontada a defesa. O bruto nao
        /// interessa a ninguem: o jogador precisa ver o efeito do couro.
        float damageTaken = 0.0f;
    };

    /// As ESTACAS do redil entram na lista de obstaculos junto com as arvores, e
    /// nada no passo distingue umas das outras. Um redil que precisasse de codigo
    /// proprio para bloquear seria um segundo mecanismo fazendo o trabalho do
    /// primeiro.
    Pasture(Dog dog, std::vector<Sheep> sheep, std::vector<Obstacle> obstacles = {}, Pen pen = {},
            std::vector<Wolf> wolves = {});

    /// Um passo de `kStep`, em SETE passadas, nesta ordem:
    ///
    /// 1. o **cao anda**;
    /// 2. o cao e **bloqueado** pelas ovelhas;
    /// 3. o cao e **bloqueado** pelos obstaculos;
    /// 4. as **ovelhas fogem** de onde o cao parou;
    /// 5. as ovelhas se **separam** entre si e saem dos obstaculos;
    /// 6. os **lobos** cacam, mordem e matam;
    /// 7. e por fim ninguem passa da **cerca**.
    ///
    /// Nenhuma dessas ordens e de gosto:
    ///
    /// - **o cao antes das ovelhas**, senao elas estariam fugindo da posicao do
    ///   quadro anterior — e num jogo cuja mecanica inteira e "onde eu estou",
    ///   reagir ao lugar errado por um quadro e a diferenca entre a regra ser
    ///   legivel e ser aproximada;
    /// - **os obstaculos por ULTIMO**, dos dois lados. Eles sao a restricao dura:
    ///   a separacao entre ovelhas pode empurrar uma para dentro de uma arvore, e
    ///   e a passada dos obstaculos que garante que ninguem termina o passo
    ///   dentro de uma. E a mesma razao que punha as tabelas por ultimo no Cue;
    /// - **a CERCA depois de tudo**, porque ela e a restricao mais dura de todas:
    ///   sair do pasto nao e uma opcao para ninguem, nem por um quadro.
    ///
    /// Uma passada por par, e nao em laco ate convergir: um amontoado pode
    /// terminar o passo ainda sobreposto, e o passo seguinte continua o servico.
    /// Isso funciona porque a separacao mexe em POSICAO, e nunca em velocidade —
    /// ela nao acorda ninguem.
    ///
    /// # Nenhuma passada escreve pelas costas de outra
    ///
    /// As correcoes de sobreposicao DEVOLVEM o deslocamento (`nudgeOut`), e quem o
    /// aplica e este arquivo, a vista. Ate o degrau 05d elas escreviam direto na
    /// posicao recebida, e a posicao de uma ovelha tinha quatro escritores num
    /// unico passo — a decisao dela, a vizinha, a arvore e a cerca —, nenhum
    /// sabendo dos outros. Valia o que sobrasse da ultima escrita, e foi assim que
    /// a correcao contra as arvores acabou dirigindo o rebanho sem que ninguem
    /// tivesse decidido isso.
    Report step(const Command& command);

    [[nodiscard]] const Dog& dog() const { return m_dog; }
    [[nodiscard]] Dog&       dog() { return m_dog; }

    [[nodiscard]] const std::vector<Sheep>&    flock() const { return m_flock; }
    [[nodiscard]] const std::vector<Obstacle>& obstacles() const { return m_obstacles; }

    [[nodiscard]] const Sheep& sheep(std::size_t index) const { return m_flock[index]; }
    [[nodiscard]] Sheep&       sheep(std::size_t index) { return m_flock[index]; }

    [[nodiscard]] const Pen&               pen() const { return m_pen; }
    [[nodiscard]] const std::vector<Wolf>& wolves() const { return m_wolves; }

    /// Quantas ovelhas estao dentro do redil AGORA. Mortas nao contam — elas nao
    /// estao em lugar nenhum.
    [[nodiscard]] std::size_t penned() const;

    /// Quantas ainda estao vivas.
    [[nodiscard]] std::size_t alive() const;

    /// **A pergunta do GRUPO**, e a razao de este degrau existir.
    ///
    /// Ela nao e sobre uma entidade: e sobre o rebanho inteiro, e ao MESMO TEMPO.
    /// A alternativa — contar cumulativamente quem ja passou pelo redil — seria um
    /// jogo diferente e pior: cada ovelha entregue ficaria entregue, e a unica
    /// dificuldade restante seria caminhar.
    ///
    /// Sendo instantanea, a ultima ovelha e sempre a mais dificil, porque
    /// empurra-la para dentro passa perto de quem ja esta la.
    ///
    /// Rebanho vazio responde `true`, e isso nao e caso de canto por acaso:
    /// "todas dentro" e verdade quando nao ha nenhuma, e a alternativa travaria
    /// uma fase sem ovelhas para sempre.
    ///
    /// **As mortas nao seguram a fase.** Perder uma ovelha custa o XP dela, e nao
    /// a possibilidade de terminar — a punicao e economica, e nunca um impasse.
    [[nodiscard]] bool allPenned() const;

private:
    /// O que a ovelha da vez enxerga. Ele mora aqui, e nao dentro do laco, para
    /// nao alocar uma vez por ovelha por quadro — a lista tem o mesmo tamanho
    /// quadro apos quadro.
    std::vector<Seen> m_seen;

    Dog                   m_dog;
    std::vector<Sheep>    m_flock;
    std::vector<Obstacle> m_obstacles;
    Pen                   m_pen;
    std::vector<Wolf>     m_wolves;
};

} // namespace fold::domain
