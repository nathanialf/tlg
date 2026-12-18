/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object01367090.h"

/* derived names: an entry of the array below, 24 bytes (`lea rax, [rax +
 * rax*2]` over 8-byte steps, 0xc66a66): the pair of references at +0x0,
 * whose destructor (FUN_01367090) the entry's runs, then a word made 0 and
 * the value FUN_00c66b10 is given (`mov dword [rbp-0x78], 0`, `vmovss
 * [rbp-0x74], xmm0` at 0xc66b7a, 0xc66b88) */
struct Entry00c66970 {   /* derived name */
    Object01367090 pair; /* +0x0 */
    int unknown10;       /* +0x10 */
    float value;         /* +0x14 */
};

/* derived names: the object at +0x98 + 8 * index of the object the pointer
 * at 0x5938c40 holds, the one the script function "StopAllVibration"
 * empties (leaf_00c87540.cpp): a locked array of entries at +0x28 (its lock
 * at +0x3c, 0xc66999) */
struct Member05938c40_98 { /* derived name */
    u8 unknown0[0x28];
    Array01343a80<Entry00c66970> entries; /* +0x28 */
};

/* derived name: every entry let go and the block given back (the array
 * emptied to no capacity), under the array's lock */
void FUN_00c66970(Member05938c40_98 *member)
{
    member->entries.lock.lock();
    member->entries.clear(0);
    member->entries.lock.unlock();
}

/* derived names: an entry for the pair of objects (when either is there)
 * made, appended to the array under its lock and let go after it (the
 * growth through the owner the block's header names: `cmp edx, 0xa` at
 * 0xc66cab, the array's pushOwned); called by FUN_00c87390 (the script
 * function's arguments) and Object016af1f8's slot 5 (leaf_008728d0.cpp) */
void FUN_00c66b10(Member05938c40_98 *member, Object016b9108 *first, Object016b9108 *second,
                  float value)
{
    if (!first && !second)
        return;
    Entry00c66970 entry = {
        {AtomicRef0045c470<Object016b9108>(first), AtomicRef0045c470<Object016b9108>(second)},
        0,
        value};
    member->entries.lock.lock();
    member->entries.pushOwned(entry);
    member->entries.lock.unlock();
}
