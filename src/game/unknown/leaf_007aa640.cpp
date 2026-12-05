/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016addb8.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* derived name: the complete destructor: the scene node at +0x48 handed to
 * FUN_00c57220 and the object at +0xf8 to FUN_00c5a160, then the node at
 * +0xb0 let go as the base's destructor does, then the members destroyed,
 * the last first, and the base's destructor FUN_007a7960 run as a tail
 * call. FUN_007aa8e0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016addb8::~Object016addb8()
{
    FUN_00c57220(node48.get());
    FUN_00c5a160(heldf8.get());
    unknownb0.get()->clearUnknown68();
    unknownb0.get()->clearUnknown70();
    if (unknownb0.get()->unknown28)
        FUN_00c5a160(unknownb0.get());
}
