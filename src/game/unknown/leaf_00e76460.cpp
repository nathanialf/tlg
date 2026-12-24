/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"
#include "tlg_hks.h"

/* derived names: the script C function "Count" (FUN_00e77a00's
 * registration names it, lea at 0xe784cc; its C name is unknown): with exactly one argument, a
 * type's name, pushes the count of objects of that type, of every type for
 * "Object" (a static of the function at 0x5a8d1d8, its guard at 0x5a8d1d0),
 * nil for a name that names no type or without the one argument; one
 * result. */
int FUN_00e76460(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        Name name = nameArgument(state, 1);
        static Name D_5a8d1d8("Object", false);
        if (name == D_5a8d1d8) {
            pushInteger(state, D_5945a38->count);
            return 1;
        }
        if (Type00503fb0 *type = D_5945a38->type(name)) {
            pushInteger(state, type->objects.count);
            return 1;
        }
    }
    pushNil(state);
    return 1;
}
