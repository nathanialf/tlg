/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: a script C function: the object the character its first
 * argument names keeps under the name its second argument holds, pushed
 * (nil for none: FUN_00c89360 pushes nil for null); 1 result, 0 for no
 * character */
// NONMATCHING: 21/104 (round 618D): the cast's second type walk (FUN_007d8be0's residual: the base enters it past
// the type itself and keeps "not found" in r13b) and FUN_00724ca0 a call where the base calls it as here
int FUN_007d7490(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5814e08))
        return 0;
    Character00724ca0 *character = static_cast<Character00724ca0 *>(kindOf(object, D_5814e08));
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    FUN_00c89360(state, character->findKept(name.string()));
    return 1;
}
