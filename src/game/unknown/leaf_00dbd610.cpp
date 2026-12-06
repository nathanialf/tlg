/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the node after a node in its chain, kept before the nodes
 * (the link of node i at index ~i) */
static inline HksNode *nextNode(HksNode *nodes, const HksNode *node)
{
    return reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
}

/* derived name: whether two values of one type are equal: nil always,
 * booleans and numbers by their values, any other value by its pointer */
static inline int sameValue(int type, HksObject a, HksObject b)
{
    if (type == 1)
        return a.value.boolean == b.value.boolean;
    if (type == 3)
        return a.value.number == b.value.number;
    if (type == 0)
        return 1;
    return a.value.pointer == b.value.pointer;
}

/* derived names: the node of a table's hash part that holds a key, null
 * when there is none, for no hash part (the mask all ones) and for a nil
 * key. A string's chain starts at its pointer folded with itself shifted by
 * 5 and 8, a whole number's at the number, a fractional number's at its
 * truncation, any other value's at its pointer over 8 times the golden
 * ratio's constant. Called by FUN_00db98e0 and FUN_00d9bf30. */
// NONMATCHING: same size (386), 93/114: left the string chain's start (the base loads the nodes
// after the hash, rsi and rdx the other way round) and the order of the four found-node returns
// (the base's: the general chain's, the string's, the whole number's, nil's)
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key) /* derived name */
{
    const u64 mask = table->mask;
    if (mask == 0xffffffff)
        return 0;
    const int type = key->type & 0xf;
    if (type == 0)
        return 0;
    u32 hash;
    if (type == 4) {
        const u64 pointer = reinterpret_cast<u64>(key->value.pointer);
        HksNode *nodes = table->nodes;
        HksNode *node = &nodes[u32(pointer ^ (pointer >> 5) ^ (pointer >> 8)) & mask];
        do {
            if (node->key.value.pointer == key->value.pointer && (node->key.type & 0xf) == 4)
                return node;
            node = nextNode(nodes, node);
        } while (node);
        return 0;
    } else if (type == 3) {
        const float number = key->value.number;
        const int index = static_cast<int>(number);
        const float whole = static_cast<float>(index);
        if (whole == number) {
            HksNode *nodes = table->nodes;
            HksNode *node = &nodes[index & mask];
            do {
                if ((node->key.type & 0xf) == 3 && node->key.value.number == whole)
                    return node;
                node = nextNode(nodes, node);
            } while (node);
            return 0;
        }
        hash = index;
    } else {
        hash = u32(reinterpret_cast<u64>(key->value.pointer) >> 3) * 0x9e3779b1;
    }
    const HksObject wanted = *key;
    HksNode *nodes = table->nodes;
    HksNode *node = &nodes[hash & mask];
    do {
        if ((node->key.type & 0xf) == type && sameValue(type, node->key, wanted))
            return node;
        node = nextNode(nodes, node);
    } while (node);
    return 0;
}
