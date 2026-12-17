/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_mutex.h"
#include "tlg_game_object016b89c8.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: Lua's lua_setglobal: the value at the stack's top stored in
 * the globals' table under a name's string, popped (tlg_hks_string.h's
 * setField on the globals) */
static inline void setGlobal(lua_State *s, const char *name)
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, name);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, &s->globalTable, top - 2, top - 1);
    s->top -= 2;
}

/* FUN_00c89a10: a script global cleared: under the registry's lock, nil
 * stored in the globals' table of the script thread's state under the
 * name; nothing done before there is a thread. derived name */
void FUN_00c89a10(Object016b89c8 *registry, const char *name)
{
    if (!registry->thread)
        return;
    MutexLock013847e0 lock(registry->mutex);
    if (lua_State *s = registry->state()) {
        pushNil(s);
        setGlobal(s, name);
    }
}
