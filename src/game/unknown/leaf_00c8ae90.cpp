/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_property00e78f90.h"
#include "tlg_game_type.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"

extern const char D_151e4fd; /* derived name: the key of the types' metatable */

/* FUN_00c8ae90: pushes a type to the script stack: a new user value, a
 * handle (tlg_game_property00e78f90.h's PropertyHandle00c91760) of no
 * object and the type's name (the object set after the handle is made, as
 * leaf_00c89360.cpp sets an object's: the name's index is cleared first),
 * with the metatable the registry holds under the address 0x151e4fd;
 * nothing is pushed for no type. setMetatable (leaf_00c8a940.cpp) is
 * inlined by the link: equal in the module only. derived name */
void FUN_00c8ae90(lua_State *state, const Type00503fb0 *type)
{
    if (!type)
        return;
    PropertyHandle00c91760 *handle =
        new (FUN_00dba890(state, sizeof(PropertyHandle00c91760))) PropertyHandle00c91760;
    handle->object = 0;
    handle->name = type->name;
    setMetatable(state, &D_151e4fd);
}
