/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a cell of the grid FUN_011b8570 walks (16 bytes): whether
 * it holds a value, and the value */
struct Cell011b8570 { /* derived name */
    u8 set;           /* +0x0 */
    u8 unknown1[0x7];
    float value; /* +0x8 */
    u8 unknownc[0x4];
};

/* derived names: the grid as FUN_011b8570 reads it: its cells and its 16-bit
 * samples (one of each a cell, row after row), its size, the range its
 * values lie in and what is added to a cell's value; the rest is not traced
 * (its one caller, FUN_011b4da0, is not written) */
struct Grid011b8570 {    /* derived name */
    Cell011b8570 *cells; /* +0x0 */
    s16 *samples;        /* +0x8 */
    u8 unknown10[0x34 - 0x10];
    int width;  /* +0x34 */
    int height; /* +0x38 */
    u8 unknown3c[0x58 - 0x3c];
    float max; /* +0x58 */
    float min; /* +0x5c */
    u8 unknown60[0x94 - 0x60];
    float offset; /* +0x94 */
};

/* derived name: every set cell whose value (with the grid's offset) lies in
 * the grid's range moves its sample by how far the value is from `level`:
 * the level kept a hundredth of the range inside it, the distance taken as
 * a fraction of the range on its side of the level, -2048 a whole fraction
 * (a value below the level starts from -2048), the sample kept in 16 bits */
/* Each bound is written with the minimum's term first, so the maximum (the lower address) is
 * the later load and its product the sum's first operand: the two products of a bound are then
 * a pair in address order (`vmulps` by {0.01, 0.99} and by {0.99, 0.01}). The step is converted
 * before the sample is read, and the cell and the sample step with the column. */
void FUN_011b8570(Grid011b8570 *self, float level) /* derived name */
{
    const float low = self->min * 0.99f + self->max * 0.01f;
    const float high = self->min * 0.01f + self->max * 0.99f;
    level = level < low ? low : (level < high ? level : high);
    const float below = level - self->min;
    const float above = self->max - level;
    Cell011b8570 *cell = self->cells;
    s16 *sample = self->samples;
    for (int y = 0; y < self->height; ++y) {
        for (int x = 0; x < self->width; ++x, ++cell, ++sample) {
            if (cell->set) {
                float value = cell->value + self->offset;
                if (value <= self->max && value >= self->min) {
                    value -= level;
                    const float fraction = (1.0f / (value < 0.0f ? below : above)) * value;
                    float step = fraction * -2048.0f;
                    if (fraction < 0.0f)
                        step = -2048.0f - step;
                    const int moved = static_cast<int>(step) + *sample;
                    *sample = moved < -0x8000 ? -0x8000 : (moved < 0x7fff ? moved : 0x7fff);
                }
            }
        }
    }
}
