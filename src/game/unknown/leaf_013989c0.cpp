/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names throughout: four ranges, each a centre and a half extent in
 * two dimensions, and the point drawn from each by FUN_013989c0 (its callers
 * FUN_013987a0 and FUN_0139a520). */
struct Vector2013989c0 {
    float x;
    float y;

    Vector2013989c0() {}

    Vector2013989c0(float x_, float y_) : x(x_), y(y_) {}
};

inline Vector2013989c0 operator+(const Vector2013989c0 &a, const Vector2013989c0 &b)
{
    return Vector2013989c0(a.x + b.x, a.y + b.y);
}

inline Vector2013989c0 operator-(const Vector2013989c0 &a, const Vector2013989c0 &b)
{
    return Vector2013989c0(a.x - b.x, a.y - b.y);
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
};

struct Draw013989c0 {
    float origin[3];           /* +0x0: pitch, yaw, roll in radians */
    Vector2013989c0 points[4]; /* +0xc */
};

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
    float x = randomUnit013989c0();
    float y = randomUnit013989c0();
    return Vector2013989c0(low.x + (high.x - low.x) * x, low.y + (high.y - low.y) * y);
}

static inline Vector2013989c0 randomIn013989c0(const Range013989c0 &range)
{
    return randomBetween013989c0(range.centre - range.extent, range.centre + range.extent);
}

// NONMATCHING: the arithmetic is the base's, but the SLP vectorizer pairs each point's two lanes here (`vcvtdq2ps` of both rand() results after the second call, `vmulps`, `vmovlps`) where the base keeps them scalar, the first value converted between the calls
void FUN_013989c0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] = 0.0f;
    draw->origin[1] = 0.0f;
    draw->origin[2] = 0.0f;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

// NONMATCHING: as FUN_013989c0 (the SLP pairing of each point's lanes)
void FUN_01398cb0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] =
        randomIn013989c0(ranges->pitchCentre, ranges->pitchExtent) * DEGREES_TO_RADIANS;
    const int side = rand();
    const float yaw = randomIn013989c0(ranges->yawCentre, ranges->yawExtent) * DEGREES_TO_RADIANS;
    draw->origin[1] = (side & 1) ? yaw : -yaw;
    draw->origin[2] = 0.0f;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

// NONMATCHING: as FUN_013989c0 (the SLP pairing of each point's lanes)
void FUN_01399060(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[2] = randomBetween013989c0(ranges->rollLow, ranges->rollHigh) * DEGREES_TO_RADIANS;
    draw->origin[0] = 0.0f;
    draw->origin[1] = 0.0f;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
    draw->points[2] = randomIn013989c0(ranges->third);
    draw->points[3] = randomIn013989c0(ranges->fourth);
}

// NONMATCHING: as FUN_013989c0 (the SLP pairing of each point's lanes)
void FUN_013995d0(const Ranges013989c0 *ranges, Draw013989c0 *draw)
{
    draw->origin[0] =
        randomIn013989c0(ranges->pitchCentre, ranges->pitchExtent) * DEGREES_TO_RADIANS;
    const int side = rand();
    const float yaw = randomIn013989c0(ranges->yawCentre, ranges->yawExtent) * DEGREES_TO_RADIANS;
    draw->origin[1] = (side & 1) ? yaw : -yaw;
    draw->origin[2] = randomBetween013989c0(ranges->rollLow, ranges->rollHigh) * DEGREES_TO_RADIANS;
    draw->points[0] = randomIn013989c0(ranges->first);
    draw->points[1] = randomIn013989c0(ranges->second);
}
