/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: Lua's luaG_runerror by its arguments (FUN_00d9cfb0), the
 * call of the function below the frame's top nargs values (FUN_00dd60c0),
 * and the reads of a key held by value through the metatable's method of a
 * structure (FUN_00dc7e50), a table (FUN_00dc7cd0) and any other value
 * (FUN_00dc7fd0); nil without a method */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);
void FUN_00dd60c0(lua_State *state, s64 nargs, int nresults, const void *pc);
HksObject FUN_00dc7e50(lua_State *s, HksObject object, HksObject key, void *unknown, int depth);
HksObject FUN_00dc7cd0(lua_State *s, HksObject object, HksObject key, void *unknown, int depth);
HksObject FUN_00dc7fd0(lua_State *s, HksObject object, HksObject key, void *unknown, int depth);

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

/* derived name: a structure's raw read of the value under a key held by
 * value (structureGet's twin, tlg_hks.h): a named slot's, else its
 * table's, nil without a table */
inline HksObject structureGet(const HksStruct *structure, const HksObject key)
{
    HksObject value;
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        if (type->slots[i].name == key.value.pointer) {
            structureWord(structure, type->slots[i].index, value);
            return value;
        }
    }
    if (HksTable *table = structure->table) {
        value = getKey(table, key);
    } else {
        value.value.pointer = 0;
        value.type = 0;
    }
    return value;
}

/* FUN_00dbbc10: the read of a key held by value through a metamethod
 * (FUN_00dc7750's twin, leaf_00dc7750.cpp): a function is called with the
 * object and the key for one result (Lua's callTMres); any other method is
 * read in turn, its own metamethod followed when the read is nil, with one
 * step fewer left ("loop in gettable" when none is). derived name */
HksObject FUN_00dbbc10(lua_State *s, HksObject object, HksObject key, void *unknown,
                       HksObject method, int depth)
{
    const int tag = method.type & 0xf;
    if (tag == 9 || tag == 10) {
        if (s->top + 3 > s->last)
            FUN_00dbb2e0(&s->callInfos, s, 3);
        HksObject *top = s->top;
        const auto methodValue = method.value; /* derived name */
        top[0].type = method.type;
        top[0].value = methodValue;
        top[1].type = object.type;
        top[1].value = object.value;
        top[2].type = key.type;
        top[2].value = key.value;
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
        const HksObject value = getKey(object.value.table, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc7cd0(s, object, key, unknown, depth);
    }
    if (tag == 12) {
        const HksObject value = structureGet(object.value.structure, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc7e50(s, object, key, unknown, depth);
    }
    return FUN_00dc7fd0(s, object, key, unknown, depth);
}
