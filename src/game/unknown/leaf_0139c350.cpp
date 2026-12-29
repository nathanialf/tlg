/* src/game/unknown/leaf_0139c350.cpp: the pieces of one cell of the spells'
 * grid (game region; docs/TARGETS.md). */
#include "tlg_libc.h"
#include "tlg_game_object016b6b30.h"

/* derived names: two distances set by the static initializer FUN_00b66e00:
 * how far a piece with a free socket reaches, and one with none */
extern float D_583464c;
extern float D_5834640;

/* NONMATCHING: 794 bytes for 781, 58 of 197 instructions equal in an aligned listing. The first difference is the
 * frame (0x139c35d: 0x38 in the base, 0x48 here); from 0x139c3a1 the base counts both loops over the cell in r12, this
 * text in two registers, also where the counter is advanced as the piece is taken. */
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
        const int pieceCount = pieces.size();
        for (int j = i + 1; j < pieceCount; ++j)
            FUN_00b668e0(piece, pieces.at(j));

        const float reach = piece->node.unknowne0 > 0 ? freeReach : joinedReach;
        const int right = cellAt(piece->position.x + reach, piece->position.y);
        if (right != cell) {
            const Array01343a80<Piece00b66bf0 *> &others = values1c0[right];
            const int otherCount = others.size();
            for (int j = 0; j < otherCount; ++j)
                FUN_00b668e0(piece, others.at(j));
        }

        const int below = cellAt(piece->position.x, piece->position.y + reach);
        if (below != cell) {
            const Array01343a80<Piece00b66bf0 *> &others = values1c0[below];
            const int otherCount = others.size();
            for (int j = 0; j < otherCount; ++j)
                FUN_00b668e0(piece, others.at(j));
        }

        if (piece->nearest.piece) {
            const Point0139c660 &way = piece->nearest.way;
            const float scale = 1.0f / sqrtf(way.x * way.x + way.y * way.y);
            piece->unknown20.x += way.x * scale * 100.0f;
            piece->unknown20.y += way.y * scale * 100.0f;
        }
    }
}
