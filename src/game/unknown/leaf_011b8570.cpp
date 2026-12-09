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
// NONMATCHING: 47/67, 307 bytes as the base, two compiles (round 1657E). The loops are the base's
// instruction for instruction. Left, in the entry: the base multiplies the range's pair by a
// constant pair TWICE (`vmulps xmm2, {0.01, 0.99}` for the low bound, `vmulps xmm2, {0.99, 0.01}`
// for the high one, each summed across its lanes); the build does so for the low bound only and
// forms the high one from two scalar products (the registers after it follow). The pairs are
// the SLP vectoriser's, seeded from each bound's compare (3.7.1 seeds a block from its stores,
// phis and compares only). Reading, not yet checked against SLPVectorizer.cpp's numbers: the
// second pair reuses the first's loaded vector and is refused at cost 0 because the minimum's
// lane has a second user (`below`); the base's second pair was worth it, so there the minimum's
// lane had one user when it was tried. Next: read getEntryCost's ExtractElement case and find
// what gives `below` its minimum from elsewhere (one compile).
void FUN_011b8570(Grid011b8570 *self, float level) /* derived name */
{
    const float low = self->max * 0.01f + self->min * 0.99f;
    const float high = self->max * 0.99f + self->min * 0.01f;
    level = level < low ? low : (level < high ? level : high);
    const float below = level - self->min;
    const float above = self->max - level;
    Cell011b8570 *cell = self->cells;
    s16 *sample = self->samples;
    for (int y = 0; y < self->height; ++y) {
        for (int x = 0; x < self->width; ++x) {
            if (cell->set) {
                float value = cell->value + self->offset;
                if (value <= self->max && value >= self->min) {
                    value -= level;
                    const float fraction = (1.0f / (value < 0.0f ? below : above)) * value;
                    float step = fraction * -2048.0f;
                    if (fraction < 0.0f)
                        step = -2048.0f - step;
                    const int moved = *sample + static_cast<int>(step);
                    *sample = moved < -0x8000 ? -0x8000 : (moved < 0x7fff ? moved : 0x7fff);
                }
            }
            ++cell;
            ++sample;
        }
    }
}
