/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00c29c00.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b8488 (config/vtables.derived.base.txt; stored by its constructors
 * FUN_007d9220 and on): it stores the vtable, runs FUN_00c2a490 and then
 * 0x134f620 (the record's destructor, leaf_006e0a80.cpp's) on its member at
 * +0x238, and its base's destructor FUN_00c55550 as a tail call.
 * FUN_00c29c40, slot 1, is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object00c29c00::~Object00c29c00()
{
    FUN_00c2a490(&Decal);
}

/* the constructor: no copy of its own in the executable (the link inlines it
 * in each creator) */
Object00c29c00::Object00c29c00(const Name &name)
    : Object016b85e0(name), boundsMin(1.0e9f, 1.0e9f, 1.0e9f, 1.0f),
      boundsMax(-1.0e9f, -1.0e9f, -1.0e9f, 1.0f)
{
}
