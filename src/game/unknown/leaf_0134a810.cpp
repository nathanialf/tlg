/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object0134a810.h"

/* derived name: the complete destructor of the class whose vtable is at
 * 0x16c7328 (tlg_game_object0134a810.h): it stores the vtable and releases
 * the block of its array at +0x68 (the array's destructor, FUN_00ebf3f0 in
 * line), defined empty. The destructor is
 * the class's key function, so this file emits the vtable; the deleting one
 * is the compiler's. */
Object0134a810::~Object0134a810() {}

void Object0134a810::startAgain()
{
    unknown30 = 0;
    unknown38 = 0;
    unknown3c = 0.0f;
    unknown40 = 1;
    unknown44 = 0;
    _mm_store_ps(&hit.x, _mm_setzero_ps()); /* one aligned store (0xa7bf63) */
    areaId = 0;
    vectors.removeAll();
    unknown60 = 0;
}
