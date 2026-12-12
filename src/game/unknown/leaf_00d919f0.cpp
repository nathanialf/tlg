/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hks_obj_rawget_array and hks_obj_rawset_array (the names from their
 * assertion messages, FUN_00db9130 and FUN_00db9340): a table's or a
 * structure's value at an index, read and written raw; assertCanUseForReffing
 * and prepareForReffing (FUN_00db9f20, FUN_00dba130) */
HksObject FUN_00db9130(lua_State *state, const HksObject *table, int index);
void FUN_00db9340(lua_State *state, const HksObject *table, int index, const HksObject *value);
void FUN_00db9f20(HksTable *table, lua_State *s);
int FUN_00dba130(HksTable *table, lua_State *s);

/* hks_obj_assertCanUseForReffing (the name from its assertion messages),
 * inlined: the table at an index, or a structure's backing table, checked
 * for luaL_ref */
static inline void hks_obj_assertCanUseForReffing(const HksObject *tableObject, lua_State *s)
{
    if (!((tableObject->type & 0xf) == 5 || (tableObject->type & 0xf) == 12)) {
        hksAssertFailed(
            0xdbbaab41,
            "HKS_GET_TYPE(*tableObject) == TTABLE || HKS_GET_TYPE(*tableObject) == TSTRUCT",
            "hks_obj_assertCanUseForReffing", "index does not point to a struct/table",
            HKS_OBJECT_FILE, 590);
    }
    HksTable *ht;
    if ((tableObject->type & 0xf) == 5) {
        ht = tableObject->value.table;
    } else {
        ht = tableObject->value.structure->table;
        if (!ht) {
            hksAssertFailed(0x178ab21a, "ht", "hks_obj_assertCanUseForReffing",
                            "Structures require a backing table in order to be used with luaL_ref",
                            HKS_OBJECT_FILE, 600);
        }
    }
    FUN_00db9f20(ht, s);
}

/* hks_obj_markUsedForReffing (the name from its assertion message), inlined:
 * the table, or a structure's backing table, prepared for luaL_ref; its
 * first free slot */
static inline int hks_obj_markUsedForReffing(const HksObject *tableObject, lua_State *s)
{
    if (!((tableObject->type & 0xf) == 5 || (tableObject->type & 0xf) == 12)) {
        hksAssertFailed(
            0xdbbaab52,
            "HKS_GET_TYPE(*tableObject) == TTABLE || HKS_GET_TYPE(*tableObject) == TSTRUCT",
            "hks_obj_markUsedForReffing", "index does not point to a struct/table", HKS_OBJECT_FILE,
            617);
    }
    if ((tableObject->type & 0xf) == 5)
        return FUN_00dba130(tableObject->value.table, s);
    return FUN_00dba130(tableObject->value.structure->table, s);
}

/* hks_obj_rawlength (the name from its assertion message), inlined: a
 * table's array size, or the length of a structure's backing table (0
 * without one); the call timed */
static inline int hks_obj_rawlength(lua_State *s, const HksObject *objectToGet)
{
    HksApiTimer timer(s);
    if (!((objectToGet->type & 0xf) == 5 || (objectToGet->type & 0xf) == 12)) {
        hksAssertFailed(
            0xdbbaab29,
            "HKS_GET_TYPE(*objectToGet) == TTABLE || HKS_GET_TYPE(*objectToGet) == TSTRUCT",
            "hks_obj_rawlength", "index does not point to a struct/table", HKS_OBJECT_FILE, 543);
    }
    switch (objectToGet->type & 0xf) {
    case 5:
        return objectToGet->value.table->arraySize;
    case 12: {
        HksTable *table = objectToGet->value.structure->table;
        return table ? FUN_00db9aa0(table) : 0;
    }
    }
    return 0;
}

/* hksi_luaL_ref (the name from its assertion message): the stack's top
 * value stored in the table at an index under a new reference, which is
 * returned (-1 for nil, popped); the reference is the free list's head
 * (index 2, a light userdata holding the free reference less one) plus one,
 * the head then taking the freed slot's link, or with no free slot the
 * table's length plus one; the call timed */
// NONMATCHING: 2119 bytes for 2118 in a mini with hks_assert.cpp and leaf_00db9aa0.cpp (the length's
// call known not to write: the inner timer's -500 test folded, as the base); an aligned listing has 463
// of 466 equal (round 1784S: hks_obj_rawlength's dispatch as a switch, so no common `&value` is hoisted
// into the re-test's block and the link folds it into the assertion's type test, the base's 0xd91f2c).
// Left: (1) the timer's saved words spilled before the backing table's null test (the base after it,
// 0xd91bb4); (2) the outer mark read before the top's decrement (the base's `cmp [r12+0xc4]` after
// it, 0xd92081)
int FUN_00d919f0(lua_State *s, int t)
{
    if (!(s != 0)) {
        hksAssertFailed(0xa10a72, "s != NULL", "hksi_luaL_ref",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 1035);
    }
    HksApiTimer timer(s);
    if (typeAt(s, -1) == 0) {
        --s->top;
        return -1;
    }
    const HksObject *tableObject = indexToHksObjectFast(s, t);
    hks_obj_assertCanUseForReffing(tableObject, s);
    const HksObject head = FUN_00db9130(s, tableObject, 2);
    int ref = (head.type & 0xf) == 2 ? static_cast<int>(reinterpret_cast<s64>(head.value.pointer))
                                     : hks_obj_markUsedForReffing(tableObject, s);
    if (ref != 0) {
        if (t > LUA_REGISTRYINDEX && t <= 0)
            t += static_cast<int>(s->top - s->base) + 1;
        const HksObject next = FUN_00db9130(s, indexToHksObjectFast(s, t), ref + 1);
        void *nextFree = (next.type & 0xf) == 2 ? next.value.pointer : 0; /* derived name */
        const HksObject *table = indexToHksObjectFast(s, t);
        HksObject link;
        link.value.pointer = nextFree;
        link.type = 2;
        FUN_00db9340(s, table, 2, &link);
    } else {
        ref = hks_obj_rawlength(s, indexToHksObjectFast(s, t));
    }
    ++ref;
    FUN_00db9340(s, indexToHksObjectFast(s, t), ref, s->top - 1);
    --s->top;
    return ref;
}
