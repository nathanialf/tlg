/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the metamethod of an event that a metatable gives: a
 * structure's (the low bit set) through FUN_00dc74e0, a table's under the
 * global's name of the event (leaf_00dc79a0.cpp's) */
static inline HksObject metamethod(lua_State *s, const void *metatable, int event)
{
    HksObject method;
    const u64 word = reinterpret_cast<u64>(metatable);
    if (word & 1) {
        const HksStruct *structure = reinterpret_cast<const HksStruct *>(word & ~1ull);
        method = FUN_00dc74e0(s->global, structure, event);
    } else {
        method = getKey(static_cast<const HksTable *>(metatable), s->global->unknown208[event]);
    }
    return method;
}

/* derived name: the metatable of an object of any type: a table's, a
 * userdata's or a structure's own, else the one the registry keeps for the
 * object's type (under the global's name for it), null without one; its
 * low bit set when the metatable is a structure */
static inline const void *metatableOf(lua_State *s, const HksObject object)
{
    switch (object.type & 0xf) {
    case 5:
        return object.value.table->metatable;
    case 7:
        return static_cast<HksUserdata *>(object.value.pointer)->metatable;
    case 12:
        return object.value.structure->metatable;
    default: {
        HksGlobal *global = s->global;
        const HksObject name = global->unknown208[(object.type & 0xf) + 27];
        const HksObject found = getKey(global->registry.value.table, name);
        switch (found.type & 0xf) {
        case 0:
            return 0;
        case 12:
            return reinterpret_cast<const void *>(reinterpret_cast<u64>(found.value.structure) | 1);
        default:
            return found.value.table;
        }
    }
    }
}

/* FUN_00dbb9f0: a value called that is not a function (Lua's tryfuncTM):
 * room made for one more value, the values from the called one up moved
 * one place higher, and the called one replaced by its metatable's method
 * of event 16 (__call) when there is one (a table's, a userdata's or a
 * structure's own metatable, else the one the registry keeps for the
 * value's type); the new top returned. derived name */
// NONMATCHING: 530 bytes for 530, 137 of 152 (round 2176E, 3 compiles): the metatable's lookup as a helper by
// value with a switch (rowed FUN_00ddc390's body) gives the base's 12, 7, 5 (a chain written here gave 5, 7,
// 12). Left: registers only. The type and the registry's index are one interval, the longest, so this build
// gives it the first register (eax); the base gives the global rax first and the type edi (FUN_00d96dd0's too)
HksObject *FUN_00dbb9f0(lua_State *s, HksObject *function, HksObject *top)
{
    if (s->last < top + 1) {
        const s64 topIndex = top - s->stack;
        const s64 functionIndex = function - s->stack;
        FUN_00dbb2e0(&s->callInfos, s, 1);
        top = s->stack + topIndex;
        function = s->stack + functionIndex;
    }
    for (HksObject *p = top - 1; p >= function; --p)
        p[1] = *p;
    ++top;
    const HksObject object = *function;
    const void *metatable = metatableOf(s, object);
    if (metatable) {
        const HksObject method = metamethod(s, metatable, 16);
        if (method.type & 0xf)
            *function = method;
    }
    return top;
}
