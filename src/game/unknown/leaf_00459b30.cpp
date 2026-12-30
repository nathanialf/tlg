/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object00459a00.h"
#include "tlg_game_object0134b370.h"

/* derived names: the point the mesh's path toward a point ends at, and
 * whether that is the point (FUN_004417e0's test: the mesh finds the point
 * the path starts from, and the path's last point is within 2 of the found
 * one in height and 0.5 of it on the ground): the path is searched from
 * `to` to `from` whether the mesh found `from` or not, and its last point
 * is handed back; without the mesh at +0x228 or for a path of no points
 * `to` itself is handed back and the answer is false. Callers FUN_0044f9e0
 * and FUN_00459dc0. */
bool FUN_00459b30(SimpleSoldierAi2Ext *self, Vec4 *end, const Float4A &to,
                  const Float4A &from) /* derived name */
{
    if (Mesh00912740 *mesh = self->mesh) {
        const Float4A extent(0.01f, 2.0f, 0.01f, 1.0f);
        Object0134a810 found(from, extent, &self->point110);
        FUN_00912740(mesh, &found);
        const int reached = found.unknown44Value();
        Object0134b370 path(to, from, &self->point110);
        path.unknown38 = self->unknown220;
        path.unknown50 = Float4A(3.0f, 15.0f, 3.0f, 1.0f);
        path.unknown60 = Float4A(3.0f, 15.0f, 3.0f, 1.0f);
        FUN_00912740(self->mesh, &path);
        const int count = path.points().size();
        if (count > 0) {
            const Vector4 &last = path.points().at(count - 1);
            *end = last.v;
            if (!reached)
                return false;
            if (fabsf(lane(last.v, 1) - found.hit[1]) > 2.0f)
                return false;
            const float x = found.hit[0] - lane(last.v, 0);
            const float z = found.hit[2] - lane(last.v, 2);
            return sqrtf(x * x + z * z) <= 0.5f;
        }
    }
    *end = _mm_load_ps(&to.x);
    return false;
}
