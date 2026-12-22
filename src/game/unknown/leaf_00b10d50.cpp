/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_guide00b10ec0.h"
#include "tlg_types.h"
#include "tlg_game_object016b1c18.h"

/* derived names: a condition FUN_00b10ec0 registers in its table (lea at
 * 0xb1235c), taking no parameters and returning a bool in al: whether the int
 * at +0x5cc of the object the pointer at 0x58325c0 holds and the int at +0x2d4
 * of the record at +0x38 of the record at +0x108 of the object the pointer at
 * 0x57c9390 holds are both nonzero. The objects' other fields are not traced. */
struct Object058325c0 { /* derived name */
    u8 unknown0[0x5cc];
    int unknown5cc;
};

extern Object058325c0 *D_58325c0;

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

bool Guide00b10ec0::FUN_00b10d50() /* derived name */
{
    if (D_58325c0->unknown5cc != 0 &&
        D_57c9390->unknown108->GameProgress.get()->HaveColorSpray != 0)
        return true;
    return false;
}
