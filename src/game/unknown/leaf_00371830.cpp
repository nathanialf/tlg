/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: the 0x30-byte entry FUN_00371830 appends: two 16-byte
 * aligned points copied lane by lane, an int and a float; the block asked
 * for with alignment 16 */
struct Entry00371830 { /* derived name */

    Entry00371830(Float4A from_, Float4A to_, int index_, float value_)
        : from(from_), to(to_), index(index_), value(value_)
    {
    }

    Float4A from; /* +0x0 */
    Float4A to;   /* +0x10 */
    int index;    /* +0x20 */
    float value;  /* +0x24 */
};

/* derived names: the object FUN_00335e80 hands two points, an int and a
 * float (twice, the second time with no object): its entries at +0x60 */
struct Owner00371830 {                                          /* derived name */
    void add(Float4A from, Float4A to, int index, float value); /* derived name */

    u8 padding0[0x60];
    Array05943280<Entry00371830> entries; /* +0x60 */
};

/* FUN_00371830: the entry appended, the block grown through the owner its
 * header names (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa`
 * at 0x3718c5) */
void Owner00371830::add(Float4A from, Float4A to, int index, float value)
{
    entries.pushOwned(Entry00371830(from, to, index, value));
}
