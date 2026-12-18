/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1ee8.h"

/* derived name: the constructor, out of line in the class's unit (no copy of
 * it is left in the executable): the base with the kind 1, the half size
 * (1, 1, 1, 0.0001: the pool vector at 0x1545440) and the bounds of the box
 * about the origin, the lower corner the half size's x, y and z negated with
 * its w, the upper corner the half size (0xcf848e to 0xcf84c0 in the creator
 * FUN_00cf8300, where the link inlines it) */
Object016d1ee8::Object016d1ee8(const Name &name)
    : Object016b9ba0(name, 1), halfSize(1.0f, 1.0f, 1.0f, 0.0001f)
{
    unknown90 = -halfSize.v[0];
    unknown94 = -halfSize.v[1];
    unknown98 = -halfSize.v[2];
    unknown9c = halfSize.v[3];
    unknowna0 = Float4(halfSize.v[0], halfSize.v[1], halfSize.v[2], halfSize.v[3]);
}
