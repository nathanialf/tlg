/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_joint01403320.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: turns a frame of an array toward a point: the rotation's
 * axis, the direction to the point (its w the point's) made unit length where
 * it is not shorter than 1e-5, the turn between them, the rotation multiplied
 * by it. One of 18 byte-identical functions (0x1403320, 0x1405040, ...
 * 0x1495200), each called by its neighbours. The frames are an entry's
 * Frame016c1128 frames (FUN_01402e30 hands the entry's start at 0x14032a9
 * and 0x14032e2; FUN_010f1150 a record's at 0x10f1759), the stride 32
 * (`shl rbx, 5` at 0x1403344); the point is taken by value: each caller
 * copies a frame's position whole into a 16-byte aligned slot just before
 * the call (`vmovaps [rbp-0xa0]` at 0x14032ad, `[rbp-0xf0]` at 0x10f175d) */
void FUN_01403320(Frame016c1128 *frames, unsigned index, Position01403320 target)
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
