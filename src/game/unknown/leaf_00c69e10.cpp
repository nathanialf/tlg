/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_owner00c69e10.h"

/* derived names: a slot set: the slots up to it made first (the new ones
 * before it set to the default the object at +0x38 of the game holds at
 * +0x20), the slot set to the object or, for none, to the default, then the
 * mask of the first 16 slots that hold an object other than the default
 * worked out again */
// NONMATCHING: 235 against 230 instructions; the base keeps index + 1 in ebx and index on the stack
// and runs extend's construct loop on a 32-bit counter behind a `cmp ebx,r15d; je` guard.
void FUN_00c69e10(Owner00c69e10 *self, int index, Object016baa48 *object) /* derived name */
{
    const Member05938c40_38 *defaults = D_5938c40->unknown38;
    const unsigned size = index + 1;
    const unsigned count = self->slots.size();
    if (size > count) {
        self->slots.extend(size);
        for (unsigned i = count; i < self->slots.size() - 1; ++i)
            self->slots.at(i).set(defaults->streamBuffer.get());
    }
    if (object)
        self->slots.at(index).set(object);
    else
        self->slots.at(index).set(defaults->streamBuffer.get());
    self->mask78 = 0;
    for (unsigned i = 0; i < 16; ++i)
        if (i < self->slots.size() && self->slots[i].get() &&
            self->slots[i].get() != D_5938c40->unknown38->streamBuffer.get())
            self->mask78 |= 1 << i;
}

Object016baa48 *Owner00c69e10::slot(int index) const /* derived name */
{
    if (unsigned(index) >= slots.size())
        return 0;
    const Member05938c40_38 *defaults = D_5938c40->unknown38;
    Object016baa48 *object = static_cast<Object016baa48 *>(slots.at(index).get());
    if (object == defaults->streamBuffer.get())
        return 0;
    return object;
}
