/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_creation.h"

/* derived names: what an entry of the record below points to at +0xd0: a
 * byte at +0x7c, counted (`movzx edx, byte [rdx+0x7c]` at 0x9fa7ca) */
struct Item009fa6c0 { /* derived name */
    u8 unknown0[0x7c];
    u8 unknown7c; /* +0x7c */
};

/* derived names: an entry of the record's array, 0xf0 bytes (`add rcx, 0xf0`
 * at 0x9fa7c3) */
struct Entry009fa6c0 { /* derived name */
    u8 unknown0[0xd0];
    Item009fa6c0 *unknownd0; /* +0xd0 */
    u8 unknownd8[0x18];
};

/* derived names: the record at +0x18 of the member at +0x58 of the object
 * 0x57c9390 holds (leaf_00a14710.cpp): the entries at +0x10, their count
 * at +0x18 (signed: `jle` at 0x9fa7aa), the lock at +0x24 */
struct Record057c9390_58_18 { /* derived name */
    u8 unknown0[0x10];
    Entry009fa6c0 *entries10; /* +0x10 */
    int count18;              /* +0x18 */
    u8 unknown1c[0x8];
    Lock059458a4 lock24; /* +0x24 */
};

/* derived names: what the script C function "PhysicsGetNumAttachedProjectile"
 * pushes (FUN_00a14710): under the record's lock, the sum of the byte at
 * +0x7c of the item each entry points to */
int FUN_009fa6c0(Record057c9390_58_18 *record) /* derived name */
{
    int count = 0;
    record->lock24.lock();
    const Entry009fa6c0 *entry = record->entries10;
    for (int i = 0; i < record->count18; ++i, ++entry)
        count += entry->unknownd0->unknown7c;
    record->lock24.unlock();
    return count;
}
