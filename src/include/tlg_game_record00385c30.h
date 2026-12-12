/* src/include/tlg_game_record00385c30.h: the 64-byte element of the array
 * FUN_003806f0 fills (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_RECORD00385C30_H
#define TLG_GAME_RECORD00385C30_H

#include "tlg_game_array.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the element of an array appended to (0x38377b, FUN_00385c30) and inserted
 * into (FUN_0134e480) by FUN_003806f0: two 16-byte aligned points copied lane by lane, then a
 * vector and an int copied together (the int first, then one aligned vector move); the fields
 * are not traced */
struct Record00385c30 { /* derived name */
    Float4A unknown0;   /* +0x0 */
    Float4A unknown10;  /* +0x10 */
    Vec4 unknown20;     /* +0x20 */
    int unknown30;      /* +0x30 */
};

#endif
