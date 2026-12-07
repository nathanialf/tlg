/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a9a38.h"
#include "tlg_game_value004af700.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the game's record (the pointer at 0x57c9390) as
 * clearTargets sees it: the value at +0x44 of the record at +0x900 of the
 * record at +0x38 (copied as a word, `mov eax, [rax+0x44]`) */
struct Settings004303d0 { /* derived name */
    u8 unknown0[0x44];
    float unknown44; /* +0x44 */
};

struct Record004303d0 { /* derived name */
    u8 unknown0[0x900];
    Settings004303d0 *unknown900; /* +0x900 */
};

struct Game004303d0 { /* derived name */
    u8 unknown0[0x38];
    Record004303d0 *unknown38; /* +0x38 */
};

extern Game004303d0 *D_57c9390;
extern const Name D_57d4f60;          /* derived name: the name of no target */
extern const Value004af700 D_57d4f70; /* derived name: the value +0x1810 is put back to */

/* derived name: FUN_004303d0 (called by FUN_0042f950 and FUN_0045e7a0):
 * the value at +0x17e0 made -infinity, the name at +0x17e4 put back to the
 * name of no target and, when that name is not empty, the value taken from
 * the game's record; the name at +0x17e8 put back too, the array at +0x17f0
 * emptied, the value at +0x1810 put back, and the entries emptied
 * (FUN_004620a0, a tail call) */
// NONMATCHING: 671 bytes for 429 (round 1512B, two compiles): the entries' clear() (FUN_004620a0,
// tail-called by the base) is inlined here: tlg_game_array.h's `inline void clear()` carries the
// inline hint (threshold 325) its 212 bytes fit under; the names, the game's value (tested on the
// global's index, reloaded after the store as the base does) and the arrays' first clear are the
// base's. Lead: how the base's clear of Name entries stays out of line (0x4aaa20 the same body).
void Object016a9a38::clearTargets()
{
    unknown17e0 = -HUGE_VALF;
    name17e4 = D_57d4f60;
    if (D_57d4f60.index != 0)
        unknown17e0 = D_57c9390->unknown38->unknown900->unknown44;
    name17e8 = D_57d4f60;
    array17f0.clear();
    value1810.set(D_57d4f70);
    entries1820.clear();
}
