/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the array's 64-byte element, its block aligned 16 (`mov
 * ecx, 0x10` at 0x1330446): two of its four vectors are written here, the
 * other two are left as they are (the append copies neither, 0x13304ba to
 * 0x13304dc) */
struct Entry01330380 /* derived name */
{
    Float4A unknown0;  /* +0x0: not traced */
    Float4A first;     /* +0x10 */
    Float4A second;    /* +0x20 */
    Float4A unknown30; /* +0x30: not traced */
};

/* derived names: the object FUN_01330380 is called on, as far as it reads
 * it: an array of at most 16 entries at +0x40 */
struct Object01330380 /* derived name */
{
    u8 unknown0[0x40];
    Array05943280<Entry01330380> entries; /* +0x40 */
};

static const unsigned kMaxEntries = 16; /* derived name */

/* derived names: an entry of the two vectors appended, unless the array
 * holds 16 already. The callers hand over a position and an axis
 * (FUN_010abee0: VECTOR_Y copied at 0x10ac2a7, 0x10ac5d6). */
void FUN_01330380(Object01330380 *self, const Float4A &first,
                  const Float4A &second) /* derived name */
{
    if (self->entries.size() == kMaxEntries)
        return;
    Entry01330380 entry;
    entry.first = first;
    entry.second = second;
    self->entries.pushOwned(entry);
}
