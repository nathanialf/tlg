/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7938.h"

/* FUN_00be09c0: slot 8 of the vtable at 0x16b7938: under the reader lock at
 * +0x50 (taken by FUN_01331c10, given back through the address kept) every
 * reference of the record at +0x70 dropped and its count cleared, the
 * references at +0x58 and +0x60 emptied by compare-and-swap, and the name at
 * +0x2c made the empty one (entry 0's count raised, the old one dropped) */
void Object016b7938::slot8()
{
    FUN_01331c10(&lock50);
    record70.removeAll();
    held58.clear();
    held60.clear();
    name2c = Name();
    __sync_fetch_and_sub(&lock50.count, 1);
}
