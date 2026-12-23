/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8a48.h"
#include "tlg_game_object00d6eeb0.h"

/* FUN_00c92730 */
Object016b8a48::Object016b8a48(const Name &name) : Object016b9108(name)
{
    Member05938c40_38 *member = D_5938c40->unknown38;
    held28.set(member->textures.whiteTexture.get());
    held30.set(member->textures.normalTexture.get());
    held38.set(member->textures.whiteTexture.get());
    held40.set(member->textures.whiteTexture.get());
    held48.set(member->textures.blackTexture.get());
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00c92e50, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b8a48::~Object016b8a48() {}
