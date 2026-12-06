/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_stacks00c09610.h"

int FUN_00c074b0(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived names: the call FUN_00c0aba0 appends: FUN_00c074b0's call run
 * first, then the vector and rotation stacks emptied down to their first
 * entries, which are pushed back alone (both popped together, the loop on
 * the vectors' top). Returns 0. */
// NONMATCHING: 246 bytes for 248, every instruction equal but one: the base leaves the loop through `jns loop; jmp exit` with
// the exit the next block (an empty block left with its jump: the split exit edge, its copy removed after the branch folder,
// MachineCopyPropagation running after BranchFolding in 3.7's order, model only); this build falls through. The locals'
// order changes nothing (compiled). Lead: what puts a copy on the loop's exit edge (a phi the latch feeds).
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
