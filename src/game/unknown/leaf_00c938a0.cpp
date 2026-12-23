/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8af0.h"
#include "tlg_game_object00d6eeb0.h"

/* FUN_00c936d0 */
Object016b8af0::Object016b8af0(const Name &name) : Object016b9108(name)
{
    Member05938c40_38 *member = D_5938c40->unknown38;
    held48.set(member->textures.whiteTexture.get());
    held50.set(member->textures.whiteTexture.get());
    unknown30 = 1.0f;
    unknown34 = 1.0f;
    unknown38[0] = 0.0f;
    unknown38[1] = 0.0f;
    unknown38[2] = 0.0f;
    unknown38[3] = 0.0f;
    unknown60 = 0;
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00c93ac0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b8af0::~Object016b8af0() {}
