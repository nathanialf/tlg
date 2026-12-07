/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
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
 * 1e-10 squared, the start's w); nothing for a line of fewer than two points */
// NONMATCHING: 75/87 at the base's 383 bytes: the start point's three lanes are loaded z, x, y before the loop and copied x, y, z at its latch where the base loads x, y, z and copies z, y, x (the order of the three phis), and the scale's multiplies run x, y, z where the base starts with z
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
    if (points.size() < 2)
        return;
    float fromX = vertex(0).x;
    float fromY = vertex(0).y;
    float fromZ = vertex(0).z;
    for (unsigned i = 1; i < points.size(); ++i) {
        float toX = vertex(i).x;
        float toY = vertex(i).y;
        float toZ = vertex(i).z;
        float x = toX - fromX;
        float y = toY - fromY;
        float z = toZ - fromZ;
        float lengthSquared = x * x + y * y + z * z;
        float length = sqrtf(lengthSquared);
        if (length >= distance) {
            const float w = vertex(i - 1).w;
            const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / length : 0.0f;
            point = Float4A(fromX + x * distance * scale, fromY + y * distance * scale,
                            fromZ + z * distance * scale, w);
            return;
        }
        distance -= length;
        fromX = toX;
        fromY = toY;
        fromZ = toZ;
    }
}

/* derived name: FUN_0029e080: the direction of the line a distance along it
 * (kept to the line's length): of the first segment at 0, of the last at the
 * length, else of the segment the distance ends in; made unit (scaled by 1 /
 * its length unless it is shorter than 1e-10 squared), the segment end's w.
 * 0 when the segment has no length (or the line fewer than two points), else
 * 1 (callers test `cmp eax, 1`) */
// NONMATCHING: 24/117, 513 bytes for 507 (round 1487B, three compiles): the arms, the loop (the
// previous point carried in registers: GVN's PRE of vertex(i - 1) through the back edge) and the
// unit scale are the base's; left: (1) the segment end's w is a float here (`vmovss` in each arm,
// `vxorps` for no segment) where the base moves it as an int (`mov ecx`, `xor ecx, ecx`), the
// zeros in their own block after `cmp eax, 2; jb` in the base, before the compare here (copying
// `to` whole into the direction kept the float, compiled); (2) the last segment's squares are
// summed x, z, y here, y, x, z in the base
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
            const float x = to.x - from.x;
            const float y = to.y - from.y;
            const float z = to.z - from.z;
            const float length = sqrtf(x * x + y * y + z * z);
            if (length >= distance)
                break;
            distance -= length;
        }
    }
    if (from.x == to.x && from.y == to.y && from.z == to.z)
        return 0;
    const float x = to.x - from.x;
    const float y = to.y - from.y;
    const float z = to.z - from.z;
    const float lengthSquared = x * x + y * y + z * z;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    direction = Float4A(x * scale, y * scale, z * scale, to.w);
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
