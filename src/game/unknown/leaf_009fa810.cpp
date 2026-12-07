/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: the two pointers a record starts with (copied as one
 * 16-byte block: `vmovups xmm0, [rbx]` at 0x9fa8dc) */
struct Pair009fa810 { /* derived name */
    void *first;      /* +0x0 */
    void *second;     /* +0x8 */
};

/* derived names: a record of 32 bytes: two pointers, three ints and a
 * byte, copied member by member in its copy constructor's order (FUN_009fa810:
 * +0x10 first, then the pair, then +0x14, +0x18, +0x1c each on its own) */
struct Record009fa810 { /* derived name */

    Record009fa810(const Record009fa810 &o)
    {
        unknown10 = o.unknown10;
        pair = o.pair;
        unknown14 = o.unknown14;
        unknown18 = o.unknown18;
        unknown1c = o.unknown1c;
    }

    Pair009fa810 pair; /* +0x0 */
    int unknown10;     /* +0x10 */
    int unknown14;     /* +0x14 */
    int unknown18;     /* +0x18 */
    u8 unknown1c;      /* +0x1c */
};

/* derived names: the object whose records are kept at +0x40 */
struct Holder009fa810 { /* derived name */
    u8 unknown0[0x40];
    Array05943280<Record009fa810> records; /* +0x40 */
};

/* derived name: the record appended when both its pointers are set
 * (called from FUN_00a156b0 and FUN_00a15c80) */
void FUN_009fa810(Holder009fa810 *self, const Record009fa810 &record)
{
    if (record.pair.first && record.pair.second)
        self->records.pushOwned(record);
}
