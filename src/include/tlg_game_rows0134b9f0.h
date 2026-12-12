/* src/include/tlg_game_rows0134b9f0.h: a rotation as four rows of four
 * floats, as FUN_0134b9f0 writes it from a quaternion. Every name here is
 * derived. */
#ifndef TLG_GAME_ROWS0134B9F0_H
#define TLG_GAME_ROWS0134B9F0_H

#include "tlg_math.h"

/* derived names: sixteen floats, four rows (the model func_010ef520.cpp,
 * leaf_005a8050.cpp and leaf_00e6b910.cpp each hold of it), 16-byte
 * aligned: FUN_0134b9f0 writes the last row with one aligned move
 * (`vmovaps [rdi+0x30]`, 0x134bb12) */
struct alignas(16) Rows0134b9f0 { /* derived name */
    Float4Data rows[4];
};

/* derived name: the rotation of a quaternion as four rows (func_00315310.cpp) */
void FUN_0134b9f0(Rows0134b9f0 *rows, const Float4Data &q); /* derived name */

#endif
