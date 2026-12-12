/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c14000.h"

/* derived names: the object set up for the parents' entries: state 2, the
 * heap kept, the parents copied, both passes to run, and one block of 16
 * bytes' alignment made for the two tables of 64-byte entries and a mark
 * byte each (`imul ebx, eax, 0x81`, rounded up to 16), from the heap given
 * (nothing for no entries) or else from the calling thread's */
// NONMATCHING: in a mini with func_00c14bc0.cpp and leaf_0139e0d0.cpp the base's code in its order but
// the registers (round 1316D, one compile): the object is r15 in the base, r12 here; the old heap's
// count address and the parents' address share r12 in the base, rbx here; the size is ebx there,
// r15d here (the thread-local reads are the link's general-dynamic form, as everywhere)
void FUN_00c13de0(Object016b7e70 *object, Owner05943280 *heap,
                  const Array05943280<unsigned> *parents)
{
    object->flags8 = 2;
    object->heap10.set(heap);
    object->parents.Array05943280<unsigned>::operator=(*parents);
    object->count = parents->size();
    object->first = 0;
    object->second = 0;
    const unsigned size = (object->count * (2 * sizeof(Entry00c14000) + 1) + 15) & ~15u;
    void *block;
    if (Owner05943280 *owner = object->heap10.get())
        block = size ? owner->slot4(size, 16, 1) : 0;
    else
        block = allocateBlock(size, 16);
    object->entries38 = static_cast<Entry00c14000 *>(block);
    object->entries40 = object->entries38 + object->count;
    object->marks = reinterpret_cast<u8 *>(object->entries40 + object->count);
}
