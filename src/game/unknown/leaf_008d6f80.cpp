/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b0140.h"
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
    HashedString string(state, argument);
    return Name(string);
}

/* derived names: a script C function: the object its second argument's
 * name names, of the type the pointer at 0x581f060 holds, given to
 * FUN_008e18e0 with its first argument's name; the answer pushed as a
 * boolean, false without such an object; returns 1 */
// NONMATCHING: 143/143 instructions, 536 bytes for 527, in a mini with func_00503fb0.cpp (round 2118S): the
// found object's test and the zeros are the base's with its registered class (BreakEventLink); left: the base
// releases the script name's copy from the index it holds (`mov r14d, [rbp-0x4c]`, the copy not read again: the
// link knows FUN_008e18e0, not written yet, keeps no pointer to it), and tests the answer after the join and
// the top's read (0x8d70fa): lua_pushboolean(L, int) of hks_lua_pushboolean.cpp, not compiled
int FUN_008d6f80(lua_State *state) /* derived name */
{
    Name script = argumentName(state, 1);
    Name name = argumentName(state, 2);
    int result = 0;
    if (Object016b0140 *object = findNamed<Object016b0140>(name, D_581f060))
        result = FUN_008e18e0(script, object);
    pushBoolean(state, result != 0);
    return 1;
}
