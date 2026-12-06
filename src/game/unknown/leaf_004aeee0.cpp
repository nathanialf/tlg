/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_target004ad600.h"

/* derived names: sets the counted reference at +0xa8 of the manager
 * FUN_004ae010 takes to another object, by compare-and-swap, when there is
 * one (the script function FUN_00470da0 gives it the object of its
 * argument). */
void FUN_004aeee0(Manager004ae010 *manager, Value004aeee0 *value) /* derived name */
{
    if (value)
        manager->unknowna8.set(value);
}
