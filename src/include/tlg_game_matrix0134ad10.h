/* src/include/tlg_game_matrix0134ad10.h: the matrix of a scaled rotation and
 * a position (leaf_0134ad10.cpp), and the point its callers hand it (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MATRIX0134AD10_H
#define TLG_GAME_MATRIX0134AD10_H

#include "tlg_game_matrix01343890.h"
#include "tlg_math.h"

/* derived name: FUN_01343890 with a scale. The scale stands before the
 * position: FUN_00760bf0 reads it (0x760c28) before it fills the point it
 * hands on (0x760c43 to 0x760c5d). */
void FUN_0134ad10(Matrix01343890 *out, const Float4A &q, float scale, const Float4A &position);

/* derived name: the point at a vector's place, w 1, for the position of
 * FUN_01343890 and FUN_0134ad10: its lanes read by subscript and stored in
 * turn, each a 4-byte load and store (0x760c24 to 0x760c5d; the same at
 * 0xd648ea and 0xd64a0d, a record's +0x40 handed to FUN_01343890) */
inline Float4A pointAt(const Float4A &v) /* derived name */
{
    Float4A point;
    point.x = v[0];
    point.y = v[1];
    point.z = v[2];
    point.w = 1.0f;
    return point;
}

#endif
