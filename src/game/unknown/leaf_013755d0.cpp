/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"

/* derived name: FUN_013755d0, the destructor of the class whose vtable is at
 * 0x16cc478: when the array at +0x390 holds any, its references are dropped,
 * first to last, and the count cleared (an empty array's count is not
 * stored: `cmp dword [r14+0x398], 0; je 0x13756fa`, past the store); then
 * the base's destructor 0x13752a0 runs as a tail call. FUN_01375710, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016cc478::~Object016cc478()
{
    if (array390.size())
        array390.removeAll();
}
