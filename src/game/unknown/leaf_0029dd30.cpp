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

    void pointAt(Float4A &point, float distance) const; /* derived name */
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
