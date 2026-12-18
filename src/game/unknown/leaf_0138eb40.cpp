/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cea00.h"

/* derived name: Object016cea48's complete destructor (tlg_game_object016cea00.h): the
 * body is empty and the names
 * are released from the last entry down. FUN_0138ed60, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cea48::~Object016cea48() {}

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object016cea48::add(const Name &name, unsigned value)
{
    list.entries[list.count].name = name;
    list.entries[list.count].value = value;
    ++list.count;
}
