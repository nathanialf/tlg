/* src/include/tlg_game_segment0135ead0.h: the segment of an Object016cb318
 * set in the file's own VECTOR_W, for the files that hold one (game region;
 * docs/TARGETS.md). Every name here is derived.
 *
 * Included only by files that include tlg_game_vector.h already, as
 * tlg_game_jointpoint.h is: the functions are static, so each file's copy
 * reads that file's VECTOR_W. */
#ifndef TLG_GAME_SEGMENT0135EAD0_H
#define TLG_GAME_SEGMENT0135EAD0_H

#include "tlg_math.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_vector.h"

/* derived names: sets the drawer's segment, colour and kind (1418 bytes,
 * not written): the three vectors copied whole by aligned moves (0x135ec88
 * to 0x135ecb5), the kind kept at +0x1c0, the counted object swapped into
 * +0x1c8. The drawer is a camera's Object016cb318 (one of two in
 * FUN_00719c40's object, +0x2700 and +0x2900; the third at +0x530 of
 * PointingCamera), its sphere at +0x1e0 (tlg_game_object0135e680.h) */
void FUN_0135ead0(Object016cb318 *drawer, const Float4A &from, const Float4A &to,
                  const Float4A &colour, int kind, void *owner, int unknown,
                  int unknown2); /* derived name */

/* derived name: the drawer's segment set in this file's VECTOR_W, taken as
 * four plain floats and made the aligned vector the function asks for (both
 * 64-bit halves read, then the four stores: 0x691747, 0x725fee and
 * 0x726011; its slot lies above the two ends', which the caller makes) */
static inline void setSegment(Object016cb318 *drawer, const Float4A &from, const Float4A &to,
                              int kind, void *owner, int unknown2) /* derived name */
{
    FUN_0135ead0(drawer, from, to, Float4(VECTOR_W), kind, owner, 0, unknown2);
}

#endif
