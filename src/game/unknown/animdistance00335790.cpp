/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_name.h"

/* derived name: the distance an animation covers: nothing works it out, and
 * what is returned has no value (its one caller adds an unset register,
 * 0x335980 in FUN_00335790). The executable keeps no copy of it. */
float animDistance(const CharacterAnimationExt *, const Name &, long)
{
    float distance;
    return distance;
}
