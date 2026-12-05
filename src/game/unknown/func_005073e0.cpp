/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aad50.h"

/* 0x5073e0: the base made, the members empty or set, then a value-
 * initialised Object016cae70 made and held at +0x110 */
// NONMATCHING: equal except the three argument moves the link drops (`mov edx, -1; xor ecx, ecx; xor r8d, r8d` before the call of 0xd68470: DeadArgumentElimination makes them undef, cookbook 13401)
Object016aad50::Object016aad50(const Name &name)
    : Object016c81c0(name, 0xffffffff, 0, 0), unknownf0(0), unknown130(0), unknown180(0),
      smallAnimalDebugDisp(0)
{
    unknownc8 = 0;
    condorInterrestRange = 4.0f;
    unknownd0 = 0;
    unknown110.set(new Object016cae70());
}
