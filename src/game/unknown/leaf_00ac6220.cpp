/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00abf490.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_soldiers00481ec0.h"

/* derived names: the world as seen from here (leaf_00ac7c90.cpp's view) */
struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Object00481ec0 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;

/* derived names: the mode "AIMODE_SOL_Init" as this function reads it */
struct Mode00ac6220 { /* derived name */
    u8 unknown0[0x8];
    Object00abf490 *holder; /* +0x8 */
    u8 unknown10[0x14];
    int step; /* +0x24: 0 from slot 5 (0xac62d2), 1 to 4 from slot 6 (0xac65ed to 0xac6990) */
};

/* derived names: slot 2 of a soldier AI mode, slot 2 of the vtable at
 * 0x16b3730 (its pointer at 0x16b3750; slot 3 returns the mode's name,
 * "AIMODE_SOL_Init": leaf_00ac7410.cpp): the mode to go to: the last one
 * while the soldier's int at +0x480 is set; else, once the mode's step is 4
 * and the soldier is not suspended nor the soldiers' flag at +0x1e6 set, the
 * one FUN_00abf840 chooses; else null. */
// NONMATCHING: 81 bytes for 87, all alike but the frame and the last call: the base calls
// FUN_00abf840 and returns behind a frame (0xac6270) where this jumps to it. The frame's cause is a
// local whose address one of the tests hands to a function of another file, taken in line at the
// link: a diagnostic with the step's test made so gave the base's 87 bytes (round 2836C, r236d).
// The tests of `suspend` and of +0x1e6 are not it (FUN_00ac7c90 asks both and jumps, 0xac7f2b), nor
// is the callee (FUN_00ac0fa0 jumps to it, 0xac0fcf): the test of +0x480 or that of the step.
// Which, and through what function, is not found.
State00abf750 *FUN_00ac6220(Mode00ac6220 *self) /* derived name */
{
    Object00abf490 *holder = self->holder;
    if (static_cast<const SimpleSoldierAi2Ext *>(holder->owner)->unknown480 != 0) {
        return holder->unknown70;
    }
    if (static_cast<const SimpleSoldierAi2Ext *>(holder->owner)->suspend != 0 ||
        D_57c9390->unknown38->unknown900->unknown1e6 || self->step != 4) {
        return 0;
    }
    return holder->FUN_00abf840();
}
