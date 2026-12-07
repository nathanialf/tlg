/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_array.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the script VM's thread the game's functions run on and the script
 * functions' registry (+0x40 of the game), as leaf_00c89a10.cpp has them,
 * with the descriptions of the functions registered at +0x7110 */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

struct ScriptFunctions05938c40 { /* derived name */
    u8 unknown0[0x8];
    Mutex013847e0 mutex;          /* +0x8 */
    ScriptThread00ad4580 *thread; /* +0x20 */
    u8 unknown28[0x70e8];
    Array05943280<Name> descriptions; /* +0x7110 */

    lua_State *state() const /* derived name */
    {
        return thread ? thread->state : 0;
    }
};

/* derived name: the closure of a C function with a name pushed (its body
 * not written; the arguments after the name are zeros at this site) */
void FUN_00dd6ba0(lua_State *s, int (*function)(lua_State *state), int upvalueCount,
                  const char *name, int unknown4, int unknown5);

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined: a named C function's closure with no
 * upvalue pushed */
static inline void hksi_hks_pushnamedcclosure(lua_State *s, int (*function)(lua_State *state),
                                              const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1aa1ab76, "s != NULL", "hksi_hks_pushnamedcclosure",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1118);
        __builtin_trap();
    }
    FUN_00dd6ba0(s, function, 0, name, 0, 0);
}

/* Lua's lua_setglobal: the value at the stack's top stored in the globals'
 * table under a name's string, popped (as leaf_00c89a10.cpp's) */
static inline void lua_setglobal(lua_State *s, const char *name)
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

/* Lua's lua_register, a macro as Lua's own: the state's expression is
 * evaluated for the push and again for the store (the registry's thread
 * read again after the closure's push, 0xc87eb4) */
#define lua_register(L, n, f) (hksi_hks_pushnamedcclosure((L), (f), (n)), lua_setglobal((L), (n)))

/* FUN_00c87e30: a C function registered as a script global under its name
 * under the registry's lock, and its description, when there is one, kept
 * as a name; returns 1. derived name */
// NONMATCHING: 692 bytes for 690, the structure the base's (the thread read again after the
// push, the description's name appended in line): the base keeps the description in r15 and
// spills the mutex's address ([rbp-0x48], read for the lock and the unlock); the build spills the
// description and keeps the mutex in r15, moving it to r14 after the store. Next: what makes the
// description's range the heavier one in the base.
int FUN_00c87e30(ScriptFunctions05938c40 *functions, const char *name, int (*function)(lua_State *),
                 const char *description)
{
    MutexLock013847e0 lock(functions->mutex);
    lua_register(functions->state(), name, function);
    if (description)
        functions->descriptions.push(Name(Name::intern(description)));
    return 1;
}
