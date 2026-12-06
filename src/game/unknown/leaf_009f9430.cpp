/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a00720.h"

/* derived name: one 0x60-byte slot of the array at 0x5823c30, its entry at
 * +0x0 (the rest of the slot is not traced) */
struct Slot009f9430 {    /* derived name */
    Entry00a00720 entry; /* +0x0 */
    u8 unknown18[0x48];
};

/* the base's own array, twelve slots (0x5823c30 to 0x58240b0) */
extern Slot009f9430 D_5823c30[12];

void FUN_009f9430()
{
    for (int i = 0; i < 12; ++i)
        D_5823c30[i].entry.clear();
}
