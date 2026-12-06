/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cd4a0.h"
#include "tlg_game_string01331840.h"

/* derived names: the records of the types looked up below: Object016cd4a0's
 * (leaf_00995680.cpp) and the two kinds of animation found by name
 * (leaf_00be4a80.cpp leaves the first for a constructor) */
extern Type00503fb0 *D_5822310;
extern Type00503fb0 *D_58b6458;
extern Type00503fb0 *D_58b6450;

/* derived names: the holder whose object at +0x60 is the default answer,
 * reached from the caller's +0x60 then +0x380 when none is given */
struct Holder013cfde0 { /* derived name */
    u8 unknown0[0x60];
    Object016b9108 *unknown60; /* +0x60 */
};

struct Owner013cfde0 { /* derived name */
    u8 unknown0[0x380];
    Holder013cfde0 *unknown380; /* +0x380 */
};

struct Object013cfde0 { /* derived name */
    u8 unknown0[0x60];
    Owner013cfde0 *unknown60; /* +0x60 */
};

/* derived names: an animation and the int the found entry gives, -1 for
 * none; returned in rax:edx. Empty, no animation and -1. */
struct Animation013cfde0 { /* derived name */

    Animation013cfde0() : animation(0), frame(-1) {}

    Object016b9108 *animation;
    int frame;
};

/* derived name: the animation a name names: an Object016cd4a0 of that name
 * gives its own name in its place and its float at +0x28; the animation is
 * the object named "<name>_packed_anim" of the type at 0x58b6458, else
 * "<name>_anim" of the type at 0x58b6450. With no name (empty index or
 * length) the holder's object at +0x60 and -1. */
// NONMATCHING: module-only probe (with func_00503fb0.cpp and func_00cbb000.cpp, the walk and the
// thread's flag inlined) 54/216, 761 bytes against 790: the name table's address is rematerialised
// after each call where the base keeps it in a register across them (copies to r12, r14, r13), the
// pointers in other registers (name r13, type r15, object rbx in the base), and the no-name path
// joins the common tail where the base has the tail duplicated (its own `test rbx` and no entry test).
Animation013cfde0 FUN_013cfde0(Object013cfde0 *self, Holder013cfde0 *holder,
                               const Name *name) /* derived name */
{
    if (!holder)
        holder = self->unknown60->unknown380;
    Object016cd4a0 *entry = 0;
    Object016b9108 *animation;
    if (name->index == 0 || name->length() == 0) {
        animation = holder->unknown60;
    } else {
        entry = findNamed<Object016cd4a0>(*name, D_5822310);
        if (entry)
            name = &entry->name24;
        String01331840 packed;
        FUN_01331840(&packed, "%s_packed_anim", name->string());
        animation = findNamedOf<Object016b9108>(Name(packed), D_58b6458);
        if (!animation) {
            String01331840 text;
            FUN_01331840(&text, "%s_anim", name->string());
            animation = findNamedOf<Object016b9108>(Name(text), D_58b6450);
        }
    }
    Animation013cfde0 result;
    if (animation) {
        result.animation = animation;
        if (entry)
            result.frame = (int)entry->unknown28;
    }
    return result;
}
