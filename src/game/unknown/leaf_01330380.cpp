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
 * the 16-byte parts before and after them are not traced (each a vector:
 * the append copies neither, 0x13304ba to 0x13304dc) */
struct Entry01330380 /* derived name */
{
    /* from the two sets, int by int; the untraced parts are left as they are */
    Entry01330380(Ints01330380 first_, Ints01330380 second_)
    {
        first.unknown0 = first_.unknown0;
        first.unknown4 = first_.unknown4;
        first.unknown8 = first_.unknown8;
        first.unknownc = first_.unknownc;
        second.unknown0 = second_.unknown0;
        second.unknown4 = second_.unknown4;
        second.unknown8 = second_.unknown8;
        second.unknownc = second_.unknownc;
    }

    Float4A unknown0;    /* +0x0 */
    Ints01330380 first;  /* +0x10 */
    Ints01330380 second; /* +0x20 */
    Float4A unknown30;   /* +0x30 */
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
        entries.pushOwned(Entry01330380(first, second));
    }
};

static const unsigned kMaxEntries = 16; /* derived name */

/* derived names: an entry of the two sets of ints appended, unless the
 * array holds 16 already. */
// NONMATCHING: 85/103, 368 bytes as the base (round 2174B): every instruction the base's, the entry made whole
// from the two sets and then appended. Left: the registers of the eight ints (r8, rdi, r11, r10 in the
// base for the four quadwords, r10, r9, r8, rdi here; their high halves in r9, r15, r12, r13 against
// r11, r13, r12, r15), an allocation order.
void FUN_01330380(Object01330380 *self, const Ints01330380 &first,
                  const Ints01330380 &second) /* derived name */
{
    if (self->entries.size() == kMaxEntries)
        return;
    self->addEntry(first, second);
}
