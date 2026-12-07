/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived name: the position `distance` along the condor's path at +0x570
 * (FUN_0051e210's pose at the point the lengths walk finds), or at the
 * path's FrontRest when that pose's +0x10 is below 0; 0 without a path,
 * else 1. Called twice by FUN_00373310 (`test eax, eax` after each). */
// NONMATCHING: 90/184 in a mini with func_00503fb0.cpp and func_00c14bc0.cpp, 755 bytes = 755
// (4 compiles; the pose's copy skips its padding through PathVector0051e210's own assignment).
// Left: the distance copied to xmm2 at the entry (`mov r14, rsi; vmovaps xmm2, xmm0`) and
// FrontRest's load before the second walk's head load; the base reads the position through a phi
// of two `lea rax, [rbp-0x50]` (the read after the join folded from one load per arm), here one
// read after the join
int FUN_003787b0(Object016a8430 *self, Float4A *position, float distance) /* derived name */
{
    Object016ab1d8 *path = self->path570().get();
    if (!path)
        return 0;
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(distance, offset);
    PathPose0051e210 pose = FUN_0051e210(path, point, offset, distance >= 0.0f);
    if (pose.unknown10 < 0.0f) {
        point = path->pointAtLength(path->FrontRest, offset);
        pose = FUN_0051e210(path, point, offset, path->FrontRest >= 0.0f);
    }
    *position = pose.position.value;
    return 1;
}
