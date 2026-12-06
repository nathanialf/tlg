/* Havok Script's object access (hksObject.cpp, the file its assertions name:
 * HKS_OBJECT_FILE). */
#include "tlg_hks.h"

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

/* hks_obj_rawgeti (the name from its assertion message): the value of a
 * table or a structure under an integer key copied out, a structure's from
 * its table (the nil value without one); the call timed */
// NONMATCHING: 52/165, 675 bytes for 656: both paths' searches and their two
// tails as the base's (the found value's type and pointer words addressed
// apart, r14 and rbx), but a structure without a table copies the nil value
// in a block of its own (the padding word too) where the base points r14 and
// rbx at it before the table's null test and joins the tail; the two tails'
// load orders are swapped (the base's table tail reads the type first)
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
        const HksTable *table = tbl->value.structure->table;
        *value = table ? findInteger(table, n) : D_1557370;
    }
}
