/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_readlock.h"

/* derived names: the state of the table of heaps at 0x5943280, under the
 * lock at 0x5945290: the lowest free entry, the highest one used, how many
 * it holds (FUN_00be7f00), and the end of the heaps that keep their numbers
 * while the game runs with the flag at 0x5943270 set */
extern bool D_5943270;
extern int D_5945280;
extern int D_5945284;
extern int D_5945288;
extern int D_594528c;
extern ReadLock01331c10 D_5945290;

/* derived name: every heap only the table refers to is let go, the last
 * entry first: its number given back (and the calling thread's heap
 * forgotten when it is this one), its entry emptied by an exchange and the
 * table's reference dropped. Under the registry's lock too unless the
 * caller holds it (called with 0 by FUN_00c36a80, with 1 by FUN_00c4fdb0) */
void FUN_00ca1e90(int locked)
{
    if (!locked)
        D_5945a38->lock201028.lock();
    D_5945290.lockWrite();
    for (int i = D_5945284; i >= 0; --i) {
        Owner05943280 *heap = D_5943280[i];
        if (!heap || heap->references != 1)
            continue;
        if (i == D_5945284)
            --D_5945284;
        const int index = heap->index;
        if (!(D_5938c40 && D_5938c40->unknownf38 == 1 && D_5943270 && index < D_594528c &&
              D_5938c40->unknownf88 != 0)) {
            heap->index = -1;
            if (D_16dc090 == heap)
                D_16dc090 = 0;
            D_5945280 = D_5945280 <= index ? D_5945280 : index;
            --D_5945288;
        }
        /* volatile: other threads look the table up without its lock; the
         * entry is read again for the exchange (0xca2090) straight after
         * the read above, also where nothing was stored between (0xca202c) */
        Owner05943280 *volatile *entry = &D_5943280[i];
        Owner05943280 *old;
        do
            old = *entry;
        while (compareAndSwap(&D_5943280[i], old, static_cast<Owner05943280 *>(0)) != old);
        if (old)
            dropReference(old);
    }
    D_5945290.unlockWrite();
    if (!locked)
        D_5945a38->lock201028.unlock();
}
