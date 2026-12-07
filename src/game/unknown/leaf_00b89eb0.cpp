/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b89eb0.h"

/* derived names: the complete destructor of a class whose vtable is at
 * 0x16b7128 (config/vtables.derived.base.txt; stored by the constructors
 * FUN_005330f0, FUN_00815930, FUN_0081e8d0 and FUN_00b91cc0 and by the
 * destructors FUN_00b89eb0 and FUN_00b89ed0): it stores the vtable, clears the
 * pointer at +0x20 and runs its base's destructor FUN_00bc3780 as a tail call.
 * FUN_00bc3780 stores its own class's vtable (0x16b7670, Object016b7670) after its
 * canary set-up and is tail-called the same way by the destructors
 * FUN_00bc3b10 and FUN_013c96e0 of two more classes: the base destructor, its
 * row named for it (D15). FUN_00b89ed0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable
 * (the class in tlg_game_object00b89eb0.h). */
Object00b89eb0::~Object00b89eb0()
{
    unknown20 = 0;
}

/* derived names: fills the object from the element (0xb89580, not
 * written; leaf_00b8a230.cpp) and 0xd665c0 */
int FUN_00b89580(Object016b7108 *self, Object016baa48 *source, int unknown2, int unknown3,
                 void *unknown4, int unknown5);
void FUN_00d665c0(Object016baa48 *element);

/* derived name: an element given an object at +0x38, filled from it with
 * the kind given (as FUN_00b8a230 does): filled, the element is handed to
 * FUN_00d665c0 and keeps the object; else the object is deleted */
static inline void makeObject(Object016baa48 *element, int kind)
{
    Object016b7108 *object = new Object016b7108;
    if (FUN_00b89580(object, element, kind, 1, 0, 0)) {
        FUN_00d665c0(element);
        element->setObject(object);
    } else {
        delete object;
    }
}

/* derived names: the set kept at +0x20, and an object made for each of its
 * parts (+0x48 with 9, +0x50 with 2, +0x58 with 8) and for each element of
 * its array but the game's default one (with 8); then bit 30 of the flags:
 * set on the first two parts unless the array's twelfth element is there,
 * set on the third, and on every element but the twelfth */
// NONMATCHING: 153/228, 809/804 bytes single-unit (5 compiles): the parts, the first loop but for the
// default's read (above the bound check here, below it in the base, 0xb8a098), and the twelfth's test in
// the in-range arm are the base's; left: the twelfth's range test is `count < 12` into its own false block
// in the base (`cmp eax, 0xc; jb`, 0xb8a13e) and its two compares not short-circuited (the default read
// before the null test, `setne; setne; and`); the last loop reads the default before the null test
// (0xb8a1d4)
void Object00b89eb0::FUN_00b89f00(Object00b8a230 *source)
{
    unknown20 = source;
    if (source->unknown48 && !source->unknown48->object())
        makeObject(source->unknown48, 9);
    if (source->unknown50 && !source->unknown50->object())
        makeObject(source->unknown50, 2);
    if (source->unknown58 && !source->unknown58->object())
        makeObject(source->unknown58, 8);
    for (unsigned i = 0; i < source->unknown60.size(); ++i) {
        const Object016baa48 *defaultSlot = D_5938c40->unknown38->unknown20;
        Object016baa48 *element = source->element(i);
        if (element != defaultSlot && element && !element->object())
            makeObject(element, 8);
    }
    bool hasTwelfth;
    if (11 < source->unknown60.size()) {
        Object016baa48 *twelfth = source->unknown60.at(11);
        hasTwelfth = twelfth && twelfth != D_5938c40->unknown38->unknown20;
    } else {
        hasTwelfth = false;
    }
    if (source->unknown48)
        source->unknown48->flags = (source->unknown48->flags & ~0x40000000u) | unsigned(!hasTwelfth)
                                                                                   << 30;
    if (source->unknown50)
        source->unknown50->flags = (source->unknown50->flags & ~0x40000000u) | unsigned(!hasTwelfth)
                                                                                   << 30;
    if (source->unknown58)
        source->unknown58->flags |= 0x40000000;
    for (unsigned i = 0; i < source->unknown60.size(); ++i) {
        Object016baa48 *element = source->element(i);
        if (element != D_5938c40->unknown38->unknown20 && element)
            element->flags = (element->flags & ~0x40000000u) | unsigned(i != 11) << 30;
    }
}
