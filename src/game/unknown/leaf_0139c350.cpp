/* src/game/unknown/leaf_0139c350.cpp: the pieces of one cell of the spells'
 * grid (game region; docs/TARGETS.md). */
#include "tlg_libc.h"
#include "tlg_game_object016b6b30.h"

/* derived names: two distances set by the static initializer FUN_00b66e00:
 * how far a piece with a free socket reaches, and one with none */
extern float D_583464c;
extern float D_5834640;

/* derived name: a piece against a cell's pieces, from the one at `first` on: its own cell from the next piece
 * (0x139c3cb), the cells to the right and below from their first (0x139c599 is the second of the two) */
static void meetPieces(Piece00b66bf0 *piece, const Array01343a80<Piece00b66bf0 *> &others,
                       int first)
{
    const int count = others.size();
    for (int i = first; i < count; ++i)
        FUN_00b668e0(piece, others.at(i));
}

/* NONMATCHING: 785 bytes for 781, 82 of 197 instructions equal in place, 148 aligned. The row of cellAt() is
 * the base's (0x139c490 to 0x139c4ac). Its column's division stands ahead of the test against the last
 * cell's end in the base (0x139c468 to 0x139c480, the test at 0x139c482, 3 taken by a cmovg) and behind it
 * here, where the test is a branch. Measured and not the base's: the two clamps as conditional
 * expressions, named quotients with the upper tests on the coordinates, the row taken first, the start of
 * the inner loop as a named value, the counter advanced as the piece is taken. */
void Object016b6b30::FUN_0139c350(int cell) /* derived name */
{
    const Array01343a80<Piece00b66bf0 *> &pieces = values1c0[cell];
    const int count = pieces.size();
    if (count <= 0)
        return;

    const float freeReach = D_583464c;
    const float joinedReach = D_5834640;
    for (int i = 0; i < count; ++i) {
        Piece00b66bf0 *piece = pieces.at(i);
        meetPieces(piece, pieces, i + 1);

        const float reach = piece->node.unknowne0 > 0 ? freeReach : joinedReach;
        const int right = cellAt(piece->position.x + reach, piece->position.y);
        if (right != cell)
            meetPieces(piece, values1c0[right], 0);

        const int below = cellAt(piece->position.x, piece->position.y + reach);
        if (below != cell)
            meetPieces(piece, values1c0[below], 0);

        if (piece->nearest.piece) {
            const Point0139c660 &way = piece->nearest.way;
            const float scale = 1.0f / sqrtf(way.x * way.x + way.y * way.y);
            piece->unknown20.x += way.x * scale * 100.0f;
            piece->unknown20.y += way.y * scale * 100.0f;
        }
    }
}
