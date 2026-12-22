/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"

/* derived name: the character's dynamics whose type has a name
 * (FUN_007d7490 pushes it to the script), null for none */
Object00774560 *Object016ac7c8::FUN_00724ca0(const char *name)
{
    AtomicRef0045c470<Object00774560> found;
    if (!dynamics.find(name, &found))
        return 0;
    return found.get();
}
