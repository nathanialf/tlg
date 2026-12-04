/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names throughout: an area of the array FUN_00a680d0 walks
 * (0x90-byte elements, `lea rsi, [rax+rax*8]; shl rsi, 4`): a square in the
 * plane of its transform's first and third axes, half a side from its
 * position, and a thickness. */
struct Area00a67e40 {
    Float4A axisX;    /* +0x0 */
    Float4A axisY;    /* +0x10 */
    Float4A axisZ;    /* +0x20 */
    Float4A position; /* +0x30 */
    u8 pad40[0x40];
    float halfSize;  /* +0x80 */
    float thickness; /* +0x84 */
    u8 pad88[0x8];
};

/* a box, empty at (1e9, 1e9, 1e9) to (-1e9, -1e9, -1e9) as Cell003ea9b0's */
struct Box00a67e40 {
    Float4A minimum;
    Float4A maximum;

    void add(float x, float y, float z)
    {
        minimum.x = minimum.x < x ? minimum.x : x;
        minimum.y = minimum.y < y ? minimum.y : y;
        minimum.z = minimum.z < z ? minimum.z : z;
        maximum.x = maximum.x > x ? maximum.x : x;
        maximum.y = maximum.y > y ? maximum.y : y;
        maximum.z = maximum.z > z ? maximum.z : z;
    }
};

static inline float difference00a67e40(float a, float b) /* derived name */
{
    return a - b > 0.0f ? a - b : b - a;
}

static inline float widest00a67e40(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* the box of an area: its four corners, then each side grown to at least
 * half the thickness */
// NONMATCHING: the base keeps the corners' difference as two products (`vmulss` of each axis by the half size, then `vsubss`) where -ffast-math's FAddCombine factors it here (InstCombineAddSub.cpp:440, performFactorization), and leaves the empty box's maximum as four 4-byte stores where the compile merges two
void FUN_00a67e40(Box00a67e40 *box, const Area00a67e40 *area) /* derived name */
{
    box->minimum = Float4A(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
    box->maximum = Float4A(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f);
    float s = area->halfSize;
    const Float4A &x = area->axisX;
    const Float4A &z = area->axisZ;
    const Float4A &p = area->position;
    float dx = x.x * s - z.x * s;
    float dy = x.y * s - z.y * s;
    float dz = x.z * s - z.z * s;
    float ex = s * (x.x + z.x);
    float ey = s * (x.y + z.y);
    float ez = s * (x.z + z.z);
    box->add(p.x - dx, p.y - dy, p.z - dz);
    box->add(p.x + ex, p.y + ey, p.z + ez);
    box->add(p.x + dx, p.y + dy, p.z + dz);
    box->add(p.x - ex, p.y - ey, p.z - ez);
    if (area->thickness <= 0.0f)
        return;
    float r = area->thickness * 0.5f;
    float sx = box->maximum.x - box->minimum.x;
    float sy = box->maximum.y - box->minimum.y;
    float sz = box->maximum.z - box->minimum.z;
    float gx = difference00a67e40(widest00a67e40(sx, r), sx);
    float gy = difference00a67e40(widest00a67e40(sy, r), sy);
    float gz = difference00a67e40(widest00a67e40(sz, r), sz);
    box->add(box->maximum.x + gx, box->maximum.y + gy, box->maximum.z + gz);
    box->add(box->minimum.x - gx, box->minimum.y - gy, box->minimum.z - gz);
}
