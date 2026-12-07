/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: Lua's luaG_runerror by its arguments (FUN_00d9cfb0), the
 * call of the function below the frame's top nargs values (FUN_00dd60c0),
 * and the reads of a key through the metatable's method of a structure
 * (FUN_00dbc620), a table (FUN_00dc75e0) and any other value (FUN_00dc79a0);
 * nil without a method */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);
void FUN_00dd60c0(lua_State *state, s64 nargs, int nresults, const void *pc);
HksObject FUN_00dbc620(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth);
HksObject FUN_00dc75e0(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth);
HksObject FUN_00dc79a0(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       int depth);

/* vm_call (the name from its assertion message), inlined: the function and
 * its arguments must be in the frame */
inline void vm_call(lua_State *s, int nargs, int nresults, const void *pc)
{
    if (!(argumentCount(s) >= nargs + 1)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xaaabbbce, "S_API_STACK_FRAMESIZE(s) >= nargs+1", "vm_call",
               "Parameters not passed", HKS_VM_CORE_INL_FILE, 38);
        __builtin_trap();
    }
    FUN_00dd60c0(s, nargs, nresults, pc);
}

/* FUN_00dc7750: the read of a key through a metamethod (Lua's
 * luaV_gettable past the first object): a function is called with the
 * object and the key for one result (Lua's callTMres); any other method is
 * read in turn, its own metamethod followed when the read is nil, with one
 * step fewer left ("loop in gettable" when none is). derived name */
// NONMATCHING: 589 bytes for 589, 67/167 single-unit (round 1366E, 3 compiles: the table's arm written first
// (cookbook 31460) and the method taken as the object read next (Lua's `t = tm`) settled the tests and the
// one load of the method's word; round 1568E, 1 compile: the method's value read into a local before its
// type is stored (cookbook 34780's form) gives the base's push, word loaded first). Left, one register class:
// over the "loop in gettable" call the base keeps the pc in r14 and rematerialises the method's address
// (`lea rdx, [rbp+0x10]`) after it; this build keeps the address in r14 and spills the pc.
HksObject FUN_00dc7750(lua_State *s, HksObject object, const HksObject *key, void *unknown,
                       HksObject method, int depth)
{
    const int tag = method.type & 0xf;
    if (tag == 9 || tag == 10) {
        HksObject k;
        k.type = key->type;
        k.value = key->value;
        if (s->top + 3 > s->last)
            FUN_00dbb2e0(&s->callInfos, s, 3);
        HksObject *top = s->top;
        const auto methodValue = method.value; /* derived name */
        top[0].type = method.type;
        top[0].value = methodValue;
        top[1].type = object.type;
        top[1].value = object.value;
        top[2].type = k.type;
        top[2].value = k.value;
        s->top = top + 3;
        vm_call(s, 2, 1, unknown);
        top = s->top;
        const HksObject result = top[-1];
        s->top = top - 1;
        return result;
    }
    if (depth == 0)
        FUN_00d9cfb0(s, "loop in gettable");
    --depth;
    object = method; /* Lua: t = tm, the read repeated on the method */
    if (tag == 5) {
        const HksObject value = FUN_00d9bf30(object.value.table, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc75e0(s, object, key, unknown, depth);
    }
    if (tag == 12) {
        const HksObject value = structureGet(object.value.structure, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dbc620(s, object, key, unknown, depth);
    }
    return FUN_00dc79a0(s, object, key, unknown, depth);
}
