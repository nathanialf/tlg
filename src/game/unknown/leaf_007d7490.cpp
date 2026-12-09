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
// Round 1661E's finding (recipe 1661E-1): the flag is made before the name is read (the second walk at
// 0x7d7530, r13b) and the choice is evaluated after the name's string is loaded (`mov rsi, [r12+rax]`,
// then `test r13b, r13b; cmovne r14, rax` at 0x7d75a9): the link-stage IR with the select moved by hand
// below that load is the base under code generation alone. A unit-local struct {object, isCharacter}
// with a forwarding findKept was equal (395 bytes) and is refused (a wrapper for one call site). Plain
// forms excluded by bytes (round 1662E, same mini): (1) `bool isCharacter = isA(argument, D_5814e08);`
// here and `(isCharacter ? static_cast<Character00724ca0 *>(argument) : 0)->findKept(name.string())`:
// 47/104, 378 bytes, the flag where the base has it but the select before the string's load (the
// receiver is evaluated before the argument); (2) the same with the string read into a local first:
// 52/104, 384 bytes, the select after the load as the base, but the argument is reread from its slot
// (`cmove rdi, [rbp-0x78]`) where the base keeps the pointer loaded for the first test in r14; (3)
// (2) with the pointer copied to a Character00724ca0 local before the flag: 23/104, 374 bytes, the
// choice folds into the walk and the flag is gone. What remains: a form that holds the pointer's
// first load across FUN_00c91140 and still keeps the flag a flag at the link (the struct's member did).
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
