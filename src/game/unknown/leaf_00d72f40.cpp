/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"

/* derived names: the object of slot 7 of the vtables at 0x16bab08 and
 * 0x16bae38 (their pointers at 0x16bab50 and 0x16bae80), the fields slot 8
 * (FUN_00d731c0, leaf_00d731c0.cpp) reads: an object at +0xd0, the counted
 * reference at +0xd8 it is held by, the name of the property at +0xe0 and
 * the property's address at +0xe8. Class and method unknown. */
/* derived names: a property of an object bound by name: the object held,
 * the name kept and the field's address (the object's plus the property's
 * offset), null when the object's type has no property of that name.
 * Inline, and not inlined by the unit's own pass: the caller's last call
 * (the name's release) is a tail call (`jmp 0xd66e30` at 0xd73191), which
 * the property's local, escaping to FUN_00cb7e20, would forbid in the
 * caller's own body */
struct PropertyBinding00d72f40 { /* derived name */

    void bind(Object016b9108 *target, const Name &property)
    {
        object.set(target);
        name = property;
        value = 0;
        if (object.get()) {
            Property00e78f90 found;
            if (FUN_00cb7e20(object.get()->type, &name, &found))
                value = reinterpret_cast<char *>(object.get()) + found.offset;
        }
    }

    AtomicRef0045c470<Object016b9108> object; /* +0x0 */
    Name name;                                /* +0x8 */
    void *value;                              /* +0x10 */
};

struct Object00d72f40 /* derived name */
{
    u8 unknown0[0xd0];
    Object016b9108 *targetd0;        /* +0xd0 */
    PropertyBinding00d72f40 depthd8; /* +0xd8 */
};

/* derived name: when there is an object at +0xd0, its "depth" property is
 * bound at +0xd8 */
// NONMATCHING: 105/159 single-file, the tail call and every block as the base; the registers differ: the base keeps
// the stack guard's address in rbx from the set on (`mov rbx, [D_16d80c0]` again at 0xd7304b) and forms the name's
// address each time (`[r15+0xe0]`, `lea rsi`), the build keeps the name's address in rbx and the guard in rsi
void FUN_00d72f40(Object00d72f40 *self)
{
    Object016b9108 *target = self->targetd0;
    if (target)
        self->depthd8.bind(target, Name("depth", false));
}
