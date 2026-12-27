/* src/include/tlg_game_mode00ac2b90.h: the soldier's mode once it is dead (game region; docs/TARGETS.md). The names are derived. */
#ifndef TLG_GAME_MODE00AC2B90_H
#define TLG_GAME_MODE00AC2B90_H

#include "tlg_game_object00abf490.h"
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: a character the soldiers' list holds at +0x8: where it stands (FUN_00ac2ea0, 0xac30f6 on) */
struct Character00ac2ea0 { /* derived name */
    u8 unknown0[0x50];
    Float4A pos; /* +0x50 */
};

/* derived names: what the object at 0x57c9390 holds at +0x38 and +0x900 (leaf_00ac6280.cpp's chain) */
struct Soldiers057c9390_ac2b90 { /* derived name */
    u8 unknown0[0x8];
    Character00ac2ea0 *unknown8; /* +0x8 */
};

struct Member057c9390_38_ac2b90 { /* derived name */
    u8 unknown0[0x900];
    Soldiers057c9390_ac2b90 *unknown900; /* +0x900 */
};

struct Object057c9390_ac2b90 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38_ac2b90 *unknown38; /* +0x38 */
};

extern Object057c9390_ac2b90 *D_57c9390;

/* derived names: the soldier's mode once it is dead, one of the states FUN_00abf490 builds, as its
 * start (FUN_00ac2b90) writes it and its step (FUN_00ac2ea0) reads it */
struct Mode00ac2b90 { /* derived name */
    u8 unknown0[0x8];
    Object00abf490 *owner; /* +0x8 */
    u8 unknown10[0x4];
    float time;     /* +0x14: since the start (FUN_00ac2ea0, 0xac2f46) */
    bool unknown18; /* +0x18: whether the name at 0x582b6f4 was posted (0xac2f51) */
    float
        unknown1c; /* +0x1c: -1.0f when the mode starts, then the time the motion's +0xa0 was first set (0xac2ff5) */
    bool unknown20; /* +0x20: whether the soldier's end was asked for (0xac2f11) */
};

/* derived name: the soldier the mode acts on, read again at every ask (leaf_00ac6280.cpp) */
static inline SimpleSoldierAi2Ext *soldierOf(const Mode00ac2b90 *self)
{
    return static_cast<SimpleSoldierAi2Ext *>(self->owner->owner);
}

#endif
