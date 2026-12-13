/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb8b0.h"

/* derived name: the complete destructor: the body is empty and the names
 * are released from the last entry down. FUN_0136bba0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cb8b0::~Object016cb8b0() {}

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object016cb8b0::add(const Name &name, unsigned value)
{
    list.entries[list.count].name = name;
    list.entries[list.count].value = value;
    ++list.count;
}
