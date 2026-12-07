/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"
#include "tlg_hks_table.h"

/* derived names: a value checked against the type of a structure's slot
 * (leaf_00dba2b0.cpp), Lua's luaH_new (leaf_00d9c340.cpp) and a table's raw
 * store under a string key (leaf_00dbca50.cpp) */
void FUN_00dba2b0(lua_State *s, const HksStructSlot *slot, const HksObject *value,
                  const char *format, ...);
void *FUN_00d9c340(lua_State *state, int arrayCount, int hashCount);
void FUN_00dbca50(Table00dbca50 *table, lua_State *s, HksString *key, const HksObject *value);

/* FUN_013bf230: a structure's raw store of a value under a string key: the
 * named slot's word and type tag when its type has one (the value checked
 * against the slot's type), else its table's, the table made (room for
 * one key) when the type allows one, an error when it does not; each store
 * barriered against the structure. derived name */
// NONMATCHING: 24/201, 510 bytes for 725, single-unit and in a mini with leaf_00d9c340.cpp (round 1538E, 1
// compile): the base inlines luaH_new (FUN_00d9c340, a row) with the counts 0 and 1, this build calls it (the
// wall of FUN_00dbb020, leaf_00dbb020.cpp); the rest not worked behind it.
void FUN_013bf230(HksStruct *structure, lua_State *s, HksString *key, const HksObject *value)
{
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        const HksStructSlot &slot = type->slots[i];
        if (slot.name != key)
            continue;
        const int tag = value->type & 0xf;
        if (tag && slot.type &&
            (tag != slot.type ||
             (slot.type == 12 && value->value.structure->type->id != slot.structure)))
            FUN_00dba2b0(s, &slot, value, "Type check failed:");
        const size_t index = slot.index;
        reinterpret_cast<u8 *>(structure->words)[index / 8 * 64 + index % 8] = value->type & 0xf;
        structure->words[slot.index] = reinterpret_cast<u64>(value->value.pointer);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), value);
        return;
    }
    HksTable *table = structure->table;
    if (!table) {
        if (!type->allowsBackingTable)
            FUN_00d9cfb0(s, "Key '%s' is not defined on instances of structure '%s'.", key->data,
                         type->name->data);
        table = static_cast<HksTable *>(FUN_00d9c340(s, 0, 1));
        structure->table = table;
        HksObject object;
        object.value.table = table;
        object.type = 5;
        gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), &object);
    }
    FUN_00dbca50(reinterpret_cast<Table00dbca50 *>(table), s, key, value);
}
