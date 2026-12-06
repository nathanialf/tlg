/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a map of five grids over one rectangle (its extent at
 * +0xb0 and +0xb4), each a width, a height and its cells (a sum and a count
 * each), with the count, the sum, the least and the greatest of the values
 * added inside the rectangle. The writer at +0x0 of its user scales a
 * position to the rectangle (the factors at +0x10 and +0x18, the offsets at
 * +0x20 and +0x28). Its caller is FUN_008f1140; the rest is not traced. */
struct Cell008f3920 { /* derived name */
    float sum;        /* +0x0 */
    int count;        /* +0x4 */
};

struct Size008f3920 { /* derived name */
    unsigned width;   /* +0x0 */
    unsigned height;  /* +0x4 */
};

struct Cells008f3920 {  /* derived name */
    Cell008f3920 *data; /* +0x0 */
    u8 unknown8[0x10];
};

struct Map008f3920 {        /* derived name */
    Size008f3920 sizes[5];  /* +0x0 */
    Cells008f3920 cells[5]; /* +0x28 */
    float sum;              /* +0xa0 */
    int count;              /* +0xa4 */
    float least;            /* +0xa8 */
    float greatest;         /* +0xac */
    float width;            /* +0xb0 */
    float height;           /* +0xb4 */
};

struct Writer008f3920 { /* derived name */
    Map008f3920 *map;   /* +0x0 */
    u8 unknown8[8];
    float scaleX; /* +0x10 */
    u8 unknown14[4];
    float scaleZ; /* +0x18 */
    u8 unknown1c[4];
    float offsetX; /* +0x20 */
    u8 unknown24[4];
    float offsetZ; /* +0x28 */
};

// NONMATCHING: 49 of 75, 315 bytes for 327: only the last tests' order. The base tests u >= 0,
// width > u, v >= 0, height > v (`vmovss xmm2, [r8+0xb0]; vucomiss xmm2, xmm3; jbe; vxorps xmm2,
// xmm2, xmm2; vucomiss xmm0, xmm2; jb`, 0x8f39e3); the build tests v >= 0 before width > u.
// Round 912B, the unit's IR: SimplifyCFG folds the v >= 0 block into the width block as
// `and (width > u), (v >= 0)` and Reassociate's canonicalizeOperands puts the lower rank first
// (v is the entry block's, the width's load is this block's). The base's order needs v >= 0
// ranked at or above the load when Reassociate runs (v read from memory after the width then,
// forwarded later) or the fold made after it; the loop and the entry are the base's.
void FUN_008f3920(Writer008f3920 *self, float x, float value, float z) /* derived name */
{
    Map008f3920 *map = self->map;
    const float u = x * self->scaleX + self->offsetX;
    const float v = z * self->scaleZ + self->offsetZ;
    for (unsigned i = 0; i < 5; ++i) {
        const unsigned width = map->sizes[i].width;
        const unsigned height = map->sizes[i].height;
        if (width * height == 0)
            break;
        const float fx = u / map->width;
        const float fz = v / map->height;
        if (fx >= 0.0f && fz >= 0.0f) {
            const unsigned column = unsigned(fx * float(width));
            const unsigned row = unsigned(fz * float(height));
            if (column < width && row < height) {
                const int index = row * width + column;
                Cell008f3920 *cells = map->cells[i].data;
                cells[index].sum += value;
                ++cells[index].count;
            }
        }
    }
    if (u >= 0.0f && map->width > u && v >= 0.0f && map->height > v) {
        const int count = map->count;
        if (count == 0) {
            map->least = value;
            map->greatest = value;
        } else if (value < map->least) {
            map->least = value;
        } else if (value > map->greatest) {
            map->greatest = value;
        }
        map->sum += value;
        map->count = count + 1;
    }
}
