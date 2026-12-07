/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"
#include "tlg_hks_table.h"

/* derived name: while the collector marks, a string key stored in a marked
 * table is marked (a fixed string, its length's top bit set, left alone) */
static inline void markKey(lua_State *s, Table00dbca50 *table, HksString *key)
{
    if (s->global->collector.gcState == 1 && (table->flags & 1) &&
        static_cast<s64>(key->lengthAndFlags) >= 0) {
        HksGcObject *object = reinterpret_cast<HksGcObject *>(key);
        if (!(object->flags & 1))
            object->flags |= 1;
    }
}

/* derived name: the node of a string key in a table's hash part, null
 * when there is none or no hash part */
static inline HksNode *findString(const Table00dbca50 *table, const HksString *key)
{
    if (table->mask != 0xffffffff) {
        const u64 p = reinterpret_cast<u64>(key);
        HksNode *nodes = table->nodes;
        HksNode *node = &nodes[table->mask & (p ^ (p >> 5) ^ (p >> 8))];
        do {
            if (node->key.value.pointer == key && (node->key.type & 0xf) == 4)
                return node;
            node = reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
        } while (node);
    }
    return 0;
}

/* derived name: a value copied, its tag and its word */
static inline void setObject(HksObject *to, const HksObject *from)
{
    to->type = from->type;
    to->value = from->value;
}

/* derived names: Lua's luaH_setstr: a value stored under a string key: in
 * the key's node when the hash part has one (the key marked again when the
 * node's value was nil), the table's cache cleared and its register
 * stepped; else in a new node (FUN_00dbccb0); the value barriered */
// NONMATCHING: 570 bytes for 608, 29/170 (round 1263B, 3 compiles; the copy as tag and word, the
// lookup a helper). Left: (1) the base leaves the lookup through one exit, the node tested again
// after the loop (`test rax, rax; je` at 0xdbcae9, the insert block placed after the found path),
// the build jumps from the loop to each path; (2) the hash's terms in another register order. The
// register step is the base's since round 1384E (the word's form, tlg_hks_table.h).
void FUN_00dbca50(Table00dbca50 *table, lua_State *s, HksString *key,
                  const HksObject *value) /* derived name */
{
    if (HksNode *node = findString(table, key)) {
        if (!(node->value.type & 0xf))
            markKey(s, table, key);
        setObject(&node->value, value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
        stepCacheAndSeed(table);
        return;
    }
    HksObject object;
    object.type = 4;
    object.value.pointer = key;
    int unknown;
    HksNode *node = FUN_00dbccb0(table, s, &object, value, &unknown);
    markKey(s, table, key);
    setObject(&node->value, value);
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}

/* derived name: a value copied, taken whole first */
static inline void setValue(HksObject *to, const HksObject from)
{
    *to = from;
}

/* FUN_00dbc790: Lua's luaH_set by its arguments: a value stored under any
 * key, a nil key an error: in the key's node when there is one (the key
 * marked again when the node's value was nil), the table's cache cleared
 * and its register stepped; else in a new node, the key marked; else in
 * the array slot the new key's index names. No barrier for the value (its
 * callers make it). derived name */
// NONMATCHING: 699 bytes for 699, 181/183 single-unit and in a mini (round 1384E, 4 compiles; 1431E): every block is the base's
// but the register step's last `or`: the base keeps the result in the masked half's register (`or ecx, eax;
// mov [r12+0x18], ecx`), this build in the shifted bit's (`or eax, ecx`). The or's operands written in the
// other order (measured) moves the schedule elsewhere (163/183). Next: the two-address pass's commute choice
// against the kill order of the and and the shl.
void FUN_00dbc790(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value)
{
    if (!(key->type & 0xf))
        FUN_00d9cfb0(s, "table index is nil");
    Table00dbca50 *t = reinterpret_cast<Table00dbca50 *>(table);
    if (HksNode *node = FUN_00dbd610(table, key)) {
        if (!(node->value.type & 0xf))
            gcBarrier(s, reinterpret_cast<HksGcObject *>(table), key);
        setValue(&node->value, *value);
        stepCacheAndSeed(t);
        return;
    }
    int index;
    if (HksNode *node = FUN_00dbccb0(t, s, key, value, &index)) {
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), key);
        setValue(&node->value, *value);
        return;
    }
    const HksObject object = *value;
    setArray(table, s, index, object);
}
