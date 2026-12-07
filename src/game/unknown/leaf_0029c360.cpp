/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7be0.h"

/* FUN_0029c360, the complete destructor (tlg_game_object016a7be0.h): the
 * reference at +0x238 emptied by compare-and-swap, the arrays at +0x118
 * and +0x148 to +0x1d8 emptied with their blocks given back, the entries
 * at +0x220 deleted from the front, each taken out of the array after it
 * (the rest moved down), then the members released, last first, and
 * Object016b9108's body. FUN_0029ce60, slot 1, is the deleting one. */
Object016a7be0::~Object016a7be0()
{
    Ai2SurfaceAbstractExt.clear();
    vectors118.clear();
    values148.clear();
    values160.clear();
    values178.clear();
    values190.clear();
    values1a8.clear();
    levels1c0.clear();
    levels1d8.clear();
    while (entries220.size()) {
        delete entries220[0];
        entries220.removeAt(0);
    }
}
