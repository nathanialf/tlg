/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_fade013e7030.h"

/* derived names: slot 1 of the vtable at 0x16d2d98 (slot 0 is the library's
 * 0x1af750; no constructor stores it): clamps the count at +0x30 of its
 * second argument to 1 to 4 with the clamp the fading tracks use (the bound
 * on the frame, one load through the select of its address and the count's,
 * 0x13c99e0 to 0x13c99e8). The object itself is not read. */
struct Record013c99b0 { /* derived name */
    u8 unknown0[0x30];
    s32 count; /* +0x30 */
};

class Object013c99b0; /* derived name */

void FUN_013c99b0(Object013c99b0 *, Record013c99b0 *record) /* derived name */
{
    const s32 maxCount = 4;
    record->count = fade013e7030::clamp(record->count, 1, maxCount);
}
