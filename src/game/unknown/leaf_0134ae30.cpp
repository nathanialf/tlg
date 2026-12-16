/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c73a8.h"

/* the base-object destructor (D2, FUN_0134ae30), inline in the class: the
 * body is empty and the 4 names are released from the last entry down, the
 * loop unrolled. Slot 2 below is the class's key function (cookbook 15220),
 * so this file emits the vtable and with it D1 (`jmp D2`), D0 and D2. */

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object016c73a8::add(const Name &name, unsigned value)
{
    entries[count].name = name;
    entries[count].value = value;
    ++count;
}
