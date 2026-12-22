/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_directionto.h"
#include "tlg_game_object00774560.h"
#include "tlg_math.h"

/* derived names: an object with a line of points at +0x118 (16 bytes each,
 * the count at +0x120) and the line's length at +0x1f0, read by
 * FUN_0029dd30, FUN_0029deb0 and FUN_002d8800 (callers FUN_0029e630,
 * FUN_0029e940, FUN_002ca480, FUN_00301ea0). Only those fields are traced. */
struct Line0029dd30 /* derived name */
{
    u8 unknown0[0x118];
    Array05943280<Float4A> points; /* +0x118 */
    u8 unknown130[0xc0];
    float length1f0; /* +0x1f0 */

    /* the point of an index (an int: `movsxd` of the unsigned index) */
    const Float4A &vertex(int index) const /* derived name */
    {
        return points.begin()[index];
    }

    void pointAt(Float4A &point, float distance) const;           /* derived name */
    int directionAt(Float4A &direction, float distance) const;    /* derived name */
    void distanceTo(const Float4A &point, float &distance) const; /* derived name */
};

/* derived name: FUN_0029dd30: the point a distance along the line (kept to
 * the line's length): the first point at 0, the last at the length, else the
 * segment the distance ends in and the point that far along it (the
 * segment's direction scaled by 1 / its length unless it is shorter than
 * 1e-5, the start's w); nothing for a line of fewer than two points */
void Line0029dd30::pointAt(Float4A &point, float distance) const
{
    float clamped = length1f0 < distance ? length1f0 : distance;
    if (clamped == 0.0f) {
        point = vertex(0);
        return;
    }
    if (length1f0 == clamped) {
        point = vertex(points.size() - 1);
        return;
    }
    for (unsigned i = 1; i < points.size(); ++i) {
        const Float4A from = vertex(i - 1);
        const Float4A to = vertex(i);
        const Vector0077bac0 step(to.x - from.x, to.y - from.y, to.z - from.z);
        const float lengthSquared = step.x * step.x + step.y * step.y + step.z * step.z;
        const float length = sqrtf(lengthSquared);
        if (length >= distance) {
            const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / length : 0.0f;
            const Vector0077bac0 offset(step.x * distance * scale, step.y * distance * scale,
                                        step.z * distance * scale);
            point = from + offset;
            return;
        }
        distance -= length;
    }
}

/* derived name: FUN_0029e080: the direction of the line a distance along it
 * (kept to the line's length): of the first segment at 0, of the last at the
 * length, else of the segment the distance ends in; made unit (scaled by 1 /
 * its length unless it is shorter than 1e-5), the segment end's w.
 * 0 when the segment has no length (or the line fewer than two points), else
 * 1 (callers test `cmp eax, 1`) */
int Line0029dd30::directionAt(Float4A &direction, float distance) const
{
    const float clamped = length1f0 < distance ? length1f0 : distance;
    Float4A from(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A to(0.0f, 0.0f, 0.0f, 0.0f);
    if (clamped == 0.0f) {
        from = vertex(0);
        to = vertex(1);
    } else if (length1f0 == clamped) {
        from = vertex(points.size() - 2);
        to = vertex(points.size() - 1);
    } else {
        for (unsigned i = 1; i < points.size(); ++i) {
            from = vertex(i - 1);
            to = vertex(i);
            const Vector0077bac0 step(to.x - from.x, to.y - from.y, to.z - from.z);
            const float length = sqrtf(step.x * step.x + step.y * step.y + step.z * step.z);
            if (length >= distance)
                break;
            distance -= length;
        }
    }
    if (from.x == to.x && from.y == to.y && from.z == to.z)
        return 0;
    direction = directionTo(from, to);
    return 1;
}

/* derived name: FUN_0029deb0: how far along the line its point nearest to
 * `point` lies (the sum of the segments' lengths up to it); 0 for a line of
 * fewer than two points or when the first point is the nearest */
void Line0029dd30::distanceTo(const Float4A &point, float &distance) const
{
    unsigned i;
    const unsigned count = points.size();
    const float firstX = point.x - vertex(0).x;
    const float firstY = point.y - vertex(0).y;
    const float firstZ = point.z - vertex(0).z;
    distance = 0.0f;
    if (count < 2)
        return;
    float nearestLength = sqrtf(firstX * firstX + firstY * firstY + firstZ * firstZ);
    unsigned nearest = 0;
    for (i = 1; i < count; ++i) {
        const float x = vertex(i).x - point.x;
        const float y = vertex(i).y - point.y;
        const float z = vertex(i).z - point.z;
        const float length = sqrtf(x * x + y * y + z * z);
        if (nearestLength > length) {
            nearestLength = length;
            nearest = i;
        }
    }
    for (i = 1; i < nearest; ++i) {
        const float x = vertex(i).x - vertex(i - 1).x;
        const float y = vertex(i).y - vertex(i - 1).y;
        const float z = vertex(i).z - vertex(i - 1).z;
        distance += sqrtf(x * x + y * y + z * z);
    }
}
