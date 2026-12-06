/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b7108.h"

/* an element of the array at +0x60 is of the class of the game's default
 * slot object (tlg_game_object01388080.h's Slot05938c40_38: the two are
 * compared as pointers of one type); the object made for it is at +0x38. */
typedef Slot05938c40_38 Element00b8a230; /* derived name */

/* derived names: one of the three objects at +0x48 to +0x58: its flags at
 * +0x68 */
struct Part00b8a230 { /* derived name */
    u8 unknown0[0x68];
    unsigned flags; /* +0x68 */
};

struct Object00b8a230 { /* derived name */
    u8 unknown0[0x48];
    Part00b8a230 *unknown48;                    /* +0x48 */
    Part00b8a230 *unknown50;                    /* +0x50 */
    Part00b8a230 *unknown58;                    /* +0x58 */
    Array05943280<Element00b8a230 *> unknown60; /* +0x60 */
};

/* derived names: fills the object from the element (0xb89580, 1,907
 * bytes, not written: 24 callers); true when it could */
int FUN_00b89580(Object016b7108 *self, Element00b8a230 *source, int unknown2, int unknown3,
                 void *unknown4, int unknown5);

/* derived name: 0xd665c0, not written */
void FUN_00d665c0(Element00b8a230 *element);

/* derived names: when the array at +0x60 has an element at the index that
 * is not the game's default one and has no object at +0x38 yet, one is made
 * and filled from the element (FUN_00b89580 with 8, 1, 0, 0): filled, the
 * element is handed to FUN_00d665c0 and keeps the object; else the object
 * is deleted. Then bit 30 of the flags of the three objects at +0x48 to
 * +0x58 is set, for each that is there. Called from FUN_005330f0 with 13. */
void FUN_00b8a230(Object00b8a230 *self, int index) /* derived name */
{
    if (unsigned(index) < self->unknown60.size()) {
        const Slot05938c40_38 *defaultSlot = D_5938c40->unknown38->unknown20;
        Element00b8a230 *element = self->unknown60.at(index);
        if (element != defaultSlot && element && !element->unknown38) {
            Object016b7108 *object = new Object016b7108;
            if (FUN_00b89580(object, element, 8, 1, 0, 0)) {
                FUN_00d665c0(element);
                element->unknown38 = object;
            } else {
                delete object;
            }
        }
    }
    if (self->unknown48)
        self->unknown48->flags |= 0x40000000;
    if (self->unknown50)
        self->unknown50->flags |= 0x40000000;
    if (self->unknown58)
        self->unknown58->flags |= 0x40000000;
}
