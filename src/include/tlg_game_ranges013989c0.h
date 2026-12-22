/* Game-region types of the random draws of FUN_013989c0 and its family (all
 * names derived). */
#ifndef TLG_GAME_RANGES013989C0_H
#define TLG_GAME_RANGES013989C0_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names throughout: four ranges, each a centre and a half extent in
 * two dimensions, and the point drawn from each by FUN_013989c0 (its callers
 * FUN_013987a0 and FUN_0139a520); FUN_0139a520 and its copies add a fifth
 * point and a period with a point inside it and its rate. */
struct Vector2013989c0 {
    float x;
    float y;

    Vector2013989c0() {}

    Vector2013989c0(float x_, float y_) : x(x_), y(y_) {}

    /* The class copies itself member by member (the base stores each
     * point's two floats one by one, every draw scalar: a copy the compiler
     * makes is one 8-byte move, the temporary becomes a two-float vector and
     * the unit's SLP pass pairs the lanes). */
    Vector2013989c0(const Vector2013989c0 &other) : x(other.x), y(other.y) {}

    Vector2013989c0 &operator=(const Vector2013989c0 &other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }
};

inline Vector2013989c0 operator+(Vector2013989c0 a, Vector2013989c0 b)
{
    return Vector2013989c0(a.x + b.x, a.y + b.y);
}

inline Vector2013989c0 operator-(Vector2013989c0 a, Vector2013989c0 b)
{
    return Vector2013989c0(a.x - b.x, a.y - b.y);
}

inline Vector2013989c0 operator*(Vector2013989c0 a, Vector2013989c0 b)
{
    return Vector2013989c0(a.x * b.x, a.y * b.y);
}

struct Range013989c0 {
    Vector2013989c0 centre; /* +0x0 */
    Vector2013989c0 extent; /* +0x8 */
};

struct Ranges013989c0 {
    u8 pad0[0x6c];
    float pitchCentre; /* +0x6c, degrees */
    float pitchExtent; /* +0x70 */
    float yawCentre;   /* +0x74 */
    float yawExtent;   /* +0x78 */
    u8 pad7c[0x8];
    float rollLow;  /* +0x84 */
    float rollHigh; /* +0x88 */
    u8 pad8c[0x28];
    Range013989c0 first;  /* +0xb4 */
    Range013989c0 second; /* +0xc4 */
    u8 padd4[0x14];
    Range013989c0 third;  /* +0xe8 */
    Range013989c0 fourth; /* +0xf8 */
    u8 pad108[0x10];
    Range013989c0 fifth; /* +0x118 */
    Range013989c0 sixth; /* +0x128 */
};

struct Draw013989c0 {
    float origin[3];           /* +0x0: pitch, yaw, roll in radians */
    Vector2013989c0 points[4]; /* +0xc */
    Vector2013989c0 point2c;   /* +0x2c: drawn from the fifth range */
    Vector2013989c0 point34;   /* +0x34: between zero and the period */
    Vector2013989c0 rate3c;    /* +0x3c: two pi over the period drawn from the sixth range */
};

/* no angles: FUN_013989c0 copies it into the draw's (float4_points.cpp) */
extern const Float3Data FLOAT3_ZERO; /* derived name */

/* in (0, 1] */
static inline float randomUnit013989c0()
{
    return 1.0f - rand() / (float)RAND_MAX;
}

static const float DEGREES_TO_RADIANS = 3.14159265f / 180.0f;

static inline float randomBetween013989c0(float low, float high)
{
    return low + (high - low) * randomUnit013989c0();
}

static inline float randomIn013989c0(float centre, float extent)
{
    return randomBetween013989c0(centre - extent, centre + extent);
}

static inline Vector2013989c0 randomBetween013989c0(const Vector2013989c0 &low,
                                                    const Vector2013989c0 &high)
{
    const float x = randomUnit013989c0();
    const float y = randomUnit013989c0();
    return low + (high - low) * Vector2013989c0(x, y);
}

static inline Vector2013989c0 randomIn013989c0(const Range013989c0 &range)
{
    return randomBetween013989c0(range.centre - range.extent, range.centre + range.extent);
}

void FUN_013989c0(const Ranges013989c0 *ranges, Draw013989c0 *draw);
void FUN_01398cb0(const Ranges013989c0 *ranges, Draw013989c0 *draw);
void FUN_01399060(const Ranges013989c0 *ranges, Draw013989c0 *draw);

#endif
