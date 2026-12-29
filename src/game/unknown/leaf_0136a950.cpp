/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_entry01367430.h"
#include "tlg_game_vector.h"

/* derived name: the w axis of func_00751590.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt) */
extern Vector4 D_58171b0;

/* derived names: the member at +0x5120 of the objects FUN_00732d20 and
 * FUN_00742080 reset: an int at +0x40, then three entries from +0x60
 * (FUN_01367430's, with that unit's w axis). Class unknown. */
struct Object0136a950 { /* derived name */
    u8 unknown0[0x40];
    int unknown40; /* +0x40 */
    u8 unknown44[0x1c];
    Entry01367430 entries[3]; /* +0x60 */

    void reset(); /* derived name */
};

/* derived name: the int at +0x40 cleared, then each entry's points the w
 * axis, its distances the largest float, the int at +0x44 -1 and the rest
 * cleared */
void Object0136a950::reset()
{
    unknown40 = 0;
    for (int i = 0; i < 3; ++i) {
        Entry01367430 &entry = entries[i];
        entry.point0 = Float4A(D_58171b0);
        entry.point10 = Float4A(D_58171b0);
        entry.point20 = Float4A(D_58171b0);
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
