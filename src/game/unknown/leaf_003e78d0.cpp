/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9200.h"

/* derived name: the complete destructor of Object016a9200
 * (tlg_game_object016a9200.h): the body is empty and the base's
 * destructor is inlined (its vptr store, then the two names). FUN_003e7950,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016a9200::~Object016a9200() {}

Float4 Object016a9200::translation() const
{
    return offsetTrs;
}

Float4 Object016a9200::rotation() const
{
    return offsetRot;
}
