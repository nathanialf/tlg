/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived names: slot 5 of the vtable at 0x16c6418 (its pointer at
 * 0x16c6450), one of the vtables whose slot 0 is the destructor of
 * Object013a6a50 (FUN_013a6a50; tlg_game_object016c81c0.h's Object016c6418):
 * for each entry of the list at +0x10 (the count at +0x18) of the object at
 * +0x90 of the one the pointer at 0x57c9390 holds whose int at +0x8 is set
 * and whose record at +0x120 has its int at +0x38 set, hands FUN_00c20c00 the
 * member at +0x31e30 of a view: the one the object at +0x98 holds at +0x28,
 * or, while bit 0 of its flags at +0x134 is set, the one the object the
 * pointer at 0x5938c40 holds in its array at +0x58 at the index at +0x88,
 * and the record. The object itself is not read. */
class Object013a6a50; /* derived name */

void FUN_01336680(Object013a6a50 *) /* derived name */
{
    Object00217450 *list = D_57c9390->list90();
    for (u32 i = 0; i < list->objects.size(); ++i) {
        Object00214e10 *entry = list->objects.at(i);
        if (entry->unknown8 == 0)
            continue;
        Object016c70d0 *record = entry->held120.get();
        if (record->records30.size() == 0)
            continue;
        FUN_00c20c00(&D_57c9390->currentView()->holder31e30, record);
    }
}
