/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived names: the grid's step state at +0xa8 (the current plane and a
 * float set to 1), reset as one object by FUN_00cb3b00 and FUN_00cb35c0
 * (0xcb3bbe and 0xcb3883: both keep its float's store and the grid's own
 * zero at +0xb0 apart, cookbook 27060); FUN_00cb4350 flips the plane */
struct GridState00cb3b00 { /* derived name */
    int plane;             /* +0x0: which plane is current (FUN_00cb4350 flips it) */
    float unknown4;        /* +0x4 */

    void reset() /* derived name */
    {
        plane = 0;
        unknown4 = 1.0f;
    }
};

/* derived names: a grid of cells with two planes: a plane of two ints a
 * cell at +0x90 and a plane of one packed word a cell at +0xa0. Only the
 * fields FUN_00cb3b00 touches are known. */
struct Grid00cb3b00 { /* derived name */
    char unknown0[0x50];
    int ready; /* derived name: +0x50 */
    char unknown54[0x2c];
    float initial; /* derived name: +0x80 */
    char unknown84[4];
    unsigned int width;  /* derived name: +0x88 */
    unsigned int height; /* derived name: +0x8c */
    int *pairs;          /* derived name: +0x90 */
    char unknown98[8];
    unsigned int *packed;    /* derived name: +0xa0 */
    GridState00cb3b00 state; /* derived name: +0xa8 */
    float elapsed;           /* derived name: +0xb0: FUN_00cb4350 adds `current` to it (0xcb43f5) */
    float current;           /* derived name: +0xb4 */
};

/* derived name: clears both planes (the pairs to zero, the packed words to
 * 0xff80ff80), resets the state and the two floats after it; 0 when the grid is not
 * ready. No direct caller. */
int FUN_00cb3b00(Grid00cb3b00 *self)
{
    if (self->ready == 0)
        return 0;
    unsigned int cells = self->width * self->height;
    unsigned int *packed = self->packed;
    memset(self->pairs, 0, size_t(cells * 2) * sizeof(int));
    for (unsigned int i = 0; i < cells; ++i)
        packed[i] = 0xff80ff80;
    self->state.reset();
    self->elapsed = 0.0f;
    self->current = self->initial;
    return 1;
}
