/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6dc8.h"

/* derived names: passes the pointer at +0x48 of the record at +0x58 of the
 * object the pointer at 0x57c9390 holds and the object itself to FUN_00b46ed0,
 * a tail call; slot 8 of the vtable at 0x16b6dc8 (its pointer at 0x16b6e18),
 * stored by FUN_00b7dea0 and five more; slot 8 of the vtable at 0x16b6e28 (its
 * pointer at 0x16b6e78), stored by FUN_00b7ff00; slot 8 of the vtable at
 * 0x16b6e88 (its pointer at 0x16b6ed8), stored by FUN_00b80e50; slot 8 of the
 * vtable at 0x16b6ee8 (its pointer at 0x16b6f38), stored by FUN_00b81ae0. The
 * callee keeps its second argument (a store of rsi in its frame). Object016b6dc8's
 * slot 8 (its slot 7, FUN_00b7fec0, passes the same list to FUN_00b46d00); the
 * callee is in leaf_00b470a0.cpp. */
struct Member057c9390_58_48; /* derived name */

struct Member057c9390_58 { /* derived name */
    u8 unknown0[0x48];
    Member057c9390_58_48 *unknown48;
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x58];
    Member057c9390_58 *unknown58;
};

extern Object057c9390 *D_57c9390;

void FUN_00b46ed0(Member057c9390_58_48 *member, Object016b6dc8 *object); /* derived name */

void Object016b6dc8::slot8()
{
    FUN_00b46ed0(D_57c9390->unknown58->unknown48, this);
}
