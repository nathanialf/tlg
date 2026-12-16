/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6fa0.h"
#include "tlg_game_object016b6fe8.h"

/* derived names: slot 1 of the vtable at 0x16b6fa0 (Object016b6fa0, its
 * pointer at 0x16b6fb8), the object itself not read: the table at +0x78 of the other object emptied,
 * then for each name of its array at +0x30 (the count read once) the index
 * appended to the name's entry, found or made (the block grown through the
 * owner its header names). The value is constructed a second time after
 * the name's assignment (NameTable::findOrAdd: the base's stores at +0x8 to
 * +0x1c, the heap's index read again). */
// NONMATCHING: 64/237, 902 bytes against 939, since round 1786B made the array's lock a store of
// its own (log b1786/b85030_m1.txt; the text below is from before). 3 compiles (round 1483D). In a mini with leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp: 63/237, 937
// bytes against 939, the clear loop and the append the base's. Left: (1) the base's allocation joins its two
// paths before one construction, the new block's path storing the free list's head as the first entry and then
// reading that entry's next (`mov [r13+0x180], r15; mov rax, [r15+0x20]; mov [r13+0x180], rax`): written that
// way in findOrAdd (a probe, taken back) the join and the construction are the base's; NameTable::allocate
// returns from each path, which FUN_01349280 (two constructions) needs. (2) The base keeps `test r15, r15`
// after the construction and reads the name's old index from memory (`cmp [r15+4], eax`); here both fold (the
// construction's zero forwarded): the construction not visible at the unit stage, as for a call inlined at
// the link (an allocation compiled in one unit, as Array05943280<Name>::add is), not tried
// Round 1765E: findOrAdd takes its entry with NameTable::take() (the join of (1) and its test are the
// header's form now, proven at FUN_00a18f00 and FUN_00642070 single-unit); not measured again in the mini
void Object016b6fa0::FUN_00b85030(Object016b6fe8 *object)
{
    object->table78.clear();
    const unsigned count = object->names30.size();
    for (unsigned i = 0; i < count; ++i) {
        const Name &name = object->names30.at(i);
        object->table78.findOrAdd(name, name.index)->pushOwned(i);
    }
}
