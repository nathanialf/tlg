/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b89eb0.h"

/* derived names: fills the object from the element (0xb89580, 1,907
 * bytes, not written: 24 callers); true when it could */
int FUN_00b89580(Object016b7108 *self, Object016baa48 *source, int unknown2, int unknown3,
                 void *unknown4, int unknown5);

/* derived name: 0xd665c0, not written */
void FUN_00d665c0(Object016baa48 *element);

/* derived names: when the array at +0x60 has an element at the index that
 * is not the game's default one and has no object at +0x38 yet, one is made
 * and filled from the element (FUN_00b89580 with 8, 1, 0, 0): filled, the
 * element is handed to FUN_00d665c0 and keeps the object; else the object
 * is deleted. Then bit 30 of the flags of the three objects at +0x48 to
 * +0x58 is set, for each that is there. Called from FUN_005330f0 with 13. */
void FUN_00b8a230(Object00b8a230 *self, int index) /* derived name */
{
    if (unsigned(index) < self->unknown60.size()) {
        const Object016baa48 *defaultSlot = D_5938c40->unknown38->streamBuffer.get();
        Object016baa48 *element = self->unknown60.at(index);
        if (element != defaultSlot && element && !element->object()) {
            Object016b7108 *object = new Object016b7108;
            if (FUN_00b89580(object, element, 8, 1, 0, 0)) {
                FUN_00d665c0(element);
                element->setObject(object);
            } else {
                delete object;
            }
        }
    }
    if (self->unknown48)
        self->unknown48->buffer.header.flags |= 0x40000000;
    if (self->unknown50)
        self->unknown50->buffer.header.flags |= 0x40000000;
    if (self->unknown58)
        self->unknown58->buffer.header.flags |= 0x40000000;
}
