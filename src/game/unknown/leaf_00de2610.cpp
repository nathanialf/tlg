/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the dump's writer: each piece added to the buffer given
 * (Lua's writer in lstrlib.c) */
// NONMATCHING: the loop: the base loads p before it (`mov rdi, [r14]` before `lea r13`) and again after the
// flush, the head reading it in a register; here the head loads it
static int FUN_00de2770(lua_State *, const void *piece, size_t size, void *buffer)
{
    hksi_luaL_addlstring(static_cast<luaL_Buffer *>(buffer), static_cast<const char *>(piece),
                         size);
    return 0;
}

/* derived name: Lua's lua_dump by its arguments (FUN_00dd70f0), its body
 * not written */
int FUN_00dd70f0(lua_State *state, int (*writer)(lua_State *, const void *, size_t, void *),
                 void *data);

/* derived name: the string library's "dump" (its entry in the table at
 * 0x16bd080): the first argument, a function, dumped into a string */
// NONMATCHING: instruction order only: the base forms the writer's address (`lea rsi`) after the buffer's
// two addresses and stores the top first.
// Round 1715E: measured in a mini with hks_assert.cpp (the base holds the two assertions' bodies):
// 77/80, 344 bytes for 344: only the three `lea`s' order is left (base 0xde26a4: the buffer, its
// bytes, the writer; here the bytes, the writer, the buffer). The buffer's and the writer's addresses
// are nodes without an IR order (a frame index, a global), which the selection scheduler places last;
// the base's buffer address precedes the ordered one, so there it is the value of an instruction.
int FUN_00de2610(lua_State *state)
{
    luaL_Buffer b;
    hksi_luaL_checktype(state, 1, 6, "function");
    setTop(state, 1);
    hksi_luaL_buffinit(state, &b);
    if (FUN_00dd70f0(state, FUN_00de2770, &b) != 0)
        FUN_00dbe320(state, "unable to dump the function given");
    else
        luaL_pushresult(&b);
    return 1;
}
