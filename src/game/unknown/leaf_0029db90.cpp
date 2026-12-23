/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: whether a float's bits are a NaN's: the mantissa not zero
 * (asked first, 0x29daee and 0x29dc5d; the other files' tests found ask the
 * exponent first), then the exponent all ones */
static inline bool isNaN(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    if ((bits.u & 0x7fffff) != 0 && (bits.u & 0x7f800000) == 0x7f800000)
        return true;
    return false;
}

/* derived name: the length of a line of points, the sum of its segments'
 * (as FUN_0029deb0 sums them). In line in both functions below (0x29da3b to
 * 0x29dae7, 0x29dbae to 0x29dc57) */
static inline float pathLength(const Array01343a80<FieldVector> &points)
{
    unsigned i;
    const unsigned count = points.size();
    float length = 0.0f;
    for (i = 1; i < count; ++i) {
        const float x = points.at(i).v[0] - points.at(i - 1).v[0];
        const float y = points.at(i).v[1] - points.at(i - 1).v[1];
        const float z = points.at(i).v[2] - points.at(i - 1).v[2];
        length += sqrtf(x * x + y * y + z * z);
    }
    return length;
}

/* FUN_0029d610: the points of a path at every floorHeightInterval up to
 * maxDistance or the path's FrontLen, the shorter one, and the point there;
 * nothing for a path no longer than one interval. No points are kept when
 * they are fewer than two or their length is not a number, else bit 0 of
 * the flags is set */
// NONMATCHING: 266/317 aligned, 1431 bytes vs 1399 (round 2350C, p138): the base reads the path's
// current point again at each walk (0x29d760, 0x29d8d9) through two addresses made ahead of the
// loop (0x29d6e9, 0x29d6f1), the build carries its null test from one walk to the next (0x2c1);
// the path is in r12 in the base and in rbx here
void Object016a7be0::samplePath(Object016ab1d8 *path)
{
    if (floorHeightInterval >= path->FrontLen)
        return;
    pathPoints.removeAll();
    pathPoints.reserve(unsigned(maxDistance / floorHeightInterval) + 1);
    const float length = maxDistance < path->FrontLen ? maxDistance : path->FrontLen;
    float offset;
    for (float along = 0.0f; along < length; along += floorHeightInterval) {
        PathPoint0051b980 *point = path->pointAtLength(along, offset);
        pathPoints.push(FUN_0051e210(path, point, offset, along >= 0.0f).position());
    }
    PathPoint0051b980 *point = path->pointAtLength(length, offset);
    pathPoints.push(FUN_0051e210(path, point, offset, length >= 0.0f).position());
    if (pathPoints.size() < 2 || isNaN(pathLength(pathPoints)))
        pathPoints.removeAll();
    else
        flags1fc |= 1;
}

/* FUN_0029db90: a path of two points or more taken over, unless its length
 * is not a number; bit 0 of the flags set */
void Object016a7be0::setPathPoints(const Array01343a80<FieldVector> &points)
{
    if (points.size() < 2 || isNaN(pathLength(points)))
        return;
    pathPoints = points;
    flags1fc |= 1;
}
