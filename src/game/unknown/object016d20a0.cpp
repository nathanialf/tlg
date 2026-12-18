/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d20a0.h"

/* derived name: the constructor, out of line in the class's unit (no copy of
 * it is left in the executable): the base with the kind 0, the radius 1 and
 * the bounds of the sphere about the origin (0xcfe49d to 0xcfe4e3 in the
 * creator FUN_00cfe310, where the link inlines it) */
Object016d20a0::Object016d20a0(const Name &name) : Object016b9ba0(name, 0), radius(1.0f)
{
    unknown90 = -radius;
    unknown94 = -radius;
    unknown98 = -radius;
    unknown9c = 1.0f;
    unknowna0 = Float4(radius, radius, radius, 1.0f);
}
