/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00faa6c0.h"
#include "tlg_types.h"

/* FUN_00fbb590 (func_00fba4b0.cpp) */
extern template void Array05943280<Plane00fbb4b0>::push(const Plane00fbb4b0 &);

static const float EPSILON = 1e-5f; /* derived name */

/* derived name: slot 7 of the vtable at 0x16d4180 (FUN_013e28d0 calls it):
 * the state set from the second info record's word, the planes of that record
 * made into a local array with room for eight, then, unless the record's size
 * is under 1e-5 or neither of the argument's sizes at +0x700 and +0x738 is
 * above zero, appended to the argument's second planes */
void FUN_00fa6a10(Object00fa6a10 *self, Object016d4b58 *argument) /* derived name */
{
    const StepRecord00fb5c50 &info = argument->records[1];
    const int state = self->state;
    if (info.count) {
        if (state == 3 || state == 0)
            self->state = 1;
    } else if (state == 1 || state == 2) {
        self->state = 3;
    }
    Array01343a80<Plane00fbb4b0> planes(8);
    FUN_00fa5620(self, argument, &planes, 1);
    if (info.value < EPSILON)
        return;
    if (argument->member2b0.entry450.weight <= 0.0f && argument->member2b0.entry488.weight <= 0.0f)
        return;
    Array01343a80<Plane00fbb4b0> &target = argument->member2b0.planes580;
    const unsigned count = planes.size();
    target.reserve(target.size() + count);
    for (const Plane00fbb4b0 *plane = planes.begin(), *end = plane + count; plane != end; ++plane)
        target.push(*plane);
}
