/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: a table as its store under a string reads it (tlg_hks.h's
 * HksTable; +0x18 joins it when the shared header is next opened): at +0x18
 * the metamethods' cache in the low four bits (cleared by a store, as Lua's
 * `flags = 0`) and a 28-bit shift register stepped with it, the mask of the
 * hash part (-1 without one) and its nodes */
struct Table00dbca50 { /* derived name */
    u64 flags;
    u8 unknown8[0x10];
    u32 cache : 4;  /* +0x18 */
    u32 seed : 28;  /* +0x18 */
    u32 mask;       /* +0x1c */
    HksNode *nodes; /* +0x20 */
};

/* derived name: a new key's node in a table, the value given (its body not
 * written) */
HksNode *FUN_00dbccb0(Table00dbca50 *table, lua_State *s, const HksObject *key,
                      const HksObject *value, int *unknown);

/* derived name: while the collector marks, a string key stored in a marked
 * table is marked (a fixed string, its length's top bit set, left alone) */
static inline void markKey(lua_State *s, Table00dbca50 *table, HksString *key)
{
    if (s->global->gcState == 1 && (table->flags & 1) &&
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
// NONMATCHING: 568 bytes for 608, 29/170 (round 1263B, 3 compiles; the copy as tag and word, the
// lookup a helper). Left: (1) the base leaves the lookup through one exit, the node tested again
// after the loop (`test rax, rax; je` at 0xdbcae9, the insert block placed after the found path),
// the build jumps from the loop to each path; (2) the register step: the base masks the whole word
// (`shr ecx, 1; and ecx, 0x7ffffff0`, the feedback `shl eax, 0x1f`), the build shifts the field
// down and back up (`shl eax, 4`): the field's spelling is not the base's; (3) the hash's terms
// in another register order.
void FUN_00dbca50(Table00dbca50 *table, lua_State *s, HksString *key,
                  const HksObject *value) /* derived name */
{
    if (HksNode *node = findString(table, key)) {
        if (!(node->value.type & 0xf))
            markKey(s, table, key);
        setObject(&node->value, value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
        table->cache = 0;
        table->seed = (table->seed >> 1) | ((table->seed >> 2) ^ table->seed) << 27;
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
