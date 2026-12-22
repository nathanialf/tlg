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
int FUN_007d7490(lua_State *state)
{
    Object016b9108 *argument = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &argument);
    Object016b9108 *object = argument;
    if (!object || !isA(object, D_5814e08))
        return 0;
    const bool isCharacter = isA(object, D_5814e08);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    const char *key = name.string();
    FUN_00c89360(state,
                 (isCharacter ? static_cast<Object016ac7c8 *>(object) : 0)->FUN_00724ca0(key));
    return 1;
}
