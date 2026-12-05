/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cd348.h"

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor
 * (FUN_01382c30, tlg_game_object016cd348.h, implicit) is inlined, and Object016b9108's in it.
 * FUN_00991670, slot 1, is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016b1738::~Object016b1738() {}

/* derived name: the constructor (0x991430, called by the creator
 * FUN_009912d0): the bases, the array empty, then the flag cleared and the
 * array made 64 values of 0 (the capacity made 64 exactly, the elements
 * cleared one by one, the unsigned count taken as at()'s int index: `cdqe` in the loop) */
Object016b1738::Object016b1738(const Name &name) : Object016cd348(name)
{
    flag = 0;
    values50.resize(64);
    for (unsigned i = 0; i < values50.size(); ++i)
        values50.at(i) = 0;
}
