/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: an entry of 32 bytes (not traced) */
struct Entry004b3870 { /* derived name */
    u8 unknown0[0x20];
};

/* derived names: an object with one entry at +0x40, five more at +0x2d0
 * picked in a random order, and the mask of the ones used at +0x640 */
struct Object004b3870 { /* derived name */
    u8 unknown0[0x40];
    Entry004b3870 entry40; /* +0x40 */
    u8 unknown60[0x8];
    bool shuffled; /* +0x68 */
    u8 unknown69[0x267];
    Entry004b3870 entries[5]; /* +0x2d0 */
    u8 unknown370[0x2d0];
    unsigned used; /* +0x640 */
};

extern const unsigned D_14effd0[5]; /* derived name: the entry of each pick */

/* derived names: the entry at +0x40, or, with the byte at +0x68 set, one of
 * the five: from a random pick on, the first not yet used (its bit set in
 * the mask, which is cleared once all five are), the entry the table at
 * 0x14effd0 gives for it */
// NONMATCHING: 286 bytes as the base, 76/86 (single unit), the loop unrolled as the base's: the
// two selects after it in the other order (the bit's `cmove esi` before the pick's `cmovne eax`,
// the base the pick's first and the table's `lea` between, 0x4b3959) and the zero in edi for edx.
// Lead: the pick's table entry read before the mask is updated.
Entry004b3870 *FUN_004b3870(Object004b3870 *self) /* derived name */
{
    if (!self->shuffled)
        return &self->entry40;
    unsigned used = self->used;
    const unsigned first = (unsigned)rand() % 5;
    unsigned pick = 0;
    unsigned bit = 0;
    bool found = false;
    for (unsigned i = 0; i < 5; ++i) {
        pick = (first + i) % 5;
        bit = 1 << pick;
        if (!(used & bit)) {
            found = true;
            break;
        }
    }
    if (!found) {
        pick = first;
        bit = 0;
    }
    used |= bit;
    if (used == 31)
        used = 0;
    self->used = used;
    return &self->entries[D_14effd0[pick]];
}
