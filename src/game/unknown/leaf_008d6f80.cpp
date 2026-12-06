/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_type.h"
#include "tlg_hks.h"

/* derived name: the type of the object the second argument names (the
 * pointer at 0x581f060; leaf_008c0cd0.cpp copies it) */
extern const Type00503fb0 *D_581f060;

/* derived name: the name's script run over the object (it calls
 * FUN_008e1410, the script's "BreakableScript"); its answer. Not traced. */
int FUN_008e18e0(Name name, Object016b9108 *object);

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 */
static inline Name argumentName(lua_State *state, int argument)
{
    HashedString string;
    FUN_00e81bd0(&string, state, argument);
    return Name(string);
}

/* derived names: a script C function: the object its second argument's
 * name names, of the type the pointer at 0x581f060 holds, given to
 * FUN_008e18e0 with its first argument's name; the answer pushed as a
 * boolean, false without such an object; returns 1 */
// NONMATCHING: 34/143 in a mini with func_00503fb0.cpp, 511 bytes for 527 (round 1220C, 1 compile): register
// allocation and the frame (0x28 for the base's 0x38, the copy's table offset kept at [rbp-0x58] there); the base
// zeroes the result before the type's test (`xor eax, eax` at 0x8d7015) and tests the found object again after
// the walk (`test rbx, rbx` at 0x8d709f), the build threads both; the class of FUN_008d6160's and FUN_008d6df0's
int FUN_008d6f80(lua_State *state) /* derived name */
{
    Name script = argumentName(state, 1);
    Name name = argumentName(state, 2);
    int result = 0;
    if (Object016b9108 *object = findNamed<Object016b9108>(name, D_581f060))
        result = FUN_008e18e0(script, object);
    pushBoolean(state, result != 0);
    return 1;
}
