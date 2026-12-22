/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pool00908fb0.h"

/* the handle of tlg_game_pool00908fb0.h. It has no address of its own: the
 * link puts it in line at every call */
u32 Pool00908fb0::handleOf(const Element00908fb0 *element) const
{
    if (!element)
        return 0;
    return u32(element - elements) | element->generation << 16;
}
