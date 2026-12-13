/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c73f0.h"

/* derived name: the complete destructor (FUN_0134b170): the body is empty
 * and the 3 names are released from the last entry down (+0x24, +0x1c, then
 * +0x14), no base called; the deleting one 0x134b430 is the compiler's. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016c73f0::~Object016c73f0() {}

/* slot 2 (derived name): the append, the same body as FUN_013883d0's (the
 * linker folded the copies at 0x13883d0) */
void Object016c73f0::add(const Name &name, unsigned value)
{
    entries[count].name = name;
    entries[count].value = value;
    ++count;
}
