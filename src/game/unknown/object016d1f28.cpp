/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1f28.h"

/* derived name: the constructor, out of line in the class's unit (no copy of
 * its own in the executable: the link inlines it in the creator FUN_00cf8af0):
 * Object016b9ba0's part with the kind 2, the two fields, then the bounds of a
 * capsule of radius and half height 1 */
Object016d1f28::Object016d1f28(const Name &name)
    : Object016b9ba0(name, 2), halfHeight(1.0f), radius(1.0f)
{
    unknown90 = -1.0f;
    unknown94 = -2.0f;
    unknown98 = -1.0f;
    unknown9c = 1.0f;
    unknowna0 = Float4(1.0f, 2.0f, 1.0f, 1.0f);
}
