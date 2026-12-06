/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: indexToHksObjectFast (tlg_hks.h) with no assertion, as this
 * function resolves an index: the environment's pseudo-index reads the
 * running function below the frame's base with no test of the stack's
 * bottom */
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

/* FUN_00c89ca0: Lua's lua_getfield with no assertion: the value of the
 * table at an index under a string key pushed (nil for a null key's), the
 * table read before the key is pushed. derived name */
void FUN_00c89ca0(lua_State *s, int index, const char *k)
{
    const HksObject table = *indexToObject(s, index);
    pushString(s, k);
    const HksObject field = FUN_00db8210(s, table, s->top[-1]);
    HksObject *top = s->top - 1;
    *top = field;
    s->top = top + 1;
}
