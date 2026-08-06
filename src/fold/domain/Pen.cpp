#include "fold/domain/Pen.h"

namespace fold::domain {
namespace {

void postsAlong(std::vector<Obstacle>& out, const Vec2 from, const Vec2 to)
{
    const Vec2  along = to - from;
    const float span = length(along);
    if (span <= 0.0f)
    {
        return;
    }

    // Uma estaca a cada `kPostSpacing`, sempre incluindo as duas pontas — sao as
    // quinas, e uma quina aberta e um buraco.
    const int steps = static_cast<int>(span / kPostSpacing);
    const Vec2 unit = along * (1.0f / span);

    for (int i = 0; i <= steps; ++i)
    {
        out.push_back(Obstacle{from + unit * (static_cast<float>(i) * kPostSpacing), kPostRadius});
    }
    out.push_back(Obstacle{to, kPostRadius});
}

} // namespace

bool inside(const Pen& pen, const Vec2 position)
{
    return position.x >= pen.min.x && position.x <= pen.max.x && position.y >= pen.min.y &&
           position.y <= pen.max.y;
}

std::vector<Obstacle> posts(const Pen& pen)
{
    std::vector<Obstacle> out;

    // Os tres lados fechados.
    postsAlong(out, {pen.min.x, pen.min.y}, {pen.max.x, pen.min.y}); // cima
    postsAlong(out, {pen.min.x, pen.max.y}, {pen.max.x, pen.max.y}); // baixo
    postsAlong(out, {pen.min.x, pen.min.y}, {pen.min.x, pen.max.y}); // fundo

    // E o quarto, com o VAO no meio: duas fileiras curtas em vez de uma inteira.
    postsAlong(out, {pen.max.x, pen.min.y}, {pen.max.x, pen.openingFrom});
    postsAlong(out, {pen.max.x, pen.openingTo}, {pen.max.x, pen.max.y});

    return out;
}

} // namespace fold::domain
