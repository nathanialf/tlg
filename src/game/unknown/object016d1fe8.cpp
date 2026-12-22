/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1fe8.h"

/* derived name: the constructor, out of line in the class's unit (no copy of
 * its own in the executable: the link inlines it in the creator FUN_00cfa710):
 * Object016b9ba0's part with the kind 3, the three fields, then the bounds of
 * a cylinder of radius and half height 1: both fields copies of FLOAT_ONE, as
 * the bounds' w is (five equal words from +0x9c: one 16-byte store and the
 * last, 0xcfa8c6 and 0xcfa8ce) */
Object016d1fe8::Object016d1fe8(const Name &name)
    : Object016b9ba0(name, 3), halfHeight(FLOAT_ONE), radius(FLOAT_ONE), tesselation(16)
{
    setBounds(FieldVector(radius, halfHeight, radius, FLOAT_ONE));
}
