/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nametable.h"

/* derived names: an entry of a table of 256 buckets whose value is a name:
 * the key's hash at +0x0 (its low byte picks the bucket: `movzx edx, r15b`
 * at 0xab2b6a), the key's name at +0x4, the value at +0x8, the next entry
 * of the bucket (or of the free list) at +0x10; 0x18 bytes (`lea rax,
 * [rax+rax*2]` over 8-byte words at 0xab2c15) */
struct Entry00ab2b50 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    Name value;          /* +0x8 */
    Entry00ab2b50 *next; /* +0x10 */
};

/* FUN_00ab2b50: the table's set of a name's value (derived name).
 * NONMATCHING: far from the base (round 609C): the base takes a new entry
 * from the free list after filling an empty list from a new block, tests it
 * for null after its names are cleared, and copies the value without a test;
 * this template assigns it (the operator's test), so its lock site is not
 * formed. Round 1080D: allocate() written as "an empty free list filled
 * from a new block (the list set to its first entry), then the head
 * taken" reproduces the base's block path here (53/144 from 20) but moves
 * FUN_004acf60 (setByHash, the two-path form in the base) away, so this
 * table is not NameTable's: a container of its own. Its callers
 * (FUN_00aace90 at +0x1160, FUN_00aaba60 at +0x120 of Links00aabe40) pass
 * the value's local without a copy and keep its index across the call: the
 * value is taken by const reference, which NameTable::set (by value, as
 * FUN_0057fa50's int in ecx needs) cannot be. */
template void NameTable<Entry00ab2b50, 256>::set<Name>(const Name &name, unsigned hash, Name value);
