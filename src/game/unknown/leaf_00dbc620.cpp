/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the read of a key through a metamethod (FUN_00dc7750, its
 * body not written: it pushes the method, the object and the key, and
 * reports "loop in gettable" when the count of the steps left is 0); the
 * fifth argument is passed on untouched */
HksObject FUN_00dc7750(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       HksObject method, int depth);

/* derived names: the metamethod of an event that a metatable gives: a
 * structure's (the low bit set) through FUN_00dc74e0, a table's under the
 * global's name of the event */
static inline HksObject metamethod(lua_State *s, const u64 metatable, int event)
{
    HksObject method;
    if (metatable & 1)
        method =
            FUN_00dc74e0(s->global, reinterpret_cast<const HksStruct *>(metatable & ~1ull), event);
    else
        method =
            getKey(reinterpret_cast<const HksTable *>(metatable), s->global->unknown208[event]);
    return method;
}

/* derived names: a structure's (FUN_00dbc620, the metatable at +0x20) and a
 * table's (FUN_00dc75e0, at +0x10) read of a key through the metatable's
 * method of event 1; nil without a metatable or a method. */
// NONMATCHING: register allocation only (same instructions but the registers): the base keeps the
// stack guard's address in r12 and reads it again after FUN_00dc74e0 (0xdbc631), the object's value
// moving to rbx over that call and the result's value in rbx; this build keeps the guard in rbx
// and spills the object's value. The early-return spelling is further off (round 885E).
HksObject FUN_00dbc620(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.structure->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc7750(s, object, key, unknown, method, depth);
    }
    return result;
}

// NONMATCHING: register allocation only (same instructions but the registers): the base keeps the
// stack guard's address in r12 and reads it again after FUN_00dc74e0 (0xdbc631), the object's value
// moving to rbx over that call and the result's value in rbx; this build keeps the guard in rbx
// and spills the object's value. The early-return spelling is further off (round 885E).
HksObject FUN_00dc75e0(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.table->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc7750(s, object, key, unknown, method, depth);
    }
    return result;
}
