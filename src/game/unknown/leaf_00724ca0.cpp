/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"

// NONMATCHING: the table's find is not inlined here (it costs more than the hint allows with two callers, here and
// FUN_00404620, which the base inlines in both); its lock's wait loop is D88's open class (pushfq) either way
Object016b9108 *Character00724ca0::FUN_00724ca0(const char *name)
{
    return kept.find(name);
}
