/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's type of a VM type (leaf_00c91140.cpp, out of line:
 * the link inlines it) */
int scriptKind(int type);

void lua_pushboolean(lua_State *L, int b); /* hks_lua_pushboolean.cpp */

/* derived name: Lua's lua_lessthan by its values (FUN_00db7230,
 * leaf_00db7230.cpp) */
int FUN_00db7230(lua_State *s, const HksObject *left, const HksObject *right);

/* derived name: Lua's lua_lessthan: 0 when either index is outside the
 * frame, both looked up first (`setae al; cmp rdx, r8; setae cl; or cl, al`
 * at 0x47cd4c) */
static inline int lessThan(lua_State *s, int index1, int index2)
{
    HksObject *o1;
    HksObject *o2;
    const int outside1 = indexToHksObjectSafe(s, index1, &o1);
    const int outside2 = indexToHksObjectSafe(s, index2, &o2);
    return outside1 || outside2 ? 0 : FUN_00db7230(s, o1, o2);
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
// NONMATCHING: 97/186, 616 bytes for 610, 170 of 186 aligned, in a mini with leaf_00c91140.cpp,
// hks_lua_pushboolean.cpp and hks_assert.cpp (round 2714E). Left: (1) the push is laid after the
// pointer case's compare where the base has it after the test of two different types (the shared `setl` at
// 0x47ccd7); (2) the two booleans' `and sil, al` at 0x47ce16 is `and al, sil` here; the two lookups as
// `a || b` in one test lose the pair of `setae`
int FUN_0047cbc0(lua_State *state) /* derived name */
{
    const int first = scriptKind(hksi_lua_type(state, 1));
    const int second = scriptKind(hksi_lua_type(state, 2));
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
    lua_pushboolean(state, before);
    return 1;
}
