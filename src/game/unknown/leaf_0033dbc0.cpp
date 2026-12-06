/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a square of a three by three grid, read as far as this
 * function does: a flag, the number of fields along a side and the
 * square's two corners. */
struct Square0033dbc0 { /* derived name */
    int used;           /* +0x00 */
    u32 side;           /* +0x04: fields along a side */
    u8 unknown8[8];
    Float4A minimum; /* +0x10 */
    Float4A maximum; /* +0x20 */
    u8 unknown30[0x40];
};

/* derived name: the nine squares at +0x40, the fifth the middle one */
struct Grid0033dbc0 { /* derived name */
    u8 unknown0[0x40];
    Square0033dbc0 squares[9]; /* +0x40 */
};

/* derived name: the nearest whole number */
static inline s64 nearest(float value) /* derived name */
{
    return s64(value + (value > 0.0f ? 0.5f : -0.5f));
}

/* derived name: the square a point lies in (counted from the middle
 * square in its widths, -1 when beyond the nine) and the field of that
 * square, row times side plus column; 0 when there is none. */
// NONMATCHING: 48/77, 334 bytes for 334 (four compiles): the integer half is the base's; in
// the float half the base forms each reciprocal after the first difference it scales (`vdivss`
// at 0x33dc2e after the z centre's product, at 0x33dcd0 after `point->x - minimum.x`), the
// build before. Measured: both quotients written `/ width` put the first division late and
// gave the base's `maximum.z + [minimum.z]` with the sum written minimum first, but the
// second pair, in two blocks, then stays two divisions (330 bytes), so the second reciprocal
// is the source's own. Lead: each difference computed before the `1.0f / ...` that scales it.
int FUN_0033dbc0(Grid0033dbc0 *self, const Float4A *point, int *square,
                 int *field) /* derived name */
{
    int result = 0;
    const Square0033dbc0 &middle = self->squares[4];
    if (middle.used) {
        const float width = middle.maximum.x - middle.minimum.x;
        if (width != 0.0f) {
            const float inverse = 1.0f / width;
            const float x = (point->x - (middle.maximum.x + middle.minimum.x) * 0.5f) * inverse;
            const float z = (point->z - (middle.maximum.z + middle.minimum.z) * 0.5f) * inverse;
            const int number = int(nearest(x)) + int(nearest(z)) * 3 + 4;
            *square = number > 8 ? -1 : number;
            if (*square >= 0) {
                const Square0033dbc0 &found = self->squares[*square];
                const int side = found.side;
                if (side) {
                    const float scale =
                        1.0f / ((found.maximum.x - found.minimum.x) / float(found.side));
                    const int column = int((point->x - found.minimum.x) * scale);
                    if (column >= 0) {
                        const int row = int((point->z - found.minimum.z) * scale);
                        if (row < side && column < side && row >= 0) {
                            *field = row * side + column;
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}
