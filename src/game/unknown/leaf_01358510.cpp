/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb0c0.h"

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0). It is the class's key function, so
 * this file emits the vtable and with it the inline destructors: the
 * base-object one (D2, FUN_01358510), the complete one (D1, FUN_01358430, a
 * jump to the D2) and the deleting one (D0, FUN_01358690). */
void Object016cb0c0::add(const Name &name, unsigned value)
{
    entries[count].name = name;
    entries[count].value = value;
    ++count;
}
