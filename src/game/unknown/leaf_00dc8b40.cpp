/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

extern const char D_15b8c8e[10]; /* "s != NULL" */
extern const char D_15b8c98[44]; /* the state parameter's message */
extern const char D_15b947e[18]; /* "hksi_lua_typename" */
extern const char D_15b9490[55]; /* the type's range */
extern const char D_15b94c7[41]; /* the type parameter's message */
extern const char D_15b942a[36]; /* "S_API_STACK_FRAMESIZE(s) >= nargs+1" */
extern const char D_15b97a1[8];  /* "vm_call" */
extern const char D_15b97a9[22]; /* "Parameters not passed" */
extern const char D_15bc7ae[28]; /* "attempt to index a %s value" */
extern const char D_15bc7ca[17]; /* "loop in settable" */

/* derived name: the names of the types, from none (-1) (leaf_00dd38c0.cpp) */
extern const char *const D_16bbfa0[14];

/* derived names: Lua's luaG_runerror by its arguments (FUN_00d9cfb0) and
 * the call of the function below the frame's top nargs values
 * (FUN_00dd60c0) */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);
void FUN_00dd60c0(lua_State *state, s64 nargs, int nresults, const void *pc);

/* hksi_lua_typename (the name from its assertion messages), inlined (vm-core.cpp's) */
static inline const char *hksi_lua_typename(lua_State *s, int tp)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xa01a276, D_15b8c8e, D_15b947e, D_15b8c98, HKS_VM_CORE_FILE, 1238);
        __builtin_trap();
    }
    if (!(tp >= -1 && tp < -1 + 14)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xee4233, D_15b9490, D_15b947e, D_15b94c7, HKS_VM_CORE_FILE, 1239);
        __builtin_trap();
    }
    return D_16bbfa0[tp + 1];
}

/* vm_call (the name from its assertion message), inlined: the function and
 * its arguments must be in the frame */
static inline void vm_call(lua_State *s, int nargs, int nresults, const void *pc)
{
    if (!(argumentCount(s) >= nargs + 1)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xaaabbbce, D_15b942a, D_15b97a1, D_15b97a9, HKS_VM_CORE_INL_FILE, 38);
        __builtin_trap();
    }
    FUN_00dd60c0(s, nargs, nresults, pc);
}

/* derived names: the metamethod of an event that a metatable gives: a
 * structure's (the low bit set) through FUN_00dc74e0, a table's under the
 * global's name of the event (vm-core.cpp's) */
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

// NONMATCHING: 1794 bytes for 1826, 188/450 single-unit; by an aligned diff only 8 lines inserted or
// deleted, the rest registers, relocations and alignment nops (round 1782D, 2 compiles; written from
// FUN_00dc9270's source in vm-core.cpp, the key a value). Left, FUN_00dc9270's class: the object's word
// is kept in r8 in the base (the value argument's register, spilled first), r9 here; and the registry
// lookup's found block (`mov rsi, [rcx]; cmp eax, 12; jne` to the userdata's null test; `or rsi, 1`)
// laid out before the metamethod test here, after it (0xdc8fae) in the base. The registry's metatable as
// an if-chain (0 unless a type; | 1 for a structure) instead of the switch: worse (a select, the
// metamethod lookup duplicated), taken back
/* derived names: Lua's luaV_settable for a key of any type (FUN_00dc9270's
 * for any key): a structure's or a table's store when the key is there or
 * the metatable has no method of event 2 (newindex); a function method
 * called with the object, the key and the value (no result); any other
 * method stored into in turn, for at most 32 steps ("loop in settable"); a
 * value of another type has its metatable from its own (a userdata's) or
 * the registry's for its type, and "attempt to index a %s value" without
 * one or without a method */
void FUN_00dc8b40(lua_State *s, HksObject object, const HksObject *key, const HksObject *value,
                  const void *pc)
{
    for (int depth = 32;;) {
        const int type = object.type & 0xf;
        HksObject method;
        if (type == 5) {
            HksTable *table = object.value.table;
            if (FUN_00d9bf30(table, key).type & 0xf) {
                FUN_00d9c0e0(table, s, key, value);
                return;
            }
            method = metamethod(s, reinterpret_cast<u64>(table->metatable), 2);
            if (!(method.type & 0xf)) {
                FUN_00d9c0e0(table, s, key, value);
                return;
            }
        } else if (type == 12) {
            HksStruct *structure = object.value.structure;
            if (structureGet(structure, key).type & 0xf) {
                FUN_013be510(structure, s, key, value);
                return;
            }
            method = metamethod(s, reinterpret_cast<u64>(structure->metatable), 2);
            if (!(method.type & 0xf)) {
                FUN_013be510(structure, s, key, value);
                return;
            }
        } else {
            u64 metatable;
            if (type == 7) {
                metatable = reinterpret_cast<u64>(
                    static_cast<HksUserdata *>(object.value.pointer)->metatable);
            } else {
                HksGlobal *global = s->global;
                const HksObject found =
                    getKey(global->registry.value.table, global->unknown208[type + 27]);
                switch (found.type & 0xf) {
                case 0:
                    metatable = 0;
                    break;
                case 12:
                    metatable = reinterpret_cast<u64>(found.value.structure) | 1;
                    break;
                default:
                    metatable = reinterpret_cast<u64>(found.value.table);
                    break;
                }
            }
            if (!metatable)
                FUN_00d9cfb0(s, D_15bc7ae, hksi_lua_typename(s, type));
            method = metamethod(s, metatable, 2);
            if (!(method.type & 0xf))
                FUN_00d9cfb0(s, D_15bc7ae, hksi_lua_typename(s, type));
        }
        const int tag = method.type & 0xf;
        if (tag == 9 || tag == 10) {
            HksObject k;
            k.type = key->type;
            k.value = key->value;
            HksObject v;
            v.type = value->type;
            v.value = value->value;
            if (s->top + 4 > s->last)
                FUN_00dbb2e0(&s->callInfos, s, 4);
            HksObject *top = s->top;
            top[0].type = method.type;
            top[0].value = method.value;
            top[1].type = object.type;
            top[1].value = object.value;
            top[2].type = k.type;
            top[2].value = k.value;
            top[3].type = v.type;
            top[3].value = v.value;
            s->top = top + 4;
            vm_call(s, 3, 0, pc);
            return;
        }
        if (depth == 0)
            FUN_00d9cfb0(s, D_15bc7ca);
        --depth;
        object = method; /* Lua: t = tm, the store repeated on the method */
        if (tag == 5 && !object.value.table->metatable) {
            FUN_00d9c0e0(object.value.table, s, key, value);
            return;
        }
        if (tag == 12 && !object.value.structure->metatable) {
            FUN_013be510(object.value.structure, s, key, value);
            return;
        }
    }
}
