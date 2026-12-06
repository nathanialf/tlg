/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the target moved toward the point about the centre (not
 * written; the result is a copy of the centre when the point lies on it
 * within 1e-10 per axis, 0x11ca67b) */
void FUN_011ca600(Float4A *result, const Float4A &centre, const Float4A &point); /* derived name */

/* derived names: a point held on a sphere about the centre, toward the
 * target: the target moved by FUN_011ca600, refused when it moved farther
 * than the radius or not at all; else the point keeps its distance from the
 * centre and takes the direction from the centre to the target pushed out
 * to the radius, with the centre's w (caller FUN_011c30b0). */
// NONMATCHING: 47/127, 546 bytes against 542 (2 compiles): the same blocks and operations, but the
// first block loads y's pair before x's (the base loads target and moved lane by lane in order) and
// every register after differs; the sums keep the product first (prod + target) where the base's
// add reads the target first
int FUN_011ca3e0(Float4A *point, const Float4A &centre, const Float4A &target,
                 float radius) /* derived name */
{
    Float4A moved;
    moved = target;
    FUN_011ca600(&moved, centre, *point);
    float dx = moved.x - target.x;
    float dy = moved.y - target.y;
    float dz = moved.z - target.z;
    const float distanceSq = dx * dx + dy * dy + dz * dz;
    if (distanceSq > radius * radius)
        return 0;
    if (distanceSq < 1e-10f)
        return 0;
    const float scale = radius / sqrtf(distanceSq);
    float ex = target.x + dx * scale - centre.x;
    float ey = target.y + dy * scale - centre.y;
    float ez = target.z + dz * scale - centre.z;
    const float length = sqrtf(ex * ex + ey * ey + ez * ez);
    if (length > 1e-10f) {
        const float inverse = 1.0f / length;
        ex = inverse * ex;
        ey = inverse * ey;
        ez = inverse * ez;
    }
    const float rx = point->x - centre.x;
    const float ry = point->y - centre.y;
    const float rz = point->z - centre.z;
    const float distance = sqrtf(rx * rx + ry * ry + rz * rz);
    point->x = distance * ex + centre.x;
    point->y = distance * ey + centre.y;
    point->z = distance * ez + centre.z;
    point->w = centre.w;
    return 1;
}
