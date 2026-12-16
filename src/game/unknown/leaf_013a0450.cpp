/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d0300.h"

/* derived name: the complete destructor (FUN_013a0450): the body is empty;
 * the members are released, last first, then the base's destructor is
 * inlined (its vptr store, then the two names). FUN_013a0520, slot 1, is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016d0300::~Object016d0300() {}

/* derived name: the complete destructor (FUN_0139ef10): FUN_013a0090 on the object,
 * then the members released, last first, and the base's destructor inlined.
 * FUN_0139f070, slot 1, is the deleting one. */
Object016d0338::~Object016d0338()
{
    FUN_013a0090(this);
}

/* derived name: the complete destructor (FUN_0139f1d0): FUN_013a0090 on the object,
 * then the members released, last first, and the base's destructor inlined.
 * FUN_0139f330, slot 1, is the deleting one. */
Object016d03a8::~Object016d03a8()
{
    FUN_013a0090(this);
}

/* derived name: the complete destructor (FUN_0139f490): FUN_013a0090 on the object,
 * then the members released, last first, and the base's destructor inlined.
 * FUN_0139f5f0, slot 1, is the deleting one. */
Object016d0418::~Object016d0418()
{
    FUN_013a0090(this);
}

/* derived name: the complete destructor (FUN_0139f750): FUN_0139fb70 on the object,
 * then the members released, last first, and the base's destructor inlined.
 * FUN_0139f8b0, slot 1, is the deleting one. */
Object016d0488::~Object016d0488()
{
    FUN_0139fb70(this);
}

/* derived name: the complete destructor (FUN_0139fa10): FUN_0139fb70 on the object,
 * then the members released, last first, and the base's destructor inlined.
 * FUN_0139fdd0, slot 1, is the deleting one. */
Object016d04f8::~Object016d04f8()
{
    FUN_0139fb70(this);
}

/* derived name: the complete destructor (FUN_0139ff30): FUN_013a0090 on the object,
 * then the members released, last first, and the base's destructor inlined.
 * FUN_013a02f0, slot 1, is the deleting one. */
Object016d0568::~Object016d0568()
{
    FUN_013a0090(this);
}
