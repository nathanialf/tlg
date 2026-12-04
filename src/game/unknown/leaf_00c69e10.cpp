/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"

/* derived names: an object with up to 16 slots of counted references
 * another thread may replace (the array at +0x60) and the mask of the slots
 * that hold something other than the game's default (+0x78); 15 functions
 * call FUN_00c69e10 (FUN_0021c670, FUN_0081b3a0 and on); the class is not
 * traced */
struct Owner00c69e10 { /* derived name */
    u8 unknown0[0x60];
    Array05943280<AtomicRef0045c470<Object016b9108>> slots; /* +0x60 */
    unsigned mask78;                                        /* +0x78 */
};

/* derived names: a slot set: the slots up to it made first (the new ones
 * before it set to the default the object at +0x38 of the game holds at
 * +0x20), the slot set to the object or, for none, to the default, then the
 * mask of the first 16 slots that hold an object other than the default
 * worked out again */
// NONMATCHING: 235 against 230 instructions; the base keeps index + 1 in ebx and index on the stack
// and runs extend's construct loop on a 32-bit counter behind a `cmp ebx,r15d; je` guard.
void FUN_00c69e10(Owner00c69e10 *self, int index, Slot05938c40_38 *object) /* derived name */
{
    const Object05938c40_38 *defaults = D_5938c40->unknown38;
    const unsigned size = index + 1;
    const unsigned count = self->slots.size();
    if (size > count) {
        self->slots.extend(size);
        for (unsigned i = count; i < self->slots.size() - 1; ++i)
            self->slots.at(i).set(defaults->unknown20);
    }
    if (object)
        self->slots.at(index).set(object);
    else
        self->slots.at(index).set(defaults->unknown20);
    self->mask78 = 0;
    for (unsigned i = 0; i < 16; ++i)
        if (i < self->slots.size() && self->slots[i].get() &&
            self->slots[i].get() != D_5938c40->unknown38->unknown20)
            self->mask78 |= 1 << i;
}
