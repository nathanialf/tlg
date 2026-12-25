/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_debug_draw.h"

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

    /* grown to hold another box, minimum by minimum and maximum by maximum
     * (0xa681ab to 0xa681fb) */
    void add(const Box00a67e40 &box)
    {
        minimum.x = minimum.x < box.minimum.x ? minimum.x : box.minimum.x;
        minimum.y = minimum.y < box.minimum.y ? minimum.y : box.minimum.y;
        minimum.z = minimum.z < box.minimum.z ? minimum.z : box.minimum.z;
        maximum.x = maximum.x > box.maximum.x ? maximum.x : box.maximum.x;
        maximum.y = maximum.y > box.maximum.y ? maximum.y : box.maximum.y;
        maximum.z = maximum.z > box.maximum.z ? maximum.z : box.maximum.z;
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

/* derived names: what of the areas is drawn, and for which of them. 0x68
 * bytes: Object016ac7c8 holds two (+0x4278 and +0x42f0, each behind the
 * pointer to its areas' owner); its constructor clears the ten pointers and
 * the last word and sets the five indices to -1 (0x707fc4 to 0x707ffc). A
 * pointer is the component the draw goes to, null for no draw (set by the
 * bits of a word, 0x74180c to 0x741837). */
struct AreaDraws00a680d0 {
    const void *unknown0; /* +0x0 */
    const void *unknown8[4];
    const void *areas; /* +0x28 */
    const void *unknown30;
    const void *bounds; /* +0x38 */
    const void *links;  /* +0x40 */
    const void *unknown48;
    int unknown50;
    int linkIndex; /* +0x54: the one link drawn, -1 for none */
    int unknown58;
    int areaIndex; /* +0x5c: the one area the bounds hold, -1 for all */
    int unknown60;
    int unknown64;
};

/* a link between areas; its size is not seen in FUN_00a680d0, which reads the
 * array's count alone */
struct Link00a680d0 {
    int unknown0;
};

/* 0x1c bytes (`imul rdi, rsi, 0x1c`), the first word 0 for one not used */
struct LinkEnd00a680d0 {
    int used;
    int unknown4[6];
};

/* the areas' debug draws, empty in the retail build: the areas, the box that
 * holds them, and the one link chosen when the used ends are not two for each
 * area */
// NONMATCHING: the bounds are six floats in the base (spills at rbp-0x54 to
// -0x68), one 32-byte value here; the link's index is loaded and then tested in
// the base (0xa68259 to 0xa6825e), compared in memory here.
void FUN_00a680d0(const Array05943280<Area00a67e40> &areas,
                  const Array05943280<Link00a680d0> &links,
                  const Array05943280<LinkEnd00a680d0> &ends,
                  const AreaDraws00a680d0 *draws) /* derived name */
{
    if (!draws)
        return;
    if (draws->areas) {
        for (unsigned i = 0; i < areas.size(); i++) {
            /* a test stood ahead of the draw: the base keeps the loop as an
             * empty count (0xa68114 to 0xa68124). Which test is inferred: the
             * bounds' own below (0xa68180 to 0xa6818a) */
            if (draws->areaIndex < 0 || (int)i == draws->areaIndex)
                debugDrawObject(&areas.at(i));
        }
    }
    if (draws->bounds) {
        Box00a67e40 bounds;
        bounds.minimum = Float4A(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
        bounds.maximum = Float4A(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f);
        for (unsigned i = 0; i < areas.size(); i++) {
            if (draws->areaIndex < 0 || (int)i == draws->areaIndex) {
                Box00a67e40 box;
                FUN_00a67e40(&box, &areas.at(i));
                bounds.add(box);
            }
        }
        debugDrawVector(bounds.minimum);
        debugDrawVector(bounds.maximum);
    }
    if (draws->links) {
        unsigned used = 0;
        for (unsigned i = 0; i < ends.size(); i++) {
            if (ends.at(i).used)
                used++;
        }
        if (used != areas.size() * 2) {
            if (links.size() == 0)
                return;
            /* read once, behind the count's test and ahead of the loop (0xa68259) */
            int linkIndex = draws->linkIndex;
            for (unsigned i = 0; i < links.size(); i++) {
                /* no link is drawn (0xa6825c to 0xa6825e) */
                if (linkIndex < 0)
                    return;
                if ((int)i == linkIndex)
                    debugDrawObject(&links.at(i));
            }
        }
    }
}
