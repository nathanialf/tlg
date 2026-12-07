/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object00d24340.h"
#include "tlg_game_object016b7148.h"

/* derived name: 0xd665c0, not written (leaf_00b8a230.cpp) */
void FUN_00d665c0(Object016baa48 *element);

/* derived names: slot 8 of Object016b7148: the object's set (the one at
 * +0x88 when there, else +0x80) gets its Object00b89eb0 when it has none
 * (made and filled, without FUN_00b8a310); unless bit 6 of the flags is set,
 * the buffer at +0xa8 goes to FUN_00d665c0; the listener at +0x98 is handed
 * a reference to the object; then FUN_00bc4970 with 1. The renderer itself
 * is not read. */
void Object016b7148::prepare(Object00d24340 *object)
{
    Object00b8a230 *set = object->set();
    if (set && !set->unknown38) {
        Object00b89eb0 *made = new Object00b89eb0;
        made->FUN_00b89f00(set);
        set->unknown38 = made;
    }
    if (!(object->flags38 & 0x40)) {
        if (Object016baa48 *buffer = object->buffer().get())
            FUN_00d665c0(buffer);
    }
    if (object->unknown98)
        object->unknown98->slot5(Ref00503fb0<Object00d24340>(object));
    FUN_00bc4970(object, 1);
}
