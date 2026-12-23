/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_stepper00fb5c50.h"

/* derived names: slot 7 of the vtable at 0x16ca6b8: a state object's step. The
 * state follows the input (followRecords), the level slot 8
 * returns (FUN_013e2120 here) is kept at +0x60, and with both of the input's
 * values under the threshold the step ends with 0; else FUN_00fb47e0 runs
 * and it returns 1. Class unknown. */
extern const float D_14db594; /* 1e-5f: each copy of the function reads its own */

void FUN_00fb47e0(Stepper00fb5c50 *self, Object016d4b58 *context);

int FUN_00fb5cf0(Stepper00fb5c50 *self, Object016d4b58 *context) /* derived name */
{
    const StepRecord00fb5c50 *records = context->records.begin();
    followRecords(self->state, records);
    self->unknown60 = self->level(context);
    if (D_14db594 > records[0].value && D_14db594 > records[1].value)
        return 0;
    FUN_00fb47e0(self, context);
    return 1;
}
