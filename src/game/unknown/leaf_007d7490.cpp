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
// NONMATCHING: 25/104 in a mini with leaf_00c91140.cpp, leaf_00c89360.cpp and leaf_00d66e30.cpp (round 908E), 379
// bytes against 395. The object is read from its slot (the copy of the slot that gave 63/104 and 383 bytes was a
// statement with no instruction of its own and is removed by ruling); the frame differs from instruction 8 on.
// Under that: the base keeps the cast's "not found" in r13b over FUN_00c91140 and makes the choice after the
// name's string is read (`test r13b, r13b; cmovne r14, rax` at 0x7d75a9), the name's index spilled; this build
// chooses before the call. Not worked further.
int FUN_007d7490(lua_State *state)
{
    Object016b9108 *argument = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &argument);
    if (!argument || !isA(argument, D_5814e08))
        return 0;
    Character00724ca0 *character =
        isA(argument, D_5814e08) ? static_cast<Character00724ca0 *>(argument) : 0;
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    FUN_00c89360(state, character->findKept(name.string()));
    return 1;
}
