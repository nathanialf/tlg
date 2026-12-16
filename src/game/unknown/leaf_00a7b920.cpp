/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2430.h"

/* derived name: FUN_00a7b670, the constructor the factory FUN_00a7b510
 * calls on its 0x220 bytes: the base's constructor with the name, the
 * members' (the three arrays, the Object0134a810 at +0xf0 and its sibling at
 * +0x180 in line), then the body: 10 and 4 at +0x24, the two points, the
 * zero point at +0x50, the record emptied (`xor esi, esi; call 0x138c8d0`:
 * the shared array's clear, not the typed layer's),
 * then the fields from +0xa8 to +0xe8 zero (after the call) */
Object016b2430::Object016b2430(const Name &name) : Object016b9108(name)
{
    unknown24 = 10.0f;
    unknown28 = 4;
    unknown30.set(D_5828cc0.x, D_5828cc0.y, D_5828cc0.z, D_5828cc0.w);
    unknown40.set(D_5828cd0.x, D_5828cd0.y, D_5828cd0.z, D_5828cd0.w);
    unknown50.set(0, 0, 0, 0);
    record60.Object0134f620::clear(0);
    unknowna8 = 0;
    unknownb0 = 0;
    unknownb8 = 0;
    unknownc0 = 0;
    unknownc8 = 0;
    unknownd0 = 0;
    unknownd8 = 0;
    unknowne0 = 0;
    unknowne4 = 0;
    unknowne8 = 0;
}

/* derived name: the complete destructor: the body empties the record at
 * +0x60 (FUN_0138c8d0 with 0); then the members are destroyed, last first
 * (the Object0134a810 at +0xf0 with its destructor inlined, the blocks at
 * +0x90 and +0x78, the record), then the base's destructor is inlined (its
 * vptr store, then the two names). FUN_00a7ba90, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016b2430::~Object016b2430()
{
    record60.Object0134f620::clear(0);
}
