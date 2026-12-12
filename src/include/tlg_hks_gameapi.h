/* src/include/tlg_hks_gameapi.h: the script VM's inline API as the game's
 * own script functions compile it, with the VM's assertions off (game
 * region; docs/TARGETS.md). */
#ifndef TLG_HKS_GAMEAPI_H
#define TLG_HKS_GAMEAPI_H

#include "tlg_hks.h"

/* derived name: indexToHksObjectFast (tlg_hks.h) without its assertion: the
 * environment's pseudo-index reads the running function below the frame's
 * base with no test of the stack's bottom (0xe76e50 and 0xe703ef: `mov rax,
 * [state+0x50]; cmp index, -10001; mov rax, [rax-8]; jne`) */
inline HksObject *indexToHksObjectFastUnasserted(lua_State *s, int index) /* derived name */
{
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0)
            return s->base + index - 1;
        return s->top + index;
    }
    if (index == LUA_REGISTRYINDEX)
        return &s->global->registry;
    if (index == LUA_GLOBALSINDEX)
        return &s->globalTable;
    /* the running function, below the frame's base */
    HksObject *base = s->base;
    if (index == LUA_ENVIRONINDEX) {
        s->environment.value.pointer =
            static_cast<HksCClosure *>(base[-1].value.pointer)->environment;
        s->environment.type = 5;
        return &s->environment;
    }
    return static_cast<HksCClosure *>(base[-1].value.pointer)->upvalues +
           (LUA_GLOBALSINDEX - index - 1);
}

/* derived name: Lua's lua_rawseti as the game's script functions inline it
 * (hksi_lua_rawseti, tlg_hks.h, with no assertion): the stack's top value
 * stored under the integer key n of the table at an index, then popped
 * (FUN_00e76be0, FUN_00e70120 and FUN_00e6f430 fill their tables with it) */
inline void rawSetIndex(lua_State *s, int index, int n) /* derived name */
{
    const HksObject *table = indexToHksObjectFastUnasserted(s, index);
    FUN_00db8c70(s, table, n, s->top - 1);
    --s->top;
}

/* derived name: Lua's lua_isfunction: whether the value at an index is a
 * function (tags 9 and 10; false outside the frame), the tags tested as
 * they are (FUN_00e6fc90: `and edx, 0xf; add edx, -9; cmp edx, 1; ja` at
 * 0xe6fd4f, where lua_type's 6 would admit the tag 6 too) */
inline bool isFunctionAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectUnchecked(s, index, &value))
        return false;
    const int type = value->type & 0xf;
    return type == 9 || type == 10;
}

#endif
