/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_newthread (the name from its assertion message): a new thread
 * of the state's global state pushed and returned (FUN_00dc6a30, its body
 * not written) */
lua_State *FUN_00dc6a30(lua_State *state);

/* derived name: Lua's luaB_cocreate, the coroutine library's "create" (its
 * entry in the table at 0x16bc820): a new thread with the script function
 * argument moved onto its stack; the thread the one result */
// NONMATCHING: one compare: the base tests "not a function" (`cmp eax, 1; jbe`, an icmp ugt of the tag
// less 9), the build "a function" (`cmp eax, 2; jb`); the C-function test first is the base's order
// (Lua's order, the function test first, put the range test first). Round 1408E: the two tests
// joined as a value (`bad = isCFunction || !isFunction`, either order) give the base's
// `cmp 1; ja` but with the range test before the C test; the two `!=` spelled out, the build's again
int FUN_00decbe0(lua_State *state) /* derived name */
{
    const HksObject *function = state->base;
    const bool isFunction =
        function < state->top && ((function->type & 0xf) == 9 || (function->type & 0xf) == 10);
    const bool isCFunction = function < state->top && (function->type & 0xf) == 10;
    if (isCFunction || !isFunction)
        FUN_00dd3450(state, 1, "Lua function expected");
    lua_State *thread = FUN_00dc6a30(state);
    pushValue(state, 1);
    hksi_lua_xmove(state, thread, 1);
    return 1;
}
