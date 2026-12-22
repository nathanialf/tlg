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
// NONMATCHING: 395 of 395 bytes, 104/104 in a mini without leaf_00404620.cpp (round 2170S: the pointer copied from
// its slot before the tests, the kind kept as a bool, the choice made after the name's string is read, 0x7d75a9);
// with that unit KeptTable00724ca0::find has two callers and stays a call, FUN_00724ca0 becomes a jump to it and is
// held in line here (402 bytes): waits on FUN_00724ca0 (951 bytes for 932 with find in line)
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
                 (isCharacter ? static_cast<Character00724ca0 *>(object) : 0)->FUN_00724ca0(key));
    return 1;
}
