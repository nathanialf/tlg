/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_object0134b370.h"

/* derived names: whether the mesh's path from one point ends at the other:
 * false without the mesh at +0x228 or when the mesh does not find the
 * second point (FUN_00441580's search: an Object0134a810 of the point,
 * (0.01, 2, 0.01, 1) and the point at +0x110); else a path is searched from
 * the first to the second (an Object0134b370 with the object's +0x220 and
 * (3, 15, 3, 1) twice), and the answer is whether its last point is within
 * 2 of the found point in height and 0.5 of it on the ground; false for a
 * path of no points. Callers FUN_0044f9e0 (twice) and FUN_00459dc0. */
bool FUN_004417e0(SimpleSoldierAi2Ext *self, const Float4A &from,
                  const Float4A &to) /* derived name */
{
    if (Mesh00912740 *mesh = self->mesh) {
        const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
        Object0134a810 found(to, extent, &self->point110);
        FUN_00912740(mesh, &found);
        if (!found.unknown44Value())
            return false;
        Object0134b370 path(from, to, &self->point110);
        path.unknown38 = self->unknown220;
        path.unknown50 = Float4A(3.0f, 15.0f, 3.0f, 1.0f);
        path.unknown60 = Float4A(3.0f, 15.0f, 3.0f, 1.0f);
        FUN_00912740(self->mesh, &path);
        const int count = path.points().size();
        if (count > 0) {
            const Vec4 &last = path.points().at(count - 1);
            if (fabsf(lane(last, 1) - found.hit.y) > 2.0f)
                return false;
            const float x = found.hit.x - lane(last, 0);
            const float z = found.hit.z - lane(last, 2);
            return sqrtf(x * x + z * z) <= 0.5f;
        }
    }
    return false;
}
