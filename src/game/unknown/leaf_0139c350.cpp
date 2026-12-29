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

/* NONMATCHING: 769 bytes for 781, 75 of 197 instructions equal in place. The loops stand as in the base up to
 * 0x139c42c. The first difference is cellAt(): the base tests the column's coordinate against the last cell's end
 * (0x139c482), this text the quotient against 3. The start of the inner loop as a named value and the counter
 * advanced as the piece is taken each left two counters where the base has one. Named quotients in cellAt() with
 * the upper tests on the coordinates were measured too and are not the base's. The base has the branch on the
 * column and none on the row (0x139c466, 0x139c49e, 0x139c4ac), this text the branch on the row, also where cellAt()
 * takes the row first (785 bytes). */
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
