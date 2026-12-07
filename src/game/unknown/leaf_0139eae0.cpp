/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stdlib.h>
#include "tlg_libc.h"

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_propertytable0139e980.h"

/* derived names: a hash and the index of its property, the entries
 * FUN_0139e980 sorts (0x10 bytes, cleared when made: the memset at
 * 0x139ea24) */
struct Entry0139eae0 { /* derived name */

    Entry0139eae0()
    {
        memset(this, 0, sizeof(*this));
    }

    u64 hash;
    int index;
};

/* derived names: a qsort comparison of 0x10-byte entries (FUN_0139e980 passes
 * it with the size 0x10, lea at 0x139ea52): 1 when the first entry's unsigned
 * 64-bit hash is above the second's, -1 otherwise. */
int FUN_0139eae0(const void *first, const void *second) /* derived name */
{
    if (static_cast<const Entry0139eae0 *>(first)->hash >
        static_cast<const Entry0139eae0 *>(second)->hash) {
        return 1;
    }
    return -1;
}

/* derived names: the cursor set to the table's first property; a table of 32
 * or more whose order is not made yet (its first -1) gets it: its hashes
 * copied with their indices into a local array, sorted, and the indices
 * written out in the hashes' order */
void FUN_0139e980(PropertyCursor0139e980 *cursor, PropertyTable0139e980 *table)
{
    cursor->index = 0;
    cursor->table = table;
    const unsigned count = table->count;
    if (count >= 32 && table->order[0] == -1) {
        Array01343a80<Entry0139eae0> entries;
        entries.resize(count);
        for (unsigned i = 0; i < count; ++i) {
            Entry0139eae0 &entry = entries.at(i);
            entry.hash = table->hashes[i];
            entry.index = i;
        }
        qsort(entries.begin(), count, sizeof(Entry0139eae0), FUN_0139eae0);
        for (unsigned i = 0; i < count; ++i)
            table->order[i] = entries.at(i).index;
    }
}
