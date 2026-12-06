/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aaa40.h"

/* derived name: slot 28: when the reference at +0x120 holds an object of
 * links, every link taken out (last first, each as often as it is counted)
 * and the reference emptied by compare-and-swap */
void Object016aaa40::FUN_00502f90()
{
    if (held120.get()) {
        unlinkAll(held120);
        held120.clear();
    }
}
