/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: four ints handed over by value (two 8-byte reads of each
 * argument before the array grows, `mov r8, [rsi]; mov rdi, [rsi + 8]`,
 * their high halves split off with `shr`) and stored one by one */
struct Ints01330380 /* derived name */
{
    int unknown0; /* +0x0 */
    int unknown4; /* +0x4 */
    int unknown8; /* +0x8 */
    int unknownc; /* +0xc */
};

/* derived names: the array's 64-byte element, its block aligned 16 (`mov
 * ecx, 0x10` at 0x1330446): only the two sets of ints are written here;
 * the 16-byte parts before and after them are not traced (a vector stands
 * for the first, for the alignment) */
struct Entry01330380 /* derived name */
{
    Float4A unknown0;    /* +0x0 */
    Ints01330380 first;  /* +0x10 */
    Ints01330380 second; /* +0x20 */
    u8 unknown30[0x10];
};

/* derived names: the object FUN_01330380 is called on, as far as it reads
 * it: an array of at most 16 entries at +0x40 */
struct Object01330380 /* derived name */
{
    u8 unknown0[0x40];
    Array05943280<Entry01330380> entries; /* +0x40 */

    /* a new entry of the two sets, each taken by value */
    void addEntry(Ints01330380 first, Ints01330380 second)
    {
        Entry01330380 *entry = entries.append();
        entry->first.unknown0 = first.unknown0;
        entry->first.unknown4 = first.unknown4;
        entry->first.unknown8 = first.unknown8;
        entry->first.unknownc = first.unknownc;
        entry->second.unknown0 = second.unknown0;
        entry->second.unknown4 = second.unknown4;
        entry->second.unknown8 = second.unknown8;
        entry->second.unknownc = second.unknownc;
    }
};

static const unsigned kMaxEntries = 16; /* derived name */

/* derived names: an entry of the two sets of ints appended, unless the
 * array holds 16 already. */
// NONMATCHING: 265 bytes against 368, two residuals: the base looks the old
// block's owner up with a null default (`movzx edx, byte [rsi-0x10]; xor edi,
// edi; cmp edx, 0xa`, tlg_game_block.h's provisional reallocateOwnedBlock,
// the open split of round 324E) where append() indexes the table directly; and
// the base splits the four words' high halves (`shr`) before the growth and
// keeps all eight across the call, where the unit splits each at its store.
void FUN_01330380(Object01330380 *self, const Ints01330380 &first,
                  const Ints01330380 &second) /* derived name */
{
    if (self->entries.size() == kMaxEntries)
        return;
    self->addEntry(first, second);
}
