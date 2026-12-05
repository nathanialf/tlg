/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeba8.h"

/* derived name: the constructor (0x82d3d0): the base built from the name,
 * the names, arrays and references empty; then the body clears the
 * registered ints and the words from +0xf8 (one 28-byte clear after the
 * other stores) */
Object016aeba8::Object016aeba8(const Name &name) : Object016b9108(name)
{
    status = 0;
    lastOp = 0;
    manuallyUnload = 0;
    unknownf8 = 0;
    unknownfc = 0;
    unknown100 = 0;
    unknown104 = 0;
    unknown108 = 0;
    instantiateCounter = 0;
    unknown110 = 0;
}

/* derived name: FUN_0082d620, the key function (FUN_0082dde0 the deleting
 * one): the references at +0xc8 emptied with no room kept (clear(0), the
 * shared 0x138c8d0); then the members, last first, and the base */
Object016aeba8::~Object016aeba8()
{
    objectsc8.clear(0);
}
