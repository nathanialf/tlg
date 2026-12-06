/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* _ZN14Object016c8208D1Ev, the complete destructor (tlg_game_object016c8208.h):
 * the five queues emptied under their locks, the semaphores at +0x1b0 and
 * +0x1a8 deleted and cleared; the members' destructors and the root's
 * follow. FUN_00d69ca0, slot 1, is the deleting one. */
// NONMATCHING: the queues' lock waits: the base copies the exchange's flags (`pushfq; pop rax; push rax;
// popfq`), as FUN_00c9aac0's (leaf_00c9aac0.cpp); single-unit 662 bytes against 2241, the difference not worked
Object016c8208::~Object016c8208()
{
    queueb8.clear();
    queued0.clear();
    queue148.clear();
    queue160.clear();
    queue190.clear();
    if (sema) {
        sceKernelDeleteSema(sema);
        sema = 0;
    }
    if (sema1a8) {
        sceKernelDeleteSema(sema1a8);
        sema1a8 = 0;
    }
}
