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
// NONMATCHING: the text is the base's: equal, 143/143, in a mini that holds every unit but the
// callee's. FUN_00fa5620's draft (func_00fa5620.cpp) stops before it fills `planes`, so the link
// takes the array for empty here (524 bytes, 9/143 with that unit); a row once that body is written
void FUN_00fa6a10(Object00fa6a10 *self, Argument00faa6c0 *argument) /* derived name */
{
    const InfoRecord00faa6c0 &info = argument->info->records[1];
    const int state = self->state;
    if (info.unknown10) {
        if (state == 3 || state == 0)
            self->state = 1;
    } else if (state == 1 || state == 2) {
        self->state = 3;
    }
    Array01343a80<Plane00fbb4b0> planes(8);
    FUN_00fa5620(self, argument, &planes, 1);
    if (info.unknown90 < EPSILON)
        return;
    if (argument->unknown700 <= 0.0f && argument->unknown738 <= 0.0f)
        return;
    Array01343a80<Plane00fbb4b0> &target = argument->planes[1];
    const unsigned count = planes.size();
    target.reserve(target.size() + count);
    for (const Plane00fbb4b0 *plane = planes.begin(), *end = plane + count; plane != end; ++plane)
        target.push(*plane);
}
