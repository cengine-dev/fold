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

    /// Um passo de `kStep`, em QUATRO passadas, nesta ordem:
    ///
    /// 1. o **cao anda** — desviando do que ele nao atravessa;
    /// 2. cada **ovelha decide**;
    /// 3. o cao **cede** a quem andou para cima dele;
    /// 4. os **lobos** decidem, mordem e matam.
    ///
    /// # Eram SETE, e as tres que sumiram eram correcoes
    ///
    /// Sumiram a separacao entre ovelhas, o empurrao que as tirava das arvores e o
    /// grampeamento da cerca. Nenhuma foi substituida: **cada bicho passou a
    /// decidir sabendo o que ha no caminho**, e quem decide bem nao precisa ser
    /// corrigido. Medido em 3600 passos com o cao empurrando contra a cerca o
    /// tempo todo, as tres davam ZERO disparos.
    ///
    /// O que elas garantiam virou uma AFIRMACAO: `NOBODYEverEndsAStepInsideAnything`
    /// cobre solidos, vizinhas e a cerca. Se um dia alguem sair do pasto, e um
    /// teste que aponta para o buraco.
    ///
    /// # A ordem que sobrou continua nao sendo de gosto
    ///
    /// - **o cao antes das ovelhas**, senao elas estariam fugindo da posicao do
    ///   quadro anterior — e num jogo cuja mecanica inteira e "onde eu estou",
    ///   reagir ao lugar errado por um quadro e a diferenca entre a regra ser
    ///   legivel e ser aproximada;
    /// - **o cao cede DEPOIS delas**, para ceder a onde elas estao agora;
    /// - **os lobos por ultimo**, cacando o mundo como ele ficou — perseguir a
    ///   posicao do quadro anterior seria perseguir um fantasma.
    ///
    /// # A unica correcao que sobrou, e por que ela fica
    ///
    /// A passada 3. Ela existe porque o cao **nao tem cerebro**: quem decide e o
    /// jogador, e uma ovelha fugindo que chega num cao parado nao tem obrigacao de
    /// desviar dele — ele nao e solido para ela, e essa ausencia e a
    /// fronteira-titulo do jogo.
    ///
    /// E a regra nao mora aqui: mora no `Dog.h`, como `giveWay()`. Este arquivo
    /// so escolhe QUANDO ela acontece.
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
