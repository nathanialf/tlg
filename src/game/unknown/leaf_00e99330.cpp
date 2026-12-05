/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <xmmintrin.h>

#include "tlg_game_block.h"
#include "tlg_game_workerhooks05a8dbc0.h"
#include "tlg_lib_unknown.h"

/* The router the game's thread-local pointer at 0x16dc0c0 (tp offset -16)
 * holds (leaf_00e9a310.cpp). */
extern __thread hkMemoryRouter *D_16dc0c0;

/* derived name: a physics worker thread's start: the start hook run with
 * the context, flush-to-zero turned on, a router built in a block of the
 * thread's heap and kept as the thread's, handed to the memory system under
 * the name "hkPhysicsWorker" and made the thread's (the library's
 * hkWorkerThreadContext does the same with a router of its own). */
void FUN_00e99330(WorkerContext00e99330 *context) /* derived name */
{
    if (D_5a8dbc0->threadStart)
        D_5a8dbc0->threadStart(context);
    _mm_setcsr(_mm_getcsr() | _MM_FLUSH_ZERO_ON);
    D_16dc0c0 = new (allocateBlock(sizeof(hkMemoryRouter), 32)) hkMemoryRouter();
    FUN_00006c50()->threadInit(*D_16dc0c0, "hkPhysicsWorker", 3);
    FUN_00009a60(D_16dc0c0);
}
