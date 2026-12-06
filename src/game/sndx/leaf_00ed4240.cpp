/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name */

/* derived names: an 8-byte entry ordered by the signed key at +0x4
 * (FUN_00f03780 sorts a local array of them from 0) */
struct Entry00ed4240 { /* derived name */
    u32 unknown0;
    s16 key; /* +0x4 */
    u16 unknown6;
};

/* derived name: entries first to last (inclusive) sorted by key, in place */
// NONMATCHING: 340 bytes, size and structure equal; registers only: with j declared before i the entry is the base's (last in r14, first in r15); left: the base copies first into a new register for i after the pivot copy (`mov r14d, r15d`), this build uses first's register for i, so i and the scan pointer trade r14/r15; the scans' `inc` sits one instruction earlier in the base
void FUN_00ed4240(Entry00ed4240 *entries, int first, int last) /* derived name */
{
    int j = last;
    int i = first;
    Entry00ed4240 pivot;
    FUN_00ed1a40(&pivot, &entries[(first + last) / 2], sizeof(Entry00ed4240));
    do {
        while (entries[i].key < pivot.key)
            i++;
        while (pivot.key < entries[j].key)
            j--;
        if (i <= j) {
            Entry00ed4240 swap;
            FUN_00ed1a40(&swap, &entries[i], sizeof(Entry00ed4240));
            FUN_00ed1a40(&entries[i], &entries[j], sizeof(Entry00ed4240));
            FUN_00ed1a40(&entries[j], &swap, sizeof(Entry00ed4240));
            i++;
            j--;
        }
    } while (i <= j);
    if (first < j)
        FUN_00ed4240(entries, first, j);
    if (i < last)
        FUN_00ed4240(entries, i, last);
}
