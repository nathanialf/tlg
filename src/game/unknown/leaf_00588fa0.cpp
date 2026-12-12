/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_block.h"
#include "tlg_game_stacks00c09610.h"

void FUN_00c07990(void *vm, const CallArguments583950 *arguments); /* derived name */
void FUN_00c08630(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived names: a call of the machine's table as FUN_00c095e0: the holder
 * under the top of the second stack released (its block first), the top
 * kept (pushed back only when there was one), then its two arguments passed to FUN_00c07990 and FUN_00c08630 in
 * turn (a blend FUN_005888f0 queues, tlg_device_thunk.h); returns 0 */
// NONMATCHING: in a mini with func_00503fb0.cpp and leaf_00ebf3f0.cpp (the release, which the
// link inlines; round 1216E) as the probe unit with the release defined: 56/76, 258 bytes against 256: the base indexes the second pop
// from the lowered top (`dec eax; movsxd rdx, eax; dec eax`) where the probe keeps the first
// index (`lea ecx, [rdx - 1]`, the second entry at +0x180). Round 847B
int FUN_00588fa0(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Holder00c09610 *keptHolder = self->popHolder();
    Holder00c09610 *holder = self->popHolder();
    if (keptHolder)
        self->pushHolder(keptHolder);
    if (holder) {
        FUN_00ebf3f0(holder->block);
        FUN_00ebf3f0(holder);
    }
    FUN_00c07990(vm, arguments);
    FUN_00c08630(vm, arguments);
    return 0;
}
