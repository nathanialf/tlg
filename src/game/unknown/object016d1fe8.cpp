/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1fe8.h"

/* derived name: the constructor, out of line in the class's unit (no copy of
 * its own in the executable: the link inlines it in the creator FUN_00cfa710):
 * Object016b9ba0's part with the kind 3, the three fields, then the bounds of
 * a cylinder of radius and half height 1 */
Object016d1fe8::Object016d1fe8(const Name &name)
    : Object016b9ba0(name, 3), halfHeight(1.0f), radius(1.0f), tesselation(16)
{
    unknown90 = -1.0f;
    unknown94 = -1.0f;
    unknown98 = -1.0f;
    unknown9c = 1.0f;
    unknowna0 = Float4(1.0f, 1.0f, 1.0f, 1.0f);
}
