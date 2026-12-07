/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived name: the position `distance` along the condor's path at +0x570
 * (FUN_0051e210's pose at the point the lengths walk finds), or at the
 * path's FrontRest when that pose's +0x10 is below 0; 0 without a path,
 * else 1. Called twice by FUN_00373310 (`test eax, eax` after each). */
int FUN_003787b0(Object016a8430 *self, float distance,
                 PathVector0051e210 *position) /* derived name */
{
    Object016ab1d8 *path = self->path570().get();
    if (!path)
        return 0;
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(distance, offset);
    PathPose0051e210 pose = FUN_0051e210(path, point, offset, distance >= 0.0f);
    if (pose.unknown10 < 0.0f) {
        const float rest = path->FrontRest;
        point = path->pointAtLength(rest, offset);
        pose = FUN_0051e210(path, point, offset, rest >= 0.0f);
    }
    *position = pose.position;
    return 1;
}
