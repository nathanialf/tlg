/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"

/* derived names: removes an element from the locked array of pointers at
 * +0xd8 (its lock at +0xec), the ones after it moved down (memmove), when
 * the array holds it (the elements indexed unsigned, `cmp [rax+rdi*8], r15`,
 * the index tested `js`: Array::indexOf, cookbook 4243); called at
 * 0x500c21 and 0x5016f2. The classes are not traced. */
struct Element00507e10; /* derived name */

struct Object00507e10 { /* derived name */
    u8 unknown0[0xd8];
    Array01343a80<Element00507e10 *> elements; /* +0xd8 */
};

void FUN_00507e10(Object00507e10 *self, Element00507e10 *element) /* derived name */
{
    self->elements.lock.lock();
    int index = self->elements.indexOf(element);
    if (index >= 0)
        self->elements.removeAt(index);
    self->elements.lock.unlock();
}
