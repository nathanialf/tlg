/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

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

/* derived name: the three blocks of a new table (leaf_00dbdce0.cpp) */
void FUN_00dbdce0(lua_State *s, size_t hashBytes, size_t arrayBytes, void **blocks);

/* derived names: the global state's count of tables made (+0x508) and the
 * seed of the next one's hash (+0x1c4, two added for each) */
struct HksTableCounts00db9340 { /* derived name */
    u8 unknown0[0x1c4];
    int tableSeed; /* +0x1c4 */
    u8 unknown1c8[0x340];
    int tableCount; /* +0x508 */
};

/* derived names: a table's whole object as its making writes it (0x40
 * bytes; tlg_hks.h's HksTable has the fields the reads use): the seed at
 * +0x18 and the hash part's last free node at +0x38 */
struct HksTableObject00db9340 { /* derived name */
    u64 flags;
    void *next;
    void *metatable;
    int seed; /* +0x18 */
    u32 mask;
    HksNode *nodes;
    HksObject *array;
    u32 arraySize;
    HksNode *lastFree; /* +0x38 */
};

/* derived name: a structure's type as the backing table's test reads it,
 * whether its instances may have a table (+0xc) and its name (+0x18) */
struct HksStructType00db9340 { /* derived name */
    size_t slotCount;
    u8 unknown8[0x4];
    int allowsBackingTable; /* +0xc */
    u8 unknown10[0x8];
    HksString *name; /* +0x18 */
};

/* FUN_00db8f50 (leaf_00db8f50.cpp): a table's value under an integer key set */
void FUN_00db8f50(HksTable *table, lua_State *s, int n, const HksObject *value);

/* derived name: a value stored in a slot of a table's array part, the value
 * taken first (FUN_00db8f50's, without the reference check) */
static inline void setArray(HksTable *table, u32 index, const HksObject value)
{
    table->array[index] = value;
}

/* derived name: a new empty table, its object, hash part and array part
 * from FUN_00dbdce0, the object cleared past its head and given the next
 * seed */
static inline HksTable *newTable(lua_State *s)
{
    ++reinterpret_cast<HksTableCounts00db9340 *>(s->global)->tableCount;
    void *blocks[3] = {0, 0, 0};
    FUN_00dbdce0(s, 0, 0, blocks);
    HksTableObject00db9340 *table = static_cast<HksTableObject00db9340 *>(blocks[0]);
    memset(reinterpret_cast<u8 *>(table) + 0x10, 0, 0x30);
    reinterpret_cast<HksTableCounts00db9340 *>(s->global)->tableSeed += 2;
    table->seed = reinterpret_cast<HksTableCounts00db9340 *>(s->global)->tableSeed << 4;
    table->mask = -1;
    if (blocks[1])
        table->nodes = static_cast<HksNode *>(blocks[1]);
    else
        table->nodes = 0;
    table->lastFree = table->nodes;
    table->array = static_cast<HksObject *>(blocks[2]);
    table->arraySize = 0;
    return reinterpret_cast<HksTable *>(table);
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
            if (global->gcState == 1 && (table->flags & 1))
                FUN_00dc6280(global->gray, table);
        }
        setArray(table, slot, *value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
    } else {
        HksStruct *structure = objectToSet->value.structure;
        HksTable *table = structure->table;
        if (!table) {
            const HksStructType00db9340 *type =
                reinterpret_cast<const HksStructType00db9340 *>(structure->type);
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
            const HksStructType00db9340 *type =
                reinterpret_cast<const HksStructType00db9340 *>(structure->type);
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
