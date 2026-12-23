/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

/* FUN_01345900: the member constructed first (FUN_013455b0, a call), then
 * the two ints cleared and the member reset again: the float at +0x40 to
 * -1, the reference at +0xa8 emptied by compare-and-swap, the pointers at
 * +0x90 and +0xb0 cleared and the int at +0x44 set to -1 */
Object01345900::Object01345900()
{
    unknown0 = 0;
    unknown4 = 0;
    member10.reset();
}

void CommandQueue05938c40::lockRead()
{
    FUN_01331c10(&readers);
}

void CommandQueue05938c40::unlockRead()
{
    __sync_fetch_and_sub(&readers.count, 1);
}
