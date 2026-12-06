/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_block.h"
#include "tlg_game_stacks00c09610.h"

/* derived names: a call run on the machine (tlg_game_stacks00c09610.h): the
 * top transform is taken off and released, the top holder taken off and
 * released with its block first, and the tops of the vectors and the
 * rotations dropped. Returns 0. */
int FUN_0059ae50(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    FUN_00ebf3f0(self->popTransform());
    if (Holder00c09610 *holder = self->popHolder()) {
        FUN_00ebf3f0(holder->block);
        FUN_00ebf3f0(holder);
    }
    self->popVector();
    self->popRotation();
    return 0;
}
