/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cea00.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16cead8 (tlg_game_object016cea00.h): it stores the vtable and destroys
 * the list's one Name at +0x14 (the reference released, the index cleared); the
 * deleting one 0x138ec90 is the compiler's (the cleared index is a dead
 * store before operator delete there). The destructor is the class's key
 * function, so this file emits the vtable. */
Object0138ec40::~Object0138ec40() {}

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object0138ec40::add(const Name &name, unsigned value)
{
    list.entries[list.count].name = name;
    list.entries[list.count].value = value;
    ++list.count;
}
