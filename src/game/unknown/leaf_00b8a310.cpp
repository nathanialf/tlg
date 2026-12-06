/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b89eb0.h"

/* derived names: fills a slot's object from another slot through the device
 * context (0xb89d00, 425 bytes, not written: the source's kind at +0x40
 * must be 1 or 2, and the context's slot 19 maps the object's buffer) */
void FUN_00b89d00(Object016b7108 *self, JsDeviceContext *context, Slot05938c40_38 *source,
                  int unknown3); /* derived name */

/* derived names: every slot of the object's set that has an object of its
 * own is filled from the slot at the same place of the source's set: the
 * three parts (the first is always there; the objects are read before the
 * first call), then the array's elements, a source without that element
 * giving null. Called from FUN_005330f0 with the device context and 0. */
// NONMATCHING: 277 bytes against 293, every instruction's shape the base's;
// the residual is one allocation: the base keeps the last argument in a
// register (r15d, then r14d) with the object on the frame until the loop
// and the select's zero written again at each use (`mov edx, 0` twice at
// 0xb8a3e5), this build keeps the object in r12 and the zero in r14 with
// the last argument on the frame. Four compiles.
void Object00b89eb0::FUN_00b8a310(JsDeviceContext *context, Object00b8a230 *source, int unknown3)
{
    Object00b8a230 *set = unknown20;
    Object016b7108 *first = set->unknown48->unknown38;
    Object016b7108 *second = set->unknown50 ? set->unknown50->unknown38 : 0;
    Object016b7108 *third = set->unknown58 ? set->unknown58->unknown38 : 0;
    if (first)
        FUN_00b89d00(first, context, source->unknown48, unknown3);
    if (second)
        FUN_00b89d00(second, context, source->unknown50, unknown3);
    if (third)
        FUN_00b89d00(third, context, source->unknown58, unknown3);
    for (unsigned i = 0; i < unknown20->unknown60.size(); ++i) {
        const Slot05938c40_38 *defaultSlot = D_5938c40->unknown38->unknown20;
        Slot05938c40_38 *element = unknown20->element(i);
        if (element != defaultSlot && element && element->unknown38) {
            Slot05938c40_38 *from = source->element(i);
            FUN_00b89d00(element->unknown38, context, from != defaultSlot ? from : 0, unknown3);
        }
    }
}
