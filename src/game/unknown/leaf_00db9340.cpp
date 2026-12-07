/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_table.h"

/* the assertion's and the error's strings (docs/LEGAL.md) */
extern const char D_15bea8d[99];  /* the assertion's format */
extern const char D_15bb502[78];  /* the assertion's text */
extern const char D_15bb4ed[21];  /* "hks_obj_rawset_array" */
extern const char D_15b9262[39];  /* the assertion's message */
extern const char D_15b918d[104]; /* HKS_OBJECT_FILE */
extern const char D_15bb42a[96];  /* the error for a structure without a backing table */
extern const char D_15bb38b[66];  /* hks_obj_rawseti's assertion's text */
extern const char D_15bb41a[16];  /* "hks_obj_rawseti" */

/* derived name: Lua's luaG_runerror by its arguments */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* FUN_00db8f50 (leaf_00dbca50.cpp): a table's value under an integer key set */
void FUN_00db8f50(HksTable *table, lua_State *s, int n, const HksObject *value);

/* derived name: a value stored in a slot of a table's array part, the value
 * taken first (FUN_00db8f50's, without the reference check) */
static inline void setArray(HksTable *table, u32 index, const HksObject value)
{
    table->array[index] = value;
}

/* hks_obj_rawset_array (the name from its assertion message): a value
 * stored at an index from 1 of a table or a structure: a table's array
 * part grown to hold it (the table barriered after the resize), the store
 * barriered; a structure's backing table, made when it has none (an error
 * when its type allows none), the value set in it; the call timed */
// NONMATCHING: 960 bytes for 954, 225 of 228 base lines in place (round 1370E, 4 compiles; the same in a mini
// with leaf_00dbdce0.cpp and leaf_00db8f50.cpp): the structure's path, the backing table's making and
// both barriers are the base's; around the array's resize the base keeps the slot in r14 and the value in r15
// and reloads the stack guard's address from the GOT after each call, this build keeps the guard in r15
// and the value in r14 and spills the slot. Lead: what weighs the slot over the guard (its uses, or the
// resize's block frequency).
void FUN_00db9340(lua_State *s, const HksObject *objectToSet, int index, const HksObject *value)
{
    HksApiTimer timer(s);
    if (!((objectToSet->type & 0xf) == 5 || (objectToSet->type & 0xf) == 12)) {
        printf(D_15bea8d, 0xdbbaaa2a, D_15bb502, D_15bb4ed, D_15b9262, D_15b918d, 446);
        __builtin_trap();
    }
    if ((objectToSet->type & 0xf) == 5) {
        HksTable *table = objectToSet->value.table;
        const u32 slot = index - 1;
        if (table->arraySize < static_cast<u32>(index)) {
            FUN_00dbd7a0(table, s, index, table->mask + 1);
            HksGlobal *global = s->global;
            if (global->collector.gcState == 1 && (table->flags & 1))
                FUN_00dc6280(&global->collector, table);
        }
        setArray(table, slot, *value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
    } else {
        HksStruct *structure = objectToSet->value.structure;
        HksTable *table = structure->table;
        if (!table) {
            const HksStructurePrototype *type = structure->type;
            if (!type->allowsBackingTable)
                FUN_00d9cfb0(s, D_15bb42a, index, type->name->data);
            table = newTable(s);
            structure->table = table;
            HksObject object;
            object.value.table = table;
            object.type = 5;
            gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), &object);
        }
        FUN_00db8f50(table, s, index, value);
    }
}

/* hks_obj_rawseti (the name from its assertion message): a value stored
 * under an integer key of a table or a structure: in a table by
 * FUN_00db8f50; in a structure's backing table, made when it has none (an
 * error when its type allows none), the same way; the call timed */
void FUN_00db8c70(lua_State *s, const HksObject *tbl, int n, HksObject *value)
{
    HksApiTimer timer(s);
    if (!((tbl->type & 0xf) == 5 || (tbl->type & 0xf) == 12)) {
        printf(D_15bea8d, 0x7821eb8e, D_15bb38b, D_15bb41a, D_15b9262, D_15b918d, 390);
        __builtin_trap();
    }
    if ((tbl->type & 0xf) == 5) {
        FUN_00db8f50(tbl->value.table, s, n, value);
    } else {
        HksStruct *structure = tbl->value.structure;
        HksTable *table = structure->table;
        if (!table) {
            const HksStructurePrototype *type = structure->type;
            if (!type->allowsBackingTable)
                FUN_00d9cfb0(s, D_15bb42a, n, type->name->data);
            table = newTable(s);
            structure->table = table;
            HksObject object;
            object.value.table = table;
            object.type = 5;
            gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), &object);
        }
        FUN_00db8f50(table, s, n, value);
    }
}
