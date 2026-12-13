/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c73a8.h"

/* derived name: the base-object destructor (D2, FUN_0134ae30): the body is
 * empty and the 4 names are released from the last entry down, the loop
 * unrolled. The destructor is the class's key function, so this file emits
 * the vtable. */
Object016c73a8::~Object016c73a8() {}

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object016c73a8::add(const Name &name, unsigned value)
{
    entries[count].name = name;
    entries[count].value = value;
    ++count;
}
