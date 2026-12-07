/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00c69e10.h"

/* derived names: slot 13 of the vtable at 0x16b9048: a record other than
 * the one held: the held one and the reference at +0x48 dropped; when the
 * record's current owner has the format 1, a new owner made (the type at
 * 0x593a510) with the same source, its buffer object given the record's
 * count of elements, copied from the current owner's from the record's
 * first, and held at +0x48 with the record; 0 when no owner is made */
// NONMATCHING: 823 bytes, equal in a mini with leaf_00cbc5a0.cpp (the name's release folded) apart from one
// register choice in the first release's slow path: the base keeps the record's pointer in r12 and
// reloads the stack guard's address after the call (`mov rdx, [rip]` at 0xcb3e04), this build keeps the
// guard's address in r12 and spills the pointer to [rbp-0x40]; next: what makes the guard's interval
// lose the callee-saved register in the base (the pointer's uses, block frequencies of the release)
int Object016b9048::slot13(Target016b8db8 *const *target)
{
    if (unknown38 == *target)
        return 1;
    unknown38 = 0;
    held48.clear();
    Owner00c69e10 *current = static_cast<Owner00c69e10 *>((*target)->current());
    if (current->format40 != 1)
        return 0;
    Ref00503fb0<Owner00c69e10> owner(
        static_cast<Owner00c69e10 *>(FUN_00cbc5a0(D_5945a38, D_593a510, Name(), 0)));
    if (!owner.get())
        return 0;
    const unsigned count = (*target)->count58;
    owner.get()->FUN_00c69af0(1, 1, count, current->source50.get(), 0);
    char *data = FUN_00d66530(owner.get()->vertices48.get(), count);
    const Object016baa48 *vertices = current->vertices48.get();
    memcpy(data,
           static_cast<const char *>(vertices->data().block) +
               (*target)->unknown50 * vertices->stride,
           count * vertices->stride);
    held48.set(owner.get());
    unknown38 = *target;
    return 1;
}
