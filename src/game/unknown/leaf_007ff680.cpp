/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

/* derived names: the record at +0x40 of the object the pointer at
 * 0x57c9390 holds, seen from here: flags at +0x194 (bits 1 and 2 tested)
 * and +0x198 (bit 0 set) */
struct Record057c9390_40 { /* derived name */
    u8 unknown0[0x194];
    u32 flags194; /* +0x194 */
    u32 flags198; /* +0x198 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0x40];
    Record057c9390_40 *unknown40; /* +0x40 */
};

extern Object057c9390 *D_57c9390;

// NONMATCHING: the two arrays of references at +0x330 and +0x348 emptied in line (clear(), cost 320 under the hint's 325); the base calls its copies FUN_008056c0 and FUN_00805800 (every one of the 18 copies of that body has two or more call sites: the clear() not inlined at stage 1 and inlined at the link only into a single site, a header-wide question; making clear() out of line changed 43 matched rows, round 804D)
void Object016ae1c0::FUN_007ff680() /* derived name */
{
    Record057c9390_40 *record = D_57c9390->unknown40;
    if (record->flags194 & 6)
        record->flags198 |= 1;
    references330.clear();
    references348.clear();
    names360.clear(0);
    names378.clear(0);
    FUN_00804850();
    FUN_00804c70();
    names378.clear(0);
    names390.clear(0);
    unknown320 = 0;
    unknown328 = 0;
    unknown408 = 1;
    name26c = Name("reset");
    flags3c4 = 0;
    flags3c8 = 0;
}
