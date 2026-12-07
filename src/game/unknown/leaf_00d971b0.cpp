/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"

/* derived name: a value checked against the type of a structure's slot,
 * the error raised with the message when they differ (leaf_00dba2b0.cpp) */
void FUN_00dba2b0(lua_State *s, const HksStructSlot *slot, const HksObject *value,
                  const char *format, ...);

/* derived name: the word an object keeps for its metatable: null for nil,
 * a structure's pointer with its low bit set, a table's as it is
 * (FUN_00d96dd0 reads it back) */
inline void *metatableWord(const HksObject *metatable)
{
    switch (metatable->type & 0xf) {
    case 0:
        return 0;
    case 12:
        return reinterpret_cast<void *>(reinterpret_cast<u64>(metatable->value.structure) | 1);
    default:
        return metatable->value.pointer;
    }
}

/* derived name: Lua's lua_setmetatable by its arguments: a structure's,
 * a full userdata's or a table's own metatable set (barriered against the
 * object), a structure's only when its type has a meta slot and the value
 * passes the slot's type; any other type's in the registry under the
 * global's key for the type; timed as an API call */
int FUN_00d971b0(lua_State *state, const HksObject *object, const HksObject *metatable)
{
    HksApiTimer timer(state);
    const int type = object->type & 0xf;
    if (type == 5) {
        object->value.table->metatable = metatableWord(metatable);
        gcBarrier(state, reinterpret_cast<HksGcObject *>(object->value.pointer), metatable);
    } else if (type == 7) {
        static_cast<HksUserdata *>(object->value.pointer)->metatable = metatableWord(metatable);
        gcBarrier(state, reinterpret_cast<HksGcObject *>(object->value.pointer), metatable);
    } else if (type == 12) {
        HksStruct *structure = object->value.structure;
        if (!structure->type->meta)
            FUN_00d9cfb0(state, "Cannot set meta slot as it is not defined in structure '%s'.",
                         structure->type->name->data);
        const HksStructurePrototype *prototype = structure->type;
        const int tag = metatable->type & 0xf;
        const HksStructSlot &slot = prototype->slots[1];
        if (tag && slot.type &&
            (tag != slot.type ||
             (slot.type == 12 && metatable->value.structure->type->id != slot.structure)))
            FUN_00dba2b0(state, &slot, metatable,
                         "Type check failed when setting meta slot on instance of '%s':",
                         prototype->name->data);
        structure->metatable = metatableWord(metatable);
        gcBarrier(state, reinterpret_cast<HksGcObject *>(object->value.pointer), metatable);
    } else {
        HksGlobal *global = state->global;
        FUN_00d9c0e0(global->registry.value.table, state, &global->unknown208[type + 27],
                     metatable);
    }
    return 0;
}
