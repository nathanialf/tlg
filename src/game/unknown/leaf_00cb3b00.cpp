/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived names: the grid's step state at +0xa8, reset as one object by
 * FUN_00cb3b00 and FUN_00cb35c0 (the same three stores and the copy of the
 * initial value, 0xcb3bbe and 0xcb3883); FUN_00cb4350 adds to the two floats
 * and flips the plane */
struct GridState00cb3b00 { /* derived name */
    int plane;             /* +0x0: which plane is current (FUN_00cb4350 flips it) */
    float unknown4;        /* +0x4 */
    float unknown8;        /* +0x8 */
    float current;         /* derived name: +0xc */

    void reset(float initial) /* derived name */
    {
        plane = 0;
        unknown4 = 1.0f;
        unknown8 = 0.0f;
        current = initial;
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
};

/* derived name: clears both planes (the pairs to zero, the packed words to
 * 0xff80ff80) and resets the four values after them; 0 when the grid is not
 * ready. No direct caller. */
// NONMATCHING: 57/61, 253 bytes as the base (round 1217S, cookbook 27060): the step state as a member
// object with its own reset keeps the three stores apart as the base does. Left: the initial value is
// loaded before the three stores (`mov eax, [r14+0x80]` first), the base after them; reset taking the
// value by const reference (compile 2) gave 242 bytes, 49/61, first difference at instruction 9
int FUN_00cb3b00(Grid00cb3b00 *self)
{
    if (self->ready == 0)
        return 0;
    unsigned int cells = self->width * self->height;
    unsigned int *packed = self->packed;
    memset(self->pairs, 0, size_t(cells * 2) * sizeof(int));
    for (unsigned int i = 0; i < cells; ++i)
        packed[i] = 0xff80ff80;
    self->state.reset(self->initial);
    return 1;
}
