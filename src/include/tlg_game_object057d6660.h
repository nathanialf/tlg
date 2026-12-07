/* src/include/tlg_game_object057d6660.h: the object the name at 0x57d6b8c
 * names, of the type the pointer at 0x57d6660 holds (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT057D6660_H
#define TLG_GAME_OBJECT057D6660_H

#include "tlg_game_node.h"

/* derived names: four words at +0x238 (copied whole by FUN_00482180), its
 * time at +0x254 (FUN_00acfac0) and three switches at +0x260 to +0x268
 * (tested against zero by FUN_00482180) */
struct Object057d6660 : Object016b9108 { /* derived name */
    u8 unknown24[0x214];
    u32 unknown238[4]; /* +0x238 */
    u8 unknown248[0xc];
    float unknown254; /* +0x254 */
    u8 unknown258[0x8];
    int unknown260; /* +0x260 */
    int unknown264; /* +0x264 */
    int unknown268; /* +0x268 */
};

static_assert(__builtin_offsetof(Object057d6660, unknown238) == 0x238, "Object057d6660 layout");
static_assert(__builtin_offsetof(Object057d6660, unknown254) == 0x254, "Object057d6660 layout");
static_assert(__builtin_offsetof(Object057d6660, unknown268) == 0x268, "Object057d6660 layout");

#endif
