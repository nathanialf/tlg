/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry008e3780.h"
#include "tlg_game_object016b0468.h"

/* FUN_008e3780 appends a copy of an entry to the array (tlg_game_array.h's
 * push). Called from 4 sites in 2 functions (FUN_008e1020, FUN_008ee0f0),
 * never inlined there (0x8e1144, 0x8e11b1, 0x8ee241, 0x8ee2ae): with
 * FUN_008e1020 in this unit this build inlines it (D106; as FUN_00a00900 of
 * leaf_009f94d0.cpp) */
NOINLINE void FUN_008e3780(Array05943280<Entry008e3780> *array,
                           const Entry008e3780 &entry) /* derived name */
{
    array->push(entry);
}

/* derived names: an object appended to the entries of the record at +0x80 of
 * the object at 0x57c9390 with the value 0, under the array's lock (the lock
 * word at +0x264, 0x8e1051): the entry is a temporary the out-of-line append
 * copies, released before the lock is given back. Called by Object016b0468's
 * destructor (leaf_008edf10.cpp) and FUN_008ee300; the twin of FUN_009f96b0
 * (leaf_009f94d0.cpp), whose entries have an array of their own of the same
 * shape */
void FUN_008e1020(Manager008e1020 *manager, Object016b0468 *object) /* derived name */
{
    manager->entries250.lock.lock();
    FUN_008e3780(&manager->entries250, Entry008e3780{0, Ref00503fb0<Object016b9108>(object)});
    manager->entries250.lock.unlock();
}
