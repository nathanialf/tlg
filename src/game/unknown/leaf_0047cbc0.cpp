/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's type of each of the VM's tags 0 to 8 (nil 0, boolean
 * 1, light userdata 6, number 2, string 3, table 4, function 5, userdata 7,
 * thread 8) */
extern const int D_151e510[9];

/* derived name: Lua's lua_lessthan by its values (FUN_00db7230,
 * leaf_00db7230.cpp) */
int FUN_00db7230(lua_State *s, const HksObject *left, const HksObject *right);

/* derived name: Lua's lua_type: an argument's type in Lua's numbering, -1
 * past the frame's top or for a tag past 8 */
static inline int luaType(lua_State *state, int argument)
{
    const int type = typeOf(state, argument);
    return (unsigned)type <= 8 ? D_151e510[type] : -1;
}

/* derived name: an argument's slot, null past the frame's top */
static inline const HksObject *slotOf(lua_State *state, int argument)
{
    const HksObject *slot = state->base + (argument - 1);
    return slot < state->top ? slot : 0;
}

/* derived name: Lua's lua_lessthan: 0 when either argument is past the
 * frame's top */
static inline int lessThan(lua_State *state, int first, int second)
{
    const HksObject *left = slotOf(state, first);
    const HksObject *right = slotOf(state, second);
    return left == 0 || right == 0 ? 0 : FUN_00db7230(state, left, right);
}

/* derived name: Lua's lua_topointer: an argument's object for a table (5),
 * a thread (8), a function (9, 10) or a structure's object (12), a light
 * userdata (2) as it is, a full userdata's (7) value past its block, else
 * null (null past the frame's top). The slot is a select of null past the
 * top and the type is read under the same test, as toBoolean's (`xor eax,
 * eax; cmp rsi, r8; cmovae rsi, rax; jae` at 0x47cc61) */
static inline const void *pointerOf(lua_State *state, int argument)
{
    const HksObject *slot = state->base + (argument - 1);
    const HksObject *value = slot < state->top ? slot : 0;
    const void *pointer = 0;
    if (slot < state->top) {
        switch (value->type & 0xf) {
        case 5:
        case 8:
        case 9:
        case 10:
        case 12:
            pointer = value->value.pointer;
            break;
        case 2:
            pointer = value->value.pointer;
            break;
        case 7:
            pointer = static_cast<HksUserdata *>(value->value.pointer) + 1;
            break;
        }
    }
    return pointer;
}

/* the script C function "compare" (FUN_0047a6e0, Soldier_DebugLuaTableToString,
 * hands it to the sort): whether the first argument goes before the second:
 * numbers before every other type, other types by Lua's numbering; within
 * a type false before true, numbers and strings by value, objects by
 * address; pushes the answer, returns 1 */
// NONMATCHING: 58/186, 600 bytes against 610 (three compiles): the types, the jump table, the
// pointer case and the false-before-true case are the base's (registers aside); the base lays
// the push right after the test of two different types, the boolean, number and string cases
// after it (here the push is last), and tests both strings' slots before one branch (`setae;
// setae; or; je`) where this build branches on each.
int FUN_0047cbc0(lua_State *state) /* derived name */
{
    const int first = luaType(state, 1);
    const int second = luaType(state, 2);
    int before = 0;
    if (first == second) {
        switch (first) {
        case 1:
            before = toBoolean(state, 1) < toBoolean(state, 2);
            break;
        case 2:
            before = toNumber(state, 1) < toNumber(state, 2);
            break;
        case 3:
            before = lessThan(state, 1, 2) != 0;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            before = (long)pointerOf(state, 1) < (long)pointerOf(state, 2);
            break;
        }
    } else if (first == 2) {
        before = 1;
    } else if (second != 2) {
        before = first < second;
    }
    pushBoolean(state, before);
    return 1;
}
