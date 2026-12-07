/* src/include/tlg_hks_table.h: the script VM's table as its stores read it
 * (Table.cpp, HKS_TABLE_FILE): the hash part's mask and nodes, the
 * metamethods' cache and the register a store steps, a new key's node, and
 * the check of a store into a table prepared for luaL_ref. */
#ifndef TLG_HKS_TABLE_H
#define TLG_HKS_TABLE_H

#include "tlg_hks.h"

/* derived name: a store's step of the table's word at +0x18: the
 * metamethods' cache (the low four bits) cleared and the register above it
 * shifted down one, its new top bit the first and third bits' parity */
static inline void stepCacheAndSeed(HksTable *table)
{
    const u32 word = table->seed;
    table->seed = (word >> 1 & 0x7ffffff0) | (word >> 4 ^ word >> 6) << 31;
}

/* derived name: the floor of the base-2 logarithm of the bytes 0 to 255,
 * plus one (Lua 5.1's log_2 of luaO_log2) */
extern const u8 D_151f0a0[256];

/* derived name: the smallest power-of-two exponent at least x's (Lua's
 * ceillog2 over luaO_log2; FUN_00d9c340, FUN_00dbccb0) */
static inline unsigned ceilLog2(unsigned x)
{
    x -= 1;
    unsigned l = 0;
    while (x >= 256) {
        l += 8;
        x >>= 8;
    }
    return l + D_151f0a0[x];
}

/* derived name: the node of a key in a table's hash part, null when there
 * is none (leaf_00dbca50.cpp) */
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key);

/* derived name: a new key's node in a table, the value given; null when
 * the key is an integer of the array part, its index then written to the
 * last argument (leaf_00dbca50.cpp) */
HksNode *FUN_00dbccb0(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value,
                      int *index);

/* derived name: a table's value under any key set (Lua's luaH_set by its
 * arguments, leaf_00dbca50.cpp) */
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

/* derived name: the three blocks of a new table (leaf_00dbdce0.cpp) */
void FUN_00dbdce0(lua_State *s, size_t hashBytes, size_t arrayBytes, void **blocks);

/* derived name: a new empty table, its object, hash part and array part
 * from FUN_00dbdce0, the object cleared past its head and given the next
 * seed */
static inline HksTable *newTable(lua_State *s)
{
    ++s->global->tableCount;
    void *blocks[3] = {0, 0, 0};
    FUN_00dbdce0(s, 0, 0, blocks);
    HksTable *table = static_cast<HksTable *>(blocks[0]);
    memset(reinterpret_cast<u8 *>(table) + 0x10, 0, 0x30);
    s->global->tableSeed += 2;
    table->seed = s->global->tableSeed << 4;
    table->mask = -1;
    if (blocks[1])
        table->nodes = static_cast<HksNode *>(blocks[1]);
    else
        table->nodes = 0;
    table->lastFree = table->nodes;
    table->array = static_cast<HksObject *>(blocks[2]);
    table->arraySize = 0;
    return table;
}

#endif
