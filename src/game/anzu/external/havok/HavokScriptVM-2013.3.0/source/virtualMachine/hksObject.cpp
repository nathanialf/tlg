/* Havok Script's object access (hksObject.cpp, the file its assertions name:
 * HKS_OBJECT_FILE). */
#include "tlg_hks.h"
#include "tlg_hks_gameapi.h"
#include "tlg_hks_string.h"

/* derived name: the value under an integer key n in a table: its array part
 * from 1, else the number key's node in its hash part (the key's hash the
 * integer under the mask), else the nil value */
static inline HksObject findInteger(const HksTable *table, int n)
{
    const u32 slot = n - 1;
    if (slot < table->arraySize)
        return table->array[slot];
    if (const HksNode *nodes = table->nodes) {
        const HksNode *node = &nodes[table->mask & n];
        do {
            if ((node->key.type & 0xf) == 3 && node->key.value.number == n)
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* derived name: a structure's value under an integer key: its table's, the
 * nil value without one */
static inline HksObject structureInteger(const HksStruct *structure, int n)
{
    const HksTable *table = structure->table;
    if (table)
        return findInteger(table, n);
    return D_1557370;
}

/* hks_obj_rawgeti (the name from its assertion message): the value of a
 * table or a structure under an integer key copied out, a structure's from
 * its table (the nil value without one); the call timed */
// NONMATCHING: 615 bytes for 656 (round 2176E, 2 compiles): the structure's arm is the base's. Left: the
// table's tail. The base reads the found value's type first there and the value first in the structure's
// (0xdb8a32, 0xdb8a4b), so its two tails stay two; here both read the value first and BranchFolding makes
// them one. The table's value through a by-value copy (setValue): the same
void FUN_00db8860(lua_State *s, const HksObject *tbl, int n, HksObject *value)
{
    HksApiTimer timer(s);
    if (!((tbl->type & 0xf) == 5 || (tbl->type & 0xf) == 12)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x6e721991, "(HKS_GET_TYPE(*tbl) == TTABLE) || (HKS_GET_TYPE(*tbl) == TSTRUCT)",
               "hks_obj_rawgeti", "index does not point to a struct/table", HKS_OBJECT_FILE, 334);
        __builtin_trap();
    }
    if ((tbl->type & 0xf) == 5) {
        *value = findInteger(tbl->value.table, n);
    } else {
        *value = structureInteger(tbl->value.structure, n);
    }
}

/* The table library's "foreachi" and the package library's "require" stand
 * in one unit with FUN_00db8860, which their loops call: the VM is one unit
 * in the base (leaf_00dbca50.cpp), and the loops' counters start at 0 and
 * step at the top (0xddea18, 0xde5b84) only where the compiler has the
 * callee's body from the first. */

/* hksi_lua_call (leaf_00d95e60.cpp) */
void FUN_00d95e60(lua_State *s, int nargs, int nresults);

/* The script table library's "foreachi" (Lua's foreachi; its entry in the
 * table at 0x16bd100, derived name): the function argument called with each
 * index from 1 to the table argument's length and the value there until it
 * returns a value other than nil, which is returned; no result when every
 * call returns nil. */
int FUN_00dde930(lua_State *s) /* derived name */
{
    hksi_luaL_checktype(s, 1, 5, "table");
    hksi_luaL_checktype(s, 2, 6, "function");
    setTop(s, 2);
    const int n = hksi_lua_objlen(s, 1);
    for (int i = 1; i <= n; i++) {
        hksi_lua_pushvalue(s, 2);
        pushInteger(s, i);
        hksi_lua_rawgeti(s, 1, i);
        FUN_00d95e60(s, 2, 1);
        if (typeAt(s, -1) != 0)
            return 1;
        pop(s, 1);
    }
    return 0;
}

/* derived name: Lua's luaL_findtable: the table under a dotted name below
 * the table at an index pushed (made when missing) */
const char *FUN_00dc1650(lua_State *s, int index, const char *name, int sizeHint);

/* derived name: Lua's lua_setfield(state, index, k) as require writes it:
 * room for two more values, the key pushed and swapped under the value,
 * the table at the index given the value at the key; both popped */
static inline void setFieldAt(lua_State *s, int index, const char *k) /* derived name */
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, k);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, indexToHksObjectFast(s, index), top - 2, top - 1);
    s->top -= 2;
}

/* derived name: the package library's "require" (Lua's ll_require, its
 * entry in the table at 0x16bcdc0): the module's value in _LOADED when it
 * is there; else each of package.loaders called with the name until one
 * returns a function (the others' messages joined), _LOADED[name] set to
 * true, the function called with the name and its result stored, or the
 * value _LOADED holds then; "unable to load module" when none loads it */
int FUN_00de59e0(lua_State *s)
{
    const char *name = hksi_luaL_checklstring(s, 1, 0);
    setTop(s, 1);
    hksi_lua_getfield(s, LUA_REGISTRYINDEX, "_LOADED");
    hksi_lua_getfield(s, -1, name);
    if (typeAt(s, -1) != 0)
        return 1;
    hksi_lua_pop(s, 1);
    FUN_00dc1650(s, LUA_GLOBALSINDEX, "package.loaders", 0);
    const int count = hksi_lua_objlen(s, 3);
    pushLiteral(s, "", 0, 0x6b6f7265);
    for (int i = 1; i <= count; ++i) {
        hksi_lua_rawgeti(s, 3, i);
        hksi_lua_pushvalue(s, 1);
        FUN_00d95e60(s, 1, 1);
        if (isFunctionAt(s, -1)) {
            hksi_lua_replace(s, 3);
            setTop(s, 3);
            pushBoolean(s, true);
            setFieldAt(s, 2, name);
            pushString(s, name);
            FUN_00d95e60(s, 1, 1);
            if (typeAt(s, -1) != 0) {
                hksi_lua_pushvalue(s, -1);
                setFieldAt(s, 2, name);
            } else {
                hksi_lua_pop(s, 1);
                hksi_lua_getfield(s, 2, name);
            }
            return 1;
        }
        const int type = typeAt(s, -1);
        if (type == 4 || type == 3)
            FUN_00d94bc0(s, 2);
        else
            hksi_lua_pop(s, 1);
    }
    FUN_00dbe320(s, "unable to load module \"%s\":%s", name, stringAtUnchecked(s, -1));
    return 1;
}
