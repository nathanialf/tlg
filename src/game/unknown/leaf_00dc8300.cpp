/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the read of a number key through a metamethod
 * (FUN_00dc8420, its body not written: it pushes the method, the object and
 * the key as a number, and reports "loop in gettable"); the fourth argument
 * is passed on untouched and the count of the steps taken goes on the
 * stack */
HksObject FUN_00dc8420(lua_State *s, HksObject object, void *unknown, HksObject method, int depth,
                       float key);

/* derived names: the metamethod of an event (1 here, the second of the
 * global's names) that an object's metatable gives: a structure's through
 * FUN_00dc74e0, a table's under the global's name of the event */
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

/* derived names: a table's (FUN_00dc8300, the metatable at +0x10) and a
 * structure's (FUN_00dc8710, at +0x20) read of a number key through the
 * metatable's method of event 1; nil without a metatable or a method. */
HksObject FUN_00dc8300(lua_State *s, HksObject object, void *unknown, int depth,
                       float key) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.table->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc8420(s, object, unknown, method, depth, key);
    }
    return result;
}

HksObject FUN_00dc8710(lua_State *s, HksObject object, void *unknown, int depth,
                       float key) /* derived name */
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    if (const u64 metatable = reinterpret_cast<u64>(object.value.structure->metatable)) {
        const HksObject method = metamethod(s, metatable, 1);
        if (method.type & 0xf)
            result = FUN_00dc8420(s, object, unknown, method, depth, key);
    }
    return result;
}
