/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_treasure.h"

void FUN_00850590(); /* derived name */

/* a name of the table compared with an index (the element's index read and
 * compared with the argument: `cmp [rbx+rcx*4], esi` at 0xa1c752) */
static inline bool operator==(const Name &name, unsigned index)
{
    return name.index == index;
}

/* derived names: the name taken out of the treasure state's names at +0x50
 * when they hold it (searched twice: the found test, then the removal's own
 * search), and FUN_00850590 run after it, as a tail call; nothing done when
 * it is not there */
void FUN_00a1c730(Object016ce308 *state, unsigned name)
{
    if (state->equipTreasures.indexOf(name) >= 0) {
        state->equipTreasures.removeAt(state->equipTreasures.indexOf(name));
        FUN_00850590();
    }
}
