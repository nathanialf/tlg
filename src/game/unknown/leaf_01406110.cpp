/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a box kept as its centre and half extent, set by its
 * first box and grown by each one after (FUN_01406110). Not traced
 * further. */
struct Bounds01406110 { /* derived name */
    u8 unknown0[0x38];
    int valid; /* +0x38: set once the first box is taken */
    u8 unknown3c[4];
    Float4 center; /* +0x40 */
    Float4 extent; /* +0x50: half the size on each axis */
};

/* derived names: two points' lanes added or subtracted, the first one's w
 * kept. The second is taken by value: its lanes are read first (the held
 * extent's before the centre's, 0x1406139 and 0x140613e) */
static inline Float4 sum(const Float4 &a, Float4 b) /* derived name */
{
    return Float4(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

static inline Float4 difference(const Float4 &a, Float4 b) /* derived name */
{
    return Float4(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

/* derived name: the x, y and z lanes times a factor, the w kept */
static inline Float4 scaled(const Float4 &v, float s) /* derived name */
{
    return Float4(v.x * s, v.y * s, v.z * s, v.w);
}

/* derived name: the lower of two values, the second where they are equal */
static inline float lower(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

/* derived name: the higher of two values, the second where they are equal */
static inline float higher(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* derived name: the box from `min` to `max` taken in (the first one as it
 * is, each after it joined with the box held so far), its w the lowest
 * corner's */
// NONMATCHING: 308 bytes against 317, 34 of 69 aligned (round 2170D, two compiles). The entry's loads, the
// held box's six loads (points taken by value) and its joins are the base's. Left, both read in the
// reading build, where they give the 317 bytes and 71 instructions with 49 aligned: (1) the joined
// box's sums keep low + high (sum() alone is turned to b + a before it is inlined); (2) the first
// box's arm does all twelve operations and reads max.w before its first store (0x14061ea to
// 0x140621d), each lane's difference beside its sum, z first: values made before the test and sunk.
void FUN_01406110(Bounds01406110 *self, const Float4 &min, const Float4 &max) /* derived name */
{
    const float maxX = max.x;
    const float maxY = max.y;
    const float maxZ = max.z;
    const float minX = min.x;
    const float minY = min.y;
    const float minZ = min.z;
    const float minW = min.w;
    if (self->valid) {
        const Float4 heldMin = difference(self->center, self->extent);
        const Float4 heldMax = sum(self->center, self->extent);
        const Float4 low(lower(minX, heldMin.x), lower(minY, heldMin.y), lower(minZ, heldMin.z),
                         minW);
        const Float4 high(higher(maxX, heldMax.x), higher(maxY, heldMax.y), higher(maxZ, heldMax.z),
                          minW);
        self->center = scaled(sum(low, high), 0.5f);
        self->extent = difference(high, self->center);
    } else {
        self->center =
            Float4((minX + maxX) * 0.5f, (minY + maxY) * 0.5f, (minZ + maxZ) * 0.5f, minW);
        self->extent =
            Float4((maxX - minX) * 0.5f, (maxY - minY) * 0.5f, (maxZ - minZ) * 0.5f, max.w);
    }
    self->valid = 1;
}
