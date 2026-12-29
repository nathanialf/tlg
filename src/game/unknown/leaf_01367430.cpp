/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_entry01367430.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_007253f0.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_5816ca0;

/* derived names: the member at +0x5120 of the objects FUN_007189f0 and
 * FUN_00733470 reset: three entries from +0x60. Class unknown. */
struct Object01367430 { /* derived name */
    u8 unknown0[0x60];
    Entry01367430 entries[3]; /* +0x60 */

    void reset(); /* derived name */
};

/* derived name: each entry's points the w axis, its distances the largest
 * float, the int at +0x44 -1 and the rest cleared */
void Object01367430::reset()
{
    for (int i = 0; i < 3; ++i) {
        Entry01367430 &entry = entries[i];
        entry.point0 = Float4A(D_5816ca0);
        entry.point10 = Float4A(D_5816ca0);
        entry.point20 = Float4A(D_5816ca0);
        entry.unknown30 = 0;
        entry.distance34 = FLT_MAX;
        entry.distance38 = FLT_MAX;
        entry.distance3c = FLT_MAX;
        entry.unknown44 = -1;
        entry.unknown48 = 0;
        entry.unknown50 = 0;
        entry.unknown58 = 0;
    }
}
