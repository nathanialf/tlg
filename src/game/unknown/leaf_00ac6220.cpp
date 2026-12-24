/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00abf490.h"

/* derived names: slot 2 of a soldier AI mode, slot 2 of the vtable at
 * 0x16b3730 (its pointer at 0x16b3750), the vtable stored by FUN_00abf490
 * (slot 3 returns the mode's id, "AIMODE_SOL_Init": leaf_00ac7410.cpp): when
 * the int at +0x480 of the owner's (+0x8) record at +0x0 is set, returns the
 * owner's pointer at +0x70; otherwise, when the record's int at +0x90 is 0,
 * the byte at +0x1e6 of the object at +0x900 of the record at +0x38 of the
 * object the pointer at 0x57c9390 holds is 0 and the mode's int at +0x24 is
 * 4, what FUN_00abf840 returns for the owner; else null. The types are not
 * traced beyond these fields. Class and method unknown. */
struct Record00ac6220 { /* derived name */
    u8 unknown0[0x90];
    int unknown90;
    u8 unknown94[0x480 - 0x94];
    int unknown480;
};

struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x1e6];
    bool unknown1e6;
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Member057c9390_38_900 *unknown900;
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38;
};

extern Object057c9390 *D_57c9390;

struct Mode00ac6220 { /* derived name */
    u8 unknown0[0x8];
    Object00abf490 *unknown8;
    u8 unknown10[0x24 - 0x10];
    int unknown24;
};

// NONMATCHING: 78 bytes for 87. The base calls FUN_00abf840 and returns behind a frame (0xac6270) where this
// jumps to it, and reads the owner's record a second time (0xac623d) ahead of the +0x90 test. The callee's type is
// not the cause: a sibling's slot 2 joins the same call with a loaded pointer and jumps (0xac0fcf). Of the game's
// small functions five keep a last call this way; the two that are rows do it for a returned structure
// (FUN_00db99b0) and a loop made memset (FUN_00cffd00). Round 1290D: with FUN_00abf840's body in the link (mini with
// leaf_00abf750.cpp and func_00503fb0.cpp) the same bytes. Suspected, no witness: an escaped local of stage 1.
State00abf750 *FUN_00ac6220(Mode00ac6220 *self) /* derived name */
{
    Object00abf490 *owner = self->unknown8;
    Record00ac6220 *record = static_cast<Record00ac6220 *>(owner->owner);
    if (record->unknown480 != 0) {
        return owner->unknown70;
    }
    if (record->unknown90 != 0 || D_57c9390->unknown38->unknown900->unknown1e6 ||
        self->unknown24 != 4) {
        return 0;
    }
    return owner->FUN_00abf840();
}
