/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013cf2c0.h"

/* derived names: slot 5 of the cursor's vtables; also called directly
 * (0xf39850, 0xf7d610, 0x1203d30) */
int Object013cf2c0::slot5(Rows013cf2c0 *rows, u32 mask)
{
    if (slot3()) {
        return 0;
    }
    if (mask && !(source->slot5(index) & mask)) {
        return 0;
    }
    rows->row0 = source->slot1(index);
    rows->row1 = source->slot2(index);
    rows->row2 = source->slot3(index);
    rows->row3 = source->slot4(index);
    return 1;
}
