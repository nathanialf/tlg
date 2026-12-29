/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_newthread (the name from its assertion message): a new thread
 * of the state's global state pushed and returned (FUN_00dc6a30, its body
 * not written) */
lua_State *FUN_00dc6a30(lua_State *state);

/* derived name: Lua's luaB_cocreate, the coroutine library's "create" (its
 * entry in the table at 0x16bc820): a new thread with the script function
 * argument moved onto its stack; the thread the one result */
// NONMATCHING: 315 bytes for 315, 73 of 75 instructions equal in a mini with hks_assert.cpp (round 2726E): the order is
// the base's, the C function's test first (`cmp eax, 0xa; je` at 0xdecbf8). Left, one compare: the base asks `cmp eax,
// 1; jbe` (0xdecc00), the build `cmp eax, 2; jb`. With the function test held as an int value the compare is the base's
// and the range test stands first
// Refuted in the round before 3010F: the range as `type < 9 || type > 10`; a named `const bool
// isFunction`.
int FUN_00decbe0(lua_State *state) /* derived name */
{
    const HksObject *function = state->base;
    const bool isCFunction = function < state->top && (function->type & 0xf) == 10;
    if (isCFunction || function >= state->top ||
        ((function->type & 0xf) != 9 && (function->type & 0xf) != 10))
        FUN_00dd3450(state, 1, "Lua function expected");
    lua_State *thread = FUN_00dc6a30(state);
    pushValue(state, 1);
    hksi_lua_xmove(state, thread, 1);
    return 1;
}
