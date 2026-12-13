/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be290.h"

static_assert(sizeof(Object016be290) == 0x310, "Object016be290"); /* FUN_00e96920 allocates 0x310 */

/* derived name: the constructor (FUN_00e96a80): the scene node built with
 * the name, the members in their order, then +0x2c0 and +0x2c8 cleared */
Object016be290::Object016be290(const Name &name)
    : Object016b85e0(name), unknown298(0), unknown2a0(0), unknown2a8(0), unknown2b0(4.0f),
      unknown2b4(0), unknown2b8(0), unknown2bc(-1), unknown2d0(0), unknown2e0(1), unknown2f0(1)
{
    unknown2c0 = 0;
    unknown2c8 = 0;
}

Object016be290::~Object016be290() {}
