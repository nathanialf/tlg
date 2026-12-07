/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a00720.h"

/* the base's own array, twelve slots (0x5823c30 to 0x58240b0), defined by
 * func_00a00440.cpp */
extern Slot009f9430 D_5823c30[12];

void FUN_009f9430()
{
    for (int i = 0; i < 12; ++i)
        D_5823c30[i].entry.clear();
}
