/* src/include/tlg_game_object0078b6d0.h: the object slot 9 of the vtable
 * at 0x16ad480 (FUN_0078b6d0) and FUN_00785b40 work on (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0078B6D0_H
#define TLG_GAME_OBJECT0078B6D0_H

#include "tlg_types.h"
#include "tlg_simd.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016d21d8.h"

struct State0078b6d0 { /* derived name */
    u8 unknown0[0xc40];
    Vec4 unknownc40;
    Vec4 unknownc50;
};

/* derived names: the record at +0x68 and an array of counted references
 * at +0x6d0 to objects of Object016d21d8's class (FUN_00785b40 sets each
 * back to its constructor's values, then empties the array). Class and
 * methods unknown. */
struct Object0078b6d0 { /* derived name */
    u8 unknown0[0x68];
    State0078b6d0 *unknown68;
    u8 unknown70[0x660];
    Array05943280<Ref00503fb0<Object016d21d8>> elements; /* +0x6d0 */
};

void FUN_00785b40(Object0078b6d0 *self); /* derived name */

#endif
