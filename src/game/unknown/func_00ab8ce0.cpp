/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_00ab8ce0 is this file's static initializer. It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the file's own float: the sine of 55
 * degrees, through _FSin at start-up (func_003a6fc0.cpp's last object).
 * FUN_00ab2fb0 reads it. */

static const float D_582aa40 = sin(0.9599311f);

/* derived name: whether a line of points turns by more than 45 degrees at its
 * last point on the way to `target`; then `out` is a point that rounds the
 * corner: half way between the middle of the last segment carried on from the
 * point before the last and the middle of the way to `target`. Its w is the
 * point before the last's (0xab91e5). FUN_00ab2fb0 calls it five times
 * (0xab35ea, 0xab3b2d, 0xab4068, 0xab44fd, 0xab48d0) and appends the point. */
// NONMATCHING: FUN_00ab8e30 is 1,131 bytes for 1,130, 166 of 236 instructions equal (round 2880S): the base
// adds the tail's terms in the order written (0xab922a to 0xab9252: before, toward, last), here the two scaled
// directions are added to each other first; and it loads last's w with its x, y and z (0xab8eba).
int FUN_00ab8e30(const Float4A *points, u32 count, const Float4A &target, Float4A *out)
{
    if (count < 2)
        return 0;
    const Float4A &last = points[int(count - 1)];
    const Float4A &before = points[int(count - 2)];
    const Float4A segment = last - before;
    const float segmentLength = lengthOf(segment);
    const Float4A along = normalized(segment);
    const Float4A way = target - last;
    const float wayLength = lengthOf(way);
    const Float4A toward = normalized(way);
    float cosine = toward.x * along.x + toward.y * along.y + toward.z * along.z;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    const float angle =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    if (angle > 45.0f) {
        *out =
            (before + along * (segmentLength * 0.5f) + toward * (wayLength * 0.5f) + last) * 0.5f;
        return 1;
    }
    return 0;
}
