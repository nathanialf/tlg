/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004b0100 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];

Name D_57d7890;
Name D_57d788c(D_15cb5dd, false);

/* derived name: the constructor of SoldierTarget: the base built from the
 * name, -1 at +0x38, false at +0x3c, the position cleared and the direction
 * this file's z axis. Its readers in other files (0x4b0680, 0x4b173a,
 * 0x4b61c0, 0x4b7dbf) load this file's copy, not their own. */
SoldierTarget::SoldierTarget(const Name &name)
    : Object016b9108(name), kind(-1), hidden(false), position(0.0f, 0.0f, 0.0f, 0.0f),
      direction(lane(VECTOR_Z.v, 0), lane(VECTOR_Z.v, 1), lane(VECTOR_Z.v, 2), lane(VECTOR_Z.v, 3))
{
}

/* slot 8 of 0x16aa0d0 (and of 0x16aa140 and 0x16aa290, which keep it): the
 * position at +0x40 moved by 0.2 of this file's y axis, its fourth
 * component kept, whatever the index */
Float4 SoldierTarget::slot8(int) const
{
    const Float4Data &up = VECTOR_Y.data();
    const float w = position.w;
    const float x = position.x + up.x * 0.2f;
    const float y = position.y + up.y * 0.2f;
    const float z = position.z + up.z * 0.2f;
    Float4 result;
    result.x = x;
    result.y = y;
    result.z = z;
    result.w = w;
    return result;
}

/* every failure before the two flags leaves through one block, and whether
 * they were asked is a value beside their answer (FUN_004b65c0 keeps both: cl
 * and al, 0x4b6742 to 0x4b676c) */
bool SoldierTarget::isHiding() const /* derived name */
{
    if (const GameObjectExt *source = slot5() ? component.get() : 0)
        return hidden || (source->flags5c & 1);
    return false;
}
