/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_joint01403320.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: turns a joint toward a point: FUN_01403320's bytes at
 * another address (leaf_01403320.cpp has the reading), one of that
 * function's 18 copies. */
void FUN_01471a20(Frame016c1128 *frames, unsigned index, Position01403320 target)
{
    Frame016c1128 &frame = frames[index];
    Float4 forward;
    setAxis(forward, axisX(frame.unknown10.xyzw));
    Float4 direction(target.x - frame.unknown0.x, target.y - frame.unknown0.y,
                     target.z - frame.unknown0.z, target.w);
    float length =
        sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    if (length >= 1e-5f) {
        const float scale = 1.0f / length;
        const float x = scale * direction.x, y = scale * direction.y, z = scale * direction.z;
        direction.x = x;
        direction.y = y;
        direction.z = z;
        Float4A turn;
        FUN_01401f60(&turn, &forward, direction);
        FUN_013cf1d0(&frame.unknown10.xyzw, turn);
    }
}
