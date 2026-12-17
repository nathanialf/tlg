/* src/include/tlg_game_object0042dbe0.h: the objects FUN_0042dbe0 and the
 * slots that run its body work on (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT0042DBE0_H
#define TLG_GAME_OBJECT0042DBE0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_object013d35e0.h"

struct Source0042dbe0; /* derived name */

struct Object0042dbe0 /* derived name */
{
    u8 unknown0[0x28];
    Source0042dbe0 *unknown28; /* +0x28 */
    u8 unknown30[0x20];
    Float4 position; /* +0x50 */
    u8 unknown60[0xa8];
    /* +0x108: a "DebugGeometry" pool made by FUN_002054d0 (the reference
     * it exchanges into), its flags at +0x100 */
    PoolRef01343090<Object016a76f8> pool108;
    Name
        animation; /* +0x110: the running animation's name (derived name, after FUN_0050b280's text) */
    u8 unknown114[0x20];
    int unknown134; /* +0x134: FUN_0050b280 draws the name only when set */
    u8 unknown138[0xa4];
    float jumpSpeed; /* +0x1dc: derived name, after its debug text */
};

/* the slot at +0x108 filled from the pointer at +0x28 (leaf_0042dbe0.cpp) */
void FUN_0042dbe0(Object0042dbe0 *self); /* derived name */

#endif
