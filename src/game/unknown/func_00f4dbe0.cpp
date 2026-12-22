/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: where a triangle's outline crosses a plane, the two points
 * of the cut (FUN_00f4dbe0's result) */
struct Cut00f4dbe0 { /* derived name */
    Float4 from;
    Float4 to;

    Cut00f4dbe0(const Float4Data &from_, const Float4Data &to_) : from(from_), to(to_) {}
};

/* derived name: the dot product of two vectors' x, y and z */
static inline float dot(const Float4 &a, const Float4 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* derived names: two vectors' difference, their sum and a vector scaled, the
 * operands taken by value (0xf52d4e: the end's lanes are read together before
 * the differences); w is the left operand's (the crossing's w is the edge's
 * end's, 0xf52e30) */
static inline Float4 operator-(Float4 a, Float4 b)
{
    return Float4(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

static inline Float4 operator+(Float4 a, Float4 b)
{
    return Float4(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

static inline Float4 operator*(Float4 a, float scale)
{
    return Float4(a.x * scale, a.y * scale, a.z * scale, a.w);
}

/* derived names: where the edge from start to end crosses the plane through
 * point with the unit normal: the ends' signed distances from the plane
 * (under 1e-5 taken as on it), no crossing when both are on it or they are
 * on the same side, otherwise the point between them at the distances'
 * ratio along the edge, its w the end's. The executable has the last
 * three vectors passed as their nine floats: the link's argument promotion
 * of this static (its callers are FUN_00f4dbe0 and FUN_00f40940). */
static int FUN_00f52d40(Float4A &hit, const Float4 &end, const Float4 &point, const Float4 &normal,
                        const Float4 &start) /* derived names */
{
    const Float4 onPlane = normal * dot(point, normal);
    float fromStart = dot(onPlane - start, normal);
    float fromEnd = dot(onPlane - end, normal);
    if (fabsf(fromStart) < 1e-5f)
        fromStart = 0.0f;
    if (fabsf(fromEnd) < 1e-5f)
        fromEnd = 0.0f;
    if (fromEnd == 0.0f && fromStart == 0.0f)
        return 0;
    if ((fromStart >= 0.0f && fromEnd <= 0.0f) || (fromStart <= 0.0f && fromEnd >= 0.0f)) {
        const float share = fabsf(fromStart) / (fabsf(fromEnd) + fabsf(fromStart));
        hit = Float4A((end - start) * share + start);
        return 1;
    }
    return 0;
}

/* derived names: the cut of a triangle (three corners) by the plane through
 * point with the unit normal: each edge's crossing (the third not tried when
 * the first two cross), gathered in order into a cleared array, and the cut
 * when exactly two cross; 0 otherwise.
 * Called by FUN_00f4de30 (three times); the same function is at 0x1210b70. */
int FUN_00f4dbe0(Cut00f4dbe0 &cut, const Float4 *corners, const Float4 &normal,
                 const Float4 &point) /* derived name */
{
    const Float4 &a = corners[0];
    const Float4 &b = corners[1];
    const Float4 &c = corners[2];
    Float4A hit0(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A hit1(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A hit2(0.0f, 0.0f, 0.0f, 0.0f);
    int crossed = 0;
    if (FUN_00f52d40(hit0, b, point, normal, a))
        crossed |= 1;
    if (FUN_00f52d40(hit1, c, point, normal, b))
        crossed |= 2;
    if (crossed != 3 && FUN_00f52d40(hit2, a, point, normal, c))
        crossed |= 4;
    if (crossed != 0) {
        Vector4 hits[3];
        memset(hits, 0, sizeof(hits));
        unsigned count = 0;
        if (crossed & 1)
            hits[count++] = Vector4(hit0);
        if (crossed & 2)
            hits[count++] = Vector4(hit1);
        if (crossed & 4)
            hits[count++] = Vector4(hit2);
        if (count == 2) {
            cut = Cut00f4dbe0(hits[0].data(), hits[1].data());
            return 1;
        }
    }
    return 0;
}
