/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: indexToHksObjectFast (tlg_hks.h) with no assertion, as
 * leaf_00c89ca0.cpp's lua_getfield resolves an index */
static inline HksObject *indexToObject(lua_State *s, int index)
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

/* FUN_013aab50: Lua's lua_setfield with no assertion (FUN_00c89ca0's
 * sibling; its one caller FUN_00d931c0): room for two more values, the key
 * pushed and swapped under the value, then the table at the index (an index
 * from the top moved down by the key) given the value at the key; both
 * popped. derived name */
void FUN_013aab50(lua_State *s, int index, const char *k)
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, k);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    if (index < 0 && index > LUA_REGISTRYINDEX)
        --index;
    FUN_00db84e0(s, indexToObject(s, index), top - 2, top - 1);
    s->top -= 2;
}
