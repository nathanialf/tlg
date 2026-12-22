/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_stacks00c09610.h"

int FUN_00c074b0(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived names: the call FUN_00c0aba0 appends: FUN_00c074b0's call run
 * first, then the vector and rotation stacks emptied down to their first
 * entries, which are pushed back alone (both popped together, the loop on
 * the vectors' top). Returns 0. */
int FUN_00e03530(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    FUN_00c074b0(vm, arguments);
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Float4A vector;
    Float4A rotation;
    while (self->vectorTop >= 0) {
        vector = self->popVector();
        rotation = self->popRotation();
    }
    self->pushVector(vector);
    self->pushRotation(rotation);
    return 0;
}
