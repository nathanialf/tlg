/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_block.h"
#include "tlg_game_stacks00c09610.h"

/* derived names: a call run on the machine (tlg_game_stacks00c09610.h): the
 * top of the holders' stack is kept and the one under it is taken off and
 * released, its block first: the first part of FUN_00c09610, which does the
 * same to the transforms and joins the two vectors and rotations. Called
 * from FUN_0058b540. */
int FUN_00c09150(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Holder00c09610 *keptHolder = self->popHolder();
    Holder00c09610 *holder = self->popHolder();
    self->pushHolder(keptHolder);
    if (holder) {
        FUN_00ebf3f0(holder->block);
        FUN_00ebf3f0(holder);
    }
    return 0;
}
