/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be878.h"

/* derived names: slot 2 of the vtable at 0x16be878 (its pointer at
 * 0x16be898), as an int (the bool widened, movzbl) */
int Object016be878::hasConstraint() const
{
    return constraintId.value != 0x7fffffff;
}
