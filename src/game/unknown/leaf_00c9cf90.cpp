/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_readlock.h"

extern "C" char *strdup(const char *string);

/* derived names: the table's bookkeeping, under the lock at 0x5945290: where
 * the search for a free entry starts (one past the last one taken), the
 * highest entry taken, how many are, and the next entry while entries are
 * handed out in order, which they are until the flag at 0x5943270 is set */
extern bool D_5943270;
extern int D_5945280;
extern int D_5945284;
extern int D_5945288;
extern int D_594528c;
extern ReadLock01331c10 D_5945290;

enum { HEAP_TABLE_SIZE = 0x400 }; /* derived name */

/* the heap put in the table of heaps: the name kept as a copy, then a free
 * entry of the table (or the next one in order) set to it by exchange, the
 * table's count, its highest entry and the search's start moved on, all under
 * the table's lock */
Object00c9cf90::Object00c9cf90(const char *name) : name10(strdup(name)), index(-1), unknown20(1)
{
    D_5945290.lockWrite();
    int slot;
    if (D_5943270) {
        for (slot = D_5945280; slot < HEAP_TABLE_SIZE; ++slot)
            if (!D_5943280[slot])
                break;
    } else {
        slot = D_594528c++;
    }
    index = slot;
    Owner05943280 *heap = static_cast<Owner05943280 *>(this);
    Owner05943280 *old;
    do
        old = D_5943280[slot];
    while (compareAndSwap(&D_5943280[slot], old, heap) != old);
    if (heap != old) {
        if (heap)
            addReference(heap);
        if (old)
            dropReference(old);
    }
    ++D_5945288;
    D_5945284 = D_5945284 < slot ? slot : D_5945284;
    D_5945280 = slot + 1;
    D_5945290.unlockWrite();
}

/* derived names: the complete destructor of a class whose vtable is at
 * 0x16c8170 (config/vtables.derived.base.txt), slot 0, FUN_00c9cf90, its
 * deleting one FUN_00c9cfb0 beside it: it stores the vtable and frees the
 * block the pointer at +0x10 holds through the C library's free (0x14b0238), a
 * tail call. The vtable is also stored by FUN_00c9cd10, FUN_00c9e2b0,
 * FUN_00c9e390 and the derived class's destructor FUN_00ca24c0. The block is
 * the copy of the name the constructor made (tlg_game_block.h). The deleting destructor frees the object itself through
 * free as well (`jmp 0x14b0238` after the body), the class's own operator
 * delete. */
Object00c9cf90::~Object00c9cf90()
{
    free(name10);
}
