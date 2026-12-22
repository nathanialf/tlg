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

/* derived name: whether a value is in a range, its end left out: the end is
 * read before the pair of tests (0x8f39e3, 0x8f39fc) */
static inline bool inRange(float value, float low, float high)
{
    return value >= low && high > value;
}

/* derived name: a value added to the map at a position: to its cell of each
 * grid that has any, and to the whole's sum, count, least and greatest when
 * the position is inside the rectangle */
void FUN_008f3920(Writer008f3920 *self, float x, float value, float z)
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
    if (inRange(u, 0.0f, map->width) && inRange(v, 0.0f, map->height)) {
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
