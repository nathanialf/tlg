/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the entry of a table after a key of the array part
 * (leaf_00dbdc20.cpp) and the node of the hash part that holds a key, null
 * when there is none (FUN_00dbd610, its body not written) */
HksObject FUN_00dbdc20(HksTable *table, HksObject *key);
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key);

/* derived name: the first entry of a table's hash part from a node on
 * whose value is not nil, its key written to `key` and its value returned;
 * nil without a hash part or past its last node (as leaf_00dbdc20.cpp
 * writes it) */
static inline HksObject nextNode(const HksTable *table, const HksNode *from, HksObject *key)
{
    HksObject result;
    result.type = 0;
    result.value.pointer = 0;
    const HksNode *nodes = table->nodes;
    if (!nodes)
        return result;
    const size_t count = table->mask + 1;
    for (const HksNode *node = from; node < nodes + count; ++node) {
        if (node->value.type & 0xf) {
            const HksObject next = node->key;
            key->type = next.type;
            key->value = next.value;
            return node->value;
        }
    }
    return result;
}

/* derived name: whether a key is a number of a table's array part: a
 * whole positive number no greater than the part's size */
static inline bool inArrayPart(const HksTable *table, const HksObject *key)
{
    if ((key->type & 0xf) == 3) {
        if (const unsigned size = table->arraySize) {
            const float number = key->value.number;
            const int index = static_cast<int>(number);
            if (index > 0)
                return static_cast<float>(index) == number &&
                       static_cast<unsigned>(index - 1) < size;
        }
    }
    return false;
}

/* FUN_00db98e0: the entry of a table after a key (Lua's luaH_next): a nil
 * key or a whole number of the array part goes on in the array part
 * (FUN_00dbdc20); any other key is found in the hash part and the entry is
 * the first after its node whose value is not nil; nil when the key is not
 * in the table or was the last. derived name */
HksObject FUN_00db98e0(HksTable *table, HksObject *key)
{
    if ((key->type & 0xf) == 0 || inArrayPart(table, key))
        return FUN_00dbdc20(table, key);
    const HksNode *node = FUN_00dbd610(table, key);
    if (!node) {
        HksObject result;
        result.type = 0;
        result.value.pointer = 0;
        return result;
    }
    return nextNode(table, node + 1, key);
}
