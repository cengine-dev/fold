#include "fold/domain/Wolf.h"

namespace fold::domain {

Wolf stalking(const Vec2 position, const std::size_t index)
{
    // Uma conta sobre o indice, e nada mais — a razao aurea espalha os angulos sem
    // repetir cedo. Sem gerador, pela mesma razao de sempre: a suite precisa poder
    // repetir uma cena inteira, e um passo com RNG dentro tornaria "a mesma
    // situacao da o mesmo resultado" uma frase falsa.
    //
    // E a irma do `grazing()` das ovelhas, e existe pelo mesmo motivo pratico:
    // dois lobos com o mesmo desempate contornam a arvore sempre pelo mesmo lado, e
    // a matilha vira fila.
    constexpr float kGolden = 2.39996323f;

    Wolf wolf;
    wolf.position = position;
    wolf.bias = static_cast<float>(index) * kGolden;
    return wolf;
}

} // namespace fold::domain
