/* src/include/tlg_game_unit_x.h: a unit's x axis by value. */
#ifndef TLG_GAME_UNIT_X_H
#define TLG_GAME_UNIT_X_H

#include "tlg_game_vector.h"

/* derived name: the unit's VECTOR_X as four floats by value (oppositeZ() of
 * tlg_game_vector.h without the sign). The constant is read by its own name
 * inside the function, at its 16-byte alignment, so each half is one 64-bit
 * integer before the lanes are used as floats: `mov rax, [X]; vmovd xmm4,
 * eax; shr rax, 0x20; vmovd xmm5, eax` at 0xf545a3, in the six copies of
 * FUN_00f54500 and at 0x10c34c4 in FUN_010c3430. lanes() of
 * tlg_game_rotation.h takes the constant by reference as four-byte aligned
 * floats and reads each lane apart. */
static inline Float4 unitX() /* derived name */
{
    return Float4(VECTOR_X);
}

#endif
