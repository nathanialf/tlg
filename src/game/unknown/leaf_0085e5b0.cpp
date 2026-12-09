/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016cc130.h"

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0x1a8];
    int unknown1a8; /* +0x1a8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: whether a condition holds for the argument (2,751 bytes,
 * not written: a switch over the condition's kind at +0x24) */
int FUN_0086db30(Object016b9108 *condition, Argument016cc130 *argument); /* derived name */

/* derived names: whether every condition of the group holds */
static inline bool holds(Object016cc130 *group, Argument016cc130 *argument)
{
    Array01343a80<Ref00503fb0<Object016b9108>> &conditions = group->references();
    for (unsigned i = 0; i < conditions.size(); ++i)
        if (!FUN_0086db30(conditions.at(i).get(), argument))
            return false;
    return true;
}

/* slot 5: nothing while bit 1 of the flags at +0x70 is set; with bit 2 the
 * argument's kind must agree with bits 3 and 4 (0x20 wants 8 of them, 8
 * either, any other kind bit 4); the object's own children run with the
 * int at +0x1a8 of the object at 0x5938c40 and the argument's first quad,
 * one of them on; one group of +0x78 whose conditions all hold
 * (FUN_0086db30); then 1 with bit 6, else the children of +0x58 asked as
 * Object016af078's slot 5 asks them: with bit 0 the first that answers
 * ends it, without it all are asked and the answers ORed (that slot's
 * body, FUN_00869ec0) */
// NONMATCHING: 17/255, 883 bytes for 886 (mini with leaf_00869ec0.cpp, round 1628C, 2 compiles): the
// blocks in the base's order but the registers: the base keeps this in r13 and the argument in r14
// and spills the first loop's flag, the result in r15d; here this is spilled at the entry and the
// result is r12d. Written with Object016af078::slot5 called for the all-asked mode the link keeps the
// call (604 bytes): the base has that body in line, so both loops are written here.
int Object016af038::slot5(Argument016cc130 *argument)
{
    if (flags70 & 2)
        return 0;
    if (flags70 & 4) {
        const int kind = argument->kind38;
        if (kind == 0x20) {
            if ((flags70 & 0x18) != 8)
                return 0;
        } else if (kind == 8) {
            if (!(flags70 & 0x18))
                return 0;
        } else if (!(flags70 & 0x10))
            return 0;
    }
    Array01343a80<Ref00503fb0<Object016b9108>> &own = references();
    if (const unsigned number = own.size()) {
        int on = 0;
        for (unsigned i = 0; i < number; ++i) {
            static_cast<Child00869ec0 *>(own.at(i).get())
                ->slot5(D_5938c40->unknown1a8, argument->unknown0);
            if (static_cast<Child00869ec0 *>(own.at(i).get())->unknown48)
                on = 1;
        }
        if (!on)
            return 0;
    }
    if (groups78.size()) {
        unsigned i = 0;
        while (!holds(static_cast<Object016cc130 *>(groups78.at(i).get()), argument))
            if (++i >= groups78.size())
                return 0;
    }
    if (flags70 & 0x40)
        return 1;
    const unsigned count = children58.size();
    if (!(flags70 & 1)) {
        int result = 0;
        for (unsigned i = 0; i < count; ++i) {
            Object016cc130 *child = static_cast<Object016cc130 *>(children58.at(i).get());
            Array01343a80<Ref00503fb0<Object016b9108>> &references = child->references();
            const unsigned number = references.size();
            int on = 0;
            int off = 0;
            for (unsigned j = 0; j < number; ++j) {
                static_cast<Child00869ec0 *>(references.at(j).get())
                    ->slot5(D_5938c40->unknown1a8, argument->unknown0);
                if (static_cast<Child00869ec0 *>(references.at(j).get())->unknown48)
                    on = 1;
                else
                    off = 1;
            }
            const int flags = child->flags();
            int value = 0;
            if (number == 0 || (on && !(off && (flags & 2))))
                value = (flags & 1) ? 1 : child->slot5(argument);
            result |= value;
        }
        return result;
    }
    for (unsigned i = 0; i < count; ++i) {
        Object016cc130 *child = static_cast<Object016cc130 *>(children58.at(i).get());
        Array01343a80<Ref00503fb0<Object016b9108>> &references = child->references();
        const unsigned number = references.size();
        int on = 0;
        int off = 0;
        for (unsigned j = 0; j < number; ++j) {
            static_cast<Child00869ec0 *>(references.at(j).get())
                ->slot5(D_5938c40->unknown1a8, argument->unknown0);
            if (static_cast<Child00869ec0 *>(references.at(j).get())->unknown48)
                on = 1;
            else
                off = 1;
        }
        const int flags = child->flags();
        if (number == 0 || (on && !(off && (flags & 2))))
            if ((flags & 1) || child->slot5(argument))
                return 1;
    }
    return 0;
}
