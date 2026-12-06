/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_block.h"
#include "tlg_game_stacks00c09610.h"

void FUN_00c08c00(void *vm, const CallArguments583950 *arguments); /* derived name */
void FUN_00c07eb0(void *vm, const CallArguments583950 *arguments); /* derived name */
void FUN_00c08630(void *vm, const CallArguments583950 *arguments); /* derived name */
void FUN_00c09150(void *vm);                                       /* derived name */

/* derived names: a call of the machine (FUN_00c095e0's and FUN_00e03630's
 * shape): with bit 0 of +0x628 clear, FUN_00c08c00 and FUN_00c07eb0 with
 * its two arguments; with it set, FUN_00c09150, then the transform under the
 * top of the first stack released, the top kept. Then FUN_00c08630.
 * Returns 0. */
int FUN_0058b540(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    if (!(self->flags628 & 1)) {
        FUN_00c08c00(vm, arguments);
        FUN_00c07eb0(vm, arguments);
    } else {
        FUN_00c09150(vm);
        Transform00c09610 *keptTransform = self->popTransform();
        Transform00c09610 *transform = self->popTransform();
        self->pushTransform(keptTransform);
        releaseBlock(transform);
    }
    FUN_00c08630(vm, arguments);
    return 0;
}
