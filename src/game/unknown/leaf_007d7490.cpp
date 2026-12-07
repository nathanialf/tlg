/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* the object when it is a character (its type D_5814e08 or one derived from it), else null: the
 * answer is a choice of the pointer handed in, made before the function is held in line
 * (cookbook 16862) */
static inline Character00724ca0 *castCharacter(Object016b9108 *object) /* derived name */
{
    return isA(object, D_5814e08) ? static_cast<Character00724ca0 *>(object) : 0;
}

/* derived name: a script C function: the object the character its first
 * argument names keeps under the name its second argument holds, pushed
 * (nil for none: FUN_00c89360 pushes nil for null); 1 result, 0 for no
 * character */
// NONMATCHING: 63/104, 383 bytes against 395 in a mini with leaf_00c91140.cpp, leaf_00c89360.cpp,
// leaf_00d66e30.cpp and func_00503fb0.cpp (round 1587B; 25/104, 379 bytes before): with the cast its own
// inline function (cookbook 16862) the walk keeps the "not found" flag as the base. Left: the base
// keeps the flag in r13b over FUN_00c91140 and selects after it (`test r13b, r13b; cmovne r14, rax` at
// 0x7d75a9, the name's index spilled to -0x88); this build selects before the call (flag in dl).
int FUN_007d7490(lua_State *state)
{
    Object016b9108 *argument = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &argument);
    if (!argument || !isA(argument, D_5814e08))
        return 0;
    Character00724ca0 *character = castCharacter(argument);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    FUN_00c89360(state, character->findKept(name.string()));
    return 1;
}
