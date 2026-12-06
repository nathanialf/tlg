/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c0ab80.h"

/* derived names: FUN_00c0ab80 fits the array at +0x88 of its argument to
 * the count of the owner's target (tlg_game_object00c0ab80.h) and returns
 * 0; the argument's class is not traced. */
struct Record00c0ab80 { /* derived name */
    u8 unknown0[0x88];
    Array05943280<u32> unknown88; /* +0x88 */
};

/* derived name: the appends counted up to the number missing (the
 * base's `dec ebx` from the difference the test computes, LSR's count down
 * of the bound) */
void FUN_00c0a830(Target00c0ab80 *target, Array05943280<u32> *values) /* derived name */
{
    if (!values->size())
        return;
    const unsigned count = target->count;
    if (values->size() < count) {
        const unsigned missing = count - values->size(); /* derived name */
        for (unsigned i = 0; i < missing; ++i)
            values->push(0);
    } else if (values->size() > count) {
        values->removeLast(values->size() - count);
    }
}

int FUN_00c0ab80(Object00c0ab80 *self, Record00c0ab80 *record) /* derived name */
{
    FUN_00c0a830(self->unknownf0, &record->unknown88);
    return 0;
}
