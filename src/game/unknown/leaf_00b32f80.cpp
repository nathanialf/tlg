/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00b32f80.h"

/* derived names: the constructor (FUN_00b32dd0): the base's constructor,
 * then the members (the bounds made empty, the cleared pointers, the
 * array), then the allocator of 0x20000 bytes, the compressor and the mesh
 * process made with new, the tile cache made through the hook, and the
 * state after it cleared. */
// NONMATCHING: equal in the module, refused by the layout (land817): the call at +0xe to Object016b5608's constructor has no
// target in the base.
Object00b32f80::Object00b32f80()
    : boundsMin(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f),
      boundsMax(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f), tileCache(0), unknown178(0),
      unknown180(0), unknown188(0), unknown208(-1), unknown210(0), unknown218(0), unknown220(0)
{
    allocator = new Object01393650(0x20000);
    compressor = new Object016cede8;
    process = new Object01393730;
    tileCache = Record00b32f80::create();
    unknown168 = 0;
    unknown130 = 0;
    memset(unknown194, 0, sizeof(unknown194));
}

/* derived names: the complete destructor of a class whose vtable is at
 * 0x16b55a0 (config/vtables.derived.base.txt; stored by FUN_00908b80 FUN_00b32dd0 FUN_00b32f80 FUN_00b32fc0),
 * slot 0 of it: it stores the vtable, calls the class's FUN_00b337e0 on the
 * object, then runs the destructors of its members in reverse order, 0x134f620 on the one at +0x1f0,
 * each written as a free function on its record, then its base's destructor
 * FUN_00b34150 (which stores its own class's vtable first; its row named for it,
 * D15) as a tail call. FUN_00b32fc0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object00b32f80::~Object00b32f80()
{
    FUN_00b337e0();
}
