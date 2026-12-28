/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_float4a_sums.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016a8e30.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_request00912740.h"

/* derived names: the walls along a path: from `from` to `to` ahead of its
 * current point, each `step`, a ray of `rayLength` along the path's direction
 * there is asked for on the navigation mesh; the point, the direction, the
 * distance and the length the ray got are added to `samples`. It ends where
 * the points end. Its caller FUN_003d7650 gives scanWallRayLength, 0, FrontRest
 * up to 18 and scanWallStep (0x3d76ba to 0x3d76dc) */
void FUN_005229a0(Object016ab1d8 *path, Array01343a80<WallSample005229a0> *samples, float rayLength,
                  float from, float to, float step)
{
    float offset;
    PathPoint0051b980 *point = pointAlong(path->unknown270, from + path->unknown278, offset);
    if (!point)
        return;
    for (float along = from; along < to; along += step) {
        const PathPoint0051b980 at = FUN_0051e210(path, point, offset, 1);
        Object016c7368 line(at.point, at.point + at.direction30 * rayLength);
        FUN_00912740(static_cast<Mesh00912740 *>(path->Navmesh.get()), &line);
        WallSample005229a0 *sample = samples->append();
        sample->position = at.point;
        sample->direction = at.direction30;
        sample->along = along;
        sample->length = (line.found ? line.hitTime : 1.0f) * rayLength;
        float left = step;
        while (left > 0.0f) {
            const float rest = point->length10 - offset;
            if (left < rest) {
                offset += left;
                break;
            }
            point = static_cast<PathPoint0051b980 *>(point->next0);
            left -= rest;
            offset = 0.0f;
            if (!point)
                return;
        }
    }
}
