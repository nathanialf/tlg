/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: calls slot 6 of the object at +0xa0, when there is one,
 * with the object itself; then sets the int at +0x1e4 of the object at +0x28
 * of each element of the array at +0x68 (where it is set); then, when the
 * object D_5835fb0 points to exists, hands the object to FUN_00bc4970 with
 * 0, as a tail call. Slot 7 of the vtable at 0x16b83f0 and of five more
 * (0x16ae948, 0x16ba1d8, 0x16ba778, 0x16d18f8, 0x16d2f18 hold it), slot 8
 * of each being FUN_00d243c0. Class and method unknown. */
struct Object00d24340; /* derived name */

class Target00d24340 /* derived name */
{
  public:
    virtual void slot0();                      /* derived name; not traced */
    virtual void slot1();                      /* derived name; not traced */
    virtual void slot2();                      /* derived name; not traced */
    virtual void slot3();                      /* derived name; not traced */
    virtual void slot4();                      /* derived name; not traced */
    virtual void slot5();                      /* derived name; not traced */
    virtual void slot6(Object00d24340 *owner); /* derived name */
};

struct Part00d24340 { /* derived name */
    u8 unknown0[0x1e4];
    int unknown1e4; /* +0x1e4 */
};

struct Element00d24340 { /* derived name */
    u8 unknown0[0x28];
    Part00d24340 *unknown28; /* +0x28 */
};

struct Object00d24340 { /* derived name */
    u8 unknown0[0x68];
    Array05943280<Element00d24340 *> unknown68; /* +0x68 */
    u8 unknown80[0xa0 - 0x80];
    Target00d24340 *unknowna0; /* +0xa0 */
};

struct Object05835fb0; /* derived name; leaf_00df2f80.cpp */
extern Object05835fb0 *D_5835fb0;

void FUN_00bc4970(Object00d24340 *object, int value); /* derived name; not traced */

void FUN_00d24340(Object00d24340 *self) /* derived name */
{
    if (self->unknowna0)
        self->unknowna0->slot6(self);
    for (unsigned i = 0; i < self->unknown68.size(); ++i) {
        Part00d24340 *part = self->unknown68.at(i)->unknown28;
        if (part)
            part->unknown1e4 = 1;
    }
    if (D_5835fb0)
        FUN_00bc4970(self, 0);
}
