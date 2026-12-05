/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c1b7f0.h"

/* derived name: the complete destructor: the body is empty; the Name at
 * +0x28 is released, then the base's destructor is inlined (its vptr store,
 * then the two names). FUN_00c1b8b0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
/* derived name: the constructor, out of line in the class's unit: the
 * base's constructor, then the int, the Name and the pointer, each zero.
 * The link inlines it in every derived class's constructor (no copy of it
 * is left in the executable), after each unit has vectorised its stores
 * without it (round 728E: FUN_00fe1e30's floats) */
Object00c1b7f0::Object00c1b7f0(const Name &name) : Object016b9108(name), unknown24(0), unknown30(0)
{
}

Object00c1b7f0::~Object00c1b7f0() {}
