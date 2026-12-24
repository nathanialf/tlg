/* src/include/tlg_game_record0020c3c0.h: what a section of a mesh keeps for each of its points
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD0020C3C0_H
#define TLG_GAME_RECORD0020C3C0_H

#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: eight 16-byte aligned points copied lane by lane, then a vector in one aligned
 * move (FUN_0020c3c0, the append of an array of them); made by FUN_01343ce0 of a point and a
 * rotation (0x133cfc7). The fields are not traced */
struct Record0020c3c0 { /* derived name */
    Float4A unknown0;   /* +0x0 */
    Float4A unknown10;  /* +0x10 */
    Float4A unknown20;  /* +0x20 */
    Float4A unknown30;  /* +0x30 */
    Float4A unknown40;  /* +0x40 */
    Float4A unknown50;  /* +0x50 */
    Float4A unknown60;  /* +0x60 */
    Float4A unknown70;  /* +0x70 */
    Vec4 unknown80;     /* +0x80 */
};

/* the record of a turned shape at a point; not written. What the two floats are is not traced. Its
 * three callers hand over the addresses of both (0x207e9f and 0x207ea3, 0x133cfb9 and 0x133cfc1,
 * 0x133d7bb and 0x133d7cd) */
void FUN_01343ce0(Record0020c3c0 *record, const Float4A &position, const Float4A &rotation, float x,
                  float y); /* derived name */

#endif
