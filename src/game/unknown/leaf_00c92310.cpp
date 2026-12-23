/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8a10.h"

Object016b8a10::Object016b8a10(const Name &name) : Object016ba268(name), flags78(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    held40.set(defaults->textures.whiteTexture.get());
    held48.set(defaults->textures.normalTexture.get());
    definition.clear();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_00d30550 runs
 * as a tail call. FUN_00c925b0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016b8a10::~Object016b8a10() {}
