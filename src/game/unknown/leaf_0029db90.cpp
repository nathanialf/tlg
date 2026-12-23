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

/* derived name: an array emptied, with room for `size` elements: the room it
 * has is read ahead of the emptying (0x29d654, the count cleared at 0x29d65b,
 * the test at 0x29d671), as in the seven arrays FUN_0029e940 empties the same
 * way (0x29ed53, 0x29edf0 and on to 0x29f0ec) */
template <class T> static inline void emptyWithRoom(Array01343a80<T> &array, unsigned size)
{
    const unsigned room = array.reserved();
    array.removeAll();
    if (room < size)
        array.reserve(size);
}

/* derived name: the point `along` lies on, walked by the points' lengths from
 * `point` ahead (along above 0) or behind it (below 0), `offset` set as
 * Object016ab1d8::pointAtLength() sets it. The sum is handed in, as
 * FUN_00521a80, FUN_0051afa0 and FUN_00517520 hand it to theirs: the address
 * of +0x278 is made beside +0x270's (0x29d6e9, 0x29d6f1), ahead of the test
 * of the point (0x29d76c, 0x29d8e6) */
static inline PathPoint0051b980 *pointAlong(const Object016ab1d8 *path, PathPoint0051b980 *point,
                                            float along, float &offset)
{
    offset = 0.0f;
    if (!point)
        return 0;
    if (along == 0.0f)
        return point;
    if (along > 0.0f) {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
        offset = along + path->tail288->length10;
        return 0;
    }
    along = -along;
    for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
         point = static_cast<PathPoint0051b980 *>(point->previous8)) {
        if (!(along > point->length10)) {
            offset = point->length10 - along;
            return point;
        }
        along -= point->length10;
    }
    offset = along;
    return 0;
}

/* derived name: the path's point at a distance from its current one: the sum
 * made first, then the point read (the address of +0x278 at 0x29d6e9, +0x270's
 * at 0x29d6f1), the sign asked after the walk (0x29d78b, 0x29d91f) */
static inline PathPoint0051b980 pointAt(Object016ab1d8 *path, float distance)
{
    float offset;
    const float along = distance + path->unknown278;
    PathPoint0051b980 *point = pointAlong(path, path->unknown270, along, offset);
    return FUN_0051e210(path, point, offset, distance >= 0.0f);
}

/* FUN_0029d610: the points of a path at every floorHeightInterval up to
 * maxDistance or the path's FrontLen, the shorter one, and the point there;
 * nothing for a path no longer than one interval. No points are kept when
 * they are fewer than two or their length is not a number, else bit 0 of
 * the flags is set */
void Object016a7be0::samplePath(Object016ab1d8 *path)
{
    if (floorHeightInterval >= path->FrontLen)
        return;
    emptyWithRoom(pathPoints, unsigned(maxDistance / floorHeightInterval) + 1);
    const float length = maxDistance < path->FrontLen ? maxDistance : path->FrontLen;
    float along = 0.0f;
    while (along < length) {
        /* a value of its own, the last one below a temporary: each has its
         * place in the frame (0x29d793, 0x29d915) */
        const PathPoint0051b980 pose = pointAt(path, along);
        pathPoints.push(pose.position());
        along += floorHeightInterval;
    }
    pathPoints.push(pointAt(path, length).position());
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
