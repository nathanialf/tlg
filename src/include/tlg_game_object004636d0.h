/* src/include/tlg_game_object004636d0.h: an object FUN_004635a0 resets and
 * FUN_004636d0 empties in part (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT004636D0_H
#define TLG_GAME_OBJECT004636D0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a name at +0x24, five arrays of names, bounds kept as
 * infinities, a pointer at +0xd8, a name at +0xe0 and a counted reference
 * at +0xe8 (FUN_004636d0 empties those three: called at 0x432165 and
 * 0x463660), then more state cleared by FUN_004635a0; the rest not traced */
struct Object004636d0 /* derived name */
{
    u8 unknown0[0x24];
    Name name24;                 /* +0x24 */
    Array05943280<Name> names28; /* +0x28 */
    Array05943280<Name> names40; /* +0x40 */
    Array05943280<Name> names58; /* +0x58 */
    Array05943280<Name> names70; /* +0x70 */
    Array05943280<Name> names88; /* +0x88 */
    int unknowna0;               /* +0xa0 */
    int unknowna4;               /* +0xa4 */
    u8 unknowna8[0x4];
    int unknownac;   /* +0xac */
    float unknownb0; /* +0xb0 */
    float unknownb4; /* +0xb4 */
    u8 unknownb8[0x8];
    Float4A unknownc0; /* +0xc0 */
    u8 unknownd0[0x4];
    float unknownd4;                          /* +0xd4 */
    void *unknownd8;                          /* +0xd8 */
    Name namee0;                              /* +0xe0 */
    AtomicRef0045c470<Object016b9108> helde8; /* +0xe8 */
    float unknownf0;                          /* +0xf0 */
    float unknownf4;                          /* +0xf4 */
    int unknownf8;                            /* +0xf8 */
    u16 unknownfc;                            /* +0xfc */
    u8 unknownfe;                             /* +0xfe */
    u8 unknownff;
    void *unknown100; /* +0x100 */
    u8 unknown108[0x88];
    void *unknown190[9]; /* +0x190 */
};

void FUN_004636d0(Object004636d0 *object); /* derived name */

#endif
