/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_workerhooks05a8dbc0.h"
#include "tlg_lib_unknown.h"

/* The router the game's thread-local pointer at 0x16dc0c0 (tp offset -16)
 * holds (leaf_00e9a310.cpp). */
extern __thread hkMemoryRouter *D_16dc0c0;

/* derived name: a physics worker thread's end, FUN_00e99330 undone: when the
 * thread holds a router, the thread taken down, the router given back to
 * the memory system, destroyed and its block released, the pointer cleared;
 * then the end hook run with the context. */
void FUN_00e99440(WorkerContext00e99330 *context) /* derived name */
{
    if (D_16dc0c0) {
        FUN_00009a80();
        FUN_00006c50()->threadQuit(*D_16dc0c0, 3);
        D_16dc0c0->~hkMemoryRouter();
        releaseBlock(D_16dc0c0);
        D_16dc0c0 = 0;
    }
    if (D_5a8dbc0->threadEnd)
        D_5a8dbc0->threadEnd(context);
}
