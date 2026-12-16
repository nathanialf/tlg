/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder01384780.h"

/* derived names: the destructor FUN_009f43e0 registers with __cxa_atexit for
 * its static object at 0x5823568 (lea at 0x9f464b): deletes the handle it
 * holds, when set, through sceKernelDeleteSema and then clears it
 * (tlg_game_holder01384780.h). */
Holder013847b0::~Holder013847b0()
{
    if (handle) {
        sceKernelDeleteSema(handle);
        handle = 0;
    }
}
