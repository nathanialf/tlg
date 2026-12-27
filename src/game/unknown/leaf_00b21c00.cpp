/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b54b8.h"

/* the modifier's simulation set up again where the grid kept its size, made anew where it did not or
 * where there is none; false for a grid without cells */
bool FUN_00b21c00(Object01392d50 **simulation, Object016b54b8 *modifier, bool resized)
{
    if (*simulation) {
        if (!resized) {
            (*simulation)->FUN_00b240a0(modifier, false);
            return true;
        }
        delete *simulation;
        *simulation = 0;
        *simulation = new Object01392d50;
        if (modifier->unknown54 * modifier->unknown58 == 0)
            return false;
        (*simulation)->FUN_00b240a0(modifier, true);
        return true;
    }
    *simulation = new Object01392d50;
    if (modifier->unknown54 * modifier->unknown58 == 0)
        return false;
    (*simulation)->FUN_00b240a0(modifier, true);
    return true;
}
