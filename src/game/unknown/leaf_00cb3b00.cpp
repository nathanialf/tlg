/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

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
    unsigned int *packed; /* derived name: +0xa0 */
    int plane;            /* derived name: +0xa8: which plane is current (FUN_00cb4350 flips it) */
    float unknownac;      /* +0xac */
    float unknownb0;      /* +0xb0 */
    float current;        /* derived name: +0xb4 */
};

/* derived name: clears both planes (the pairs to zero, the packed words to
 * 0xff80ff80) and resets the four values after them; 0 when the grid is not
 * ready. No direct caller. */
// NONMATCHING: FUN_00cb3b00: 49/61, 242 vs 253 bytes: the base keeps `mov dword [+0xa8], 0; mov dword [+0xac], 1.0f; mov dword [+0xb0], 0` apart before the float copy +0x80 to +0xb4 through eax; the build merges +0xac and +0xb0 into one qword store (MergeConsecutiveStores from the +0xb0 store, the run's end). FUN_00cb35c0 holds the same four stores apart.
int FUN_00cb3b00(Grid00cb3b00 *self)
{
    if (self->ready == 0)
        return 0;
    unsigned int cells = self->width * self->height;
    unsigned int *packed = self->packed;
    memset(self->pairs, 0, size_t(cells * 2) * sizeof(int));
    for (unsigned int i = 0; i < cells; ++i)
        packed[i] = 0xff80ff80;
    self->plane = 0;
    self->unknownac = 1.0f;
    self->unknownb0 = 0.0f;
    self->current = self->initial;
    return 1;
}
