/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc170.h"

/* derived name: the complete destructor of the class whose vtable is at
 * 0x16cc170 (tlg_game_object016cc170.h): the body is empty and the names
 * are released from the last entry down. FUN_01371e20, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cc170::~Object016cc170() {}

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object016cc170::add(const Name &name, unsigned value)
{
    list.entries[list.count].name = name;
    list.entries[list.count].value = value;
    ++list.count;
}
