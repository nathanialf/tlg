/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_game_object013c8500.h"
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: the VM's allocation of an object of a kind (0x1b for a
 * userdata; FUN_013bd0a0, its body not written) */
void *FUN_013bd0a0(lua_State *s, size_t size, unsigned type);

/* hksi_lua_newuserdata (the name from its assertion message): a userdata of
 * `size` bytes pushed, its environment the running function's (the
 * globals outside any call), linked first in the global's list; its value
 * returned; the call timed */
void *FUN_00dba890(lua_State *s, size_t size)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xf201298a, "s != NULL", "hksi_lua_newuserdata",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1529);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    if (!(s->top < s->last)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xdbb05c0f, "S_STACK_NOT_FULL(s)", "hksi_lua_newuserdata", "API stack overflow",
               HKS_VM_CORE_FILE, 1535);
        __builtin_trap();
    }
    ++s->global->userdataCount;
    HksUserdata *userdata =
        static_cast<HksUserdata *>(FUN_013bd0a0(s, size + sizeof(HksUserdata), 0x1b));
    userdata->metatable = 0;
    void **environment;
    if (static_cast<int>(s->callInfo - s->callInfos) >= 0)
        environment = &static_cast<HksClosure *>(s->base[-1].value.pointer)->environment;
    else
        environment = &s->globalTable.value.pointer;
    userdata->environment = *environment;
    HksGlobal *global = s->global;
    userdata->next = global->userdata;
    global->userdata = userdata;
    HksObject *top = s->top;
    top->type = 7;
    top->value.pointer = userdata;
    s->top = top + 1;
    global = s->global;
    userdata->flags &= ~1ull;
    if (global->collector.keptUserdata->next == userdata)
        global->collector.keptUserdata = userdata;
    return userdata + 1;
}

extern const char D_15b9fc2[29]; /* "Too many structures defined." */

void *FUN_00dba890(lua_State *state, unsigned long size);
void *FUN_013bd790(lua_State *s, size_t size, int kind); /* derived name */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* derived name: a collected object pushed with its tag, the tag stored
 * first */
static inline void pushObject(lua_State *s, int type, void *object)
{
    HksObject *top = s->top;
    top->type = type;
    top->value.pointer = object;
    s->top = top + 1;
}

/* derived name: a slot of a definition by a 32-bit index (0xdb3142, made
 * again from the walk's byte counter; FUN_00dba3a0's walk cuts its 64-bit
 * counter to 32 bits for the same) */
static inline HksStructSlot &slotAt(HksStructurePrototype *structure, u32 index)
{
    return structure->slots[index];
}

/* derived name: the VM's side of a new structure type: its id the count
 * plus one, its prototype a userdata holding a copy of the definition, set
 * in the table of structure types under its name and kept in the array by
 * id (doubled when full); a slot holding the structure itself (0x3ff) given
 * the new id. In line in FUN_00db2d40 (0xdb2f42) and, by its message, in
 * FUN_00d98d00 (0xd9ba89) */
void defineStructure(lua_State *s, const HksStructurePrototype *definition)
{
    const u16 id = s->global->structureCount + 1;
    if (id >= 0x400)
        FUN_00d9cfb0(s, D_15b9fc2);
    if (s->top + 3 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 3);
    pushObject(s, 5, s->global->structureTypes);
    pushObject(s, 4, definition->name);
    const size_t size =
        offsetof(HksStructurePrototype, slots) + definition->slotCount * sizeof(HksStructSlot);
    HksStructurePrototype *structure = static_cast<HksStructurePrototype *>(FUN_00dba890(s, size));
    memcpy(structure, definition, size);
    FUN_00db84e0(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
    if (s->global->structureCapacity == s->global->structureCount) {
        HksStructurePrototype **grown = static_cast<HksStructurePrototype **>(FUN_013bd790(
            s, s->global->structureCapacity * 2 * sizeof(HksStructurePrototype *), 0x13));
        memcpy(grown, s->global->structuresById,
               s->global->structureCapacity * sizeof(HksStructurePrototype *));
        externalFree(s, s->global->structuresById,
                     s->global->structureCapacity * sizeof(HksStructurePrototype *), 0x13);
        s->global->structureCapacity *= 2;
        s->global->structuresById = grown;
    }
    structure->id = id;
    s->global->structuresById[s->global->structureCount] = structure;
    ++s->global->structureCount;
    for (u8 i = 0; i < structure->slotCount; ++i)
        if (slotAt(structure, i).structure == 0x3ff)
            slotAt(structure, i).structure = id;
}
