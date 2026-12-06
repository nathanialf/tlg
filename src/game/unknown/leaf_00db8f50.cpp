/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: a table's value under any key set (its body not written) */
void FUN_00dbc790(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value);

/* checkTableInsertValid (the name from its assertions' text), inlined: in
 * a table prepared for luaL_ref a slot written by its index is neither one
 * of the two the references' list is kept in nor a free slot of the list */
static inline void checkTableInsertValid(const HksTable *table, lua_State *s, u32 index)
{
    if (isUsedForReffing(table, s)) {
        if (!(index > 1)) {
            printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
                   "%s() : \"%s\"\n\tat %s(%d)\n",
                   0x2451abda, "index > 1", "checkTableInsertValid",
                   "It is undefined to write integer keys to table used with luaL_ref",
                   HKS_TABLE_FILE, 1774);
            __builtin_trap();
        }
        if ((table->array[index].type & 0xf) == 2) {
            u32 freeListIndex = reinterpret_cast<size_t>(table->array[1].value.pointer);
            while (freeListIndex != 0) {
                if (!(index != freeListIndex)) {
                    printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) "
                           "failed\n\tin %s() : \"%s\"\n\tat %s(%d)\n",
                           0x2451abd9, "index != freeListIndex", "checkTableInsertValid",
                           "It is undefined to write integer keys to table used with luaL_ref",
                           HKS_TABLE_FILE, 1783);
                    __builtin_trap();
                }
                freeListIndex = reinterpret_cast<size_t>(table->array[freeListIndex].value.pointer);
            }
        }
    }
}

/* derived name: a value stored in a slot of the table's array part, the
 * value taken first */
static inline void setArray(HksTable *table, lua_State *s, u32 index, const HksObject value)
{
    checkTableInsertValid(table, s, index);
    table->array[index] = value;
}

/* derived names: a table's value under an integer key set (Lua's
 * luaH_setnum by its arguments, the callee of FUN_00db8c70): in the array
 * part when the key falls in it, else under the key as a number; then the
 * collector's barrier for the table */
// NONMATCHING: the barrier's FUN_00dc6090 is a tail call in the base and a call here: the number key is a local whose address goes to FUN_00dbc790 before it (equal otherwise; FUN_00dbd3b0, the same setter under a float, has the call form in its own key path)
void FUN_00db8f50(HksTable *table, lua_State *s, int n, const HksObject *value) /* derived name */
{
    const u32 index = n - 1;
    if (index < table->arraySize) {
        setArray(table, s, index, *value);
    } else {
        HksObject key;
        key.value.number = static_cast<float>(n);
        key.type = 3;
        FUN_00dbc790(table, s, &key, value);
    }
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}
