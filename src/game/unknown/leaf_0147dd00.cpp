/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_step00fb5c50.h"

/* derived names: FUN_013e2e70's step over an owner whose context is at
 * +0x2d0 (StepOwner01245b60), with nothing returned: the state follows the
 * input, the level slot 8 returns is kept at +0x60, and unless both of the
 * input's values are under the threshold FUN_01245b60 runs, then
 * FUN_01246b00 (FUN_01246fd0's pair). Class and slot unknown: no vtable
 * names the function by address. */
extern const float D_14e1e74; /* 1e-5f: each copy reads its own */

void FUN_01245b60(Stepper00fb5c50 *self, StepContext00fb5c50 *context);
void FUN_01246b00(Stepper00fb5c50 *self);

void FUN_0147dd00(Stepper00fb5c50 *self) /* derived name */
{
    StepContext00fb5c50 *context = self->contextOf<StepOwner01245b60>();
    StepInput00fb5c50 *input = context->input;
    self->follow(input);
    self->unknown60 = self->level(context);
    if (D_14e1e74 > input->records[0].value && D_14e1e74 > input->records[1].value)
        return;
    FUN_01245b60(self, context);
    FUN_01246b00(self);
}
