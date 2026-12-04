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
 * formed. */
template void NameTable<Entry00ab2b50, 256>::set<Name>(const Name &name, unsigned hash, Name value);
