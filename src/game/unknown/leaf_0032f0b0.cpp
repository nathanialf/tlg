/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8650.h"

/* derived name: the object's state put back: the ints cleared, the two
 * vectors zeroed, the array at +0x2618 emptied (its count only), -1 and
 * the member at +0x2640 reset (its reference at +0x26d8 emptied by
 * compare-and-swap). Called by FUN_00301810, FUN_003073c0 and
 * FUN_0032f430 (a jump at its end). */
void Object016a8650::reset()
{
    unknown24 = 0;
    unknown2c = 0;
    unknown38 = 0;
    unknown3c = 0;
    unknown44 = 0;
    unknown48 = 0;
    unknown70 = 0;
    unknown74 = 0;
    unknown78 = 0;
    unknown80 = 0;
    unknownA0.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknownB0 = -1;
    unknown2610 = 0;
    points2618.removeAll();
    unknown2630 = 0;
    unknownD0 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    unknownE0 = 0;
    member2640.reset();
}
