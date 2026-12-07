/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the reads of a key through the metatable's method of
 * event 1, a table's and a structure's (leaf_00dc7cd0.cpp), and any other
 * value's (FUN_00dc7fd0, its body not written) */
HksObject FUN_00dc7cd0(lua_State *s, HksObject object, HksObject key, void *unknown, int depth);
HksObject FUN_00dc7e50(lua_State *s, HksObject object, HksObject key, void *unknown, int depth);
HksObject FUN_00dc7fd0(lua_State *s, HksObject object, HksObject key, void *unknown, int depth);

/* derived name: a structure's raw read of the value under a key held by
 * value: the named slot whose name is the key's, else its table's value
 * (getKey), nil without a table */
static inline HksObject structureGetKey(const HksStruct *structure, const HksObject key)
{
    HksObject value;
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        if (type->slots[i].name == key.value.pointer) {
            structureWord(structure, type->slots[i].index, value);
            return value;
        }
    }
    if (const HksTable *table = structure->table)
        return getKey(table, key);
    value.value.pointer = 0;
    value.type = 0;
    return value;
}

/* derived name: the value of a table under a key, both passed by value
 * (Lua's luaV_gettable for a value in hand): a table's own value, a
 * structure's named slot, else its table's value, else the metamethod's;
 * the call timed */
HksObject FUN_00db8210(lua_State *state, HksObject table, HksObject key)
{
    HksApiTimer timer(state);
    const int type = table.type & 0xf;
    if (type == 5) {
        const HksObject value = getKey(table.value.table, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc7cd0(state, table, key, 0, 0x20);
    }
    if (type == 12) {
        const HksObject value = structureGetKey(table.value.structure, key);
        if (value.type & 0xf)
            return value;
        return FUN_00dc7e50(state, table, key, 0, 0x20);
    }
    return FUN_00dc7fd0(state, table, key, 0, 0x20);
}
