/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder01384780.h"

/* derived names: the destructor FUN_009f43e0 registers with __cxa_atexit for
 * its static objects at 0x5823548 and 0x5823558 (lea at 0x9f45ef): deletes
 * the handle it holds, when set, through sceKernelDeleteEventFlag and then
 * clears it (tlg_game_holder01384780.h). */
Holder01384780::~Holder01384780()
{
    if (handle) {
        sceKernelDeleteEventFlag(handle);
        handle = 0;
    }
}
