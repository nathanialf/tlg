/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the node of a table's hash part that holds a key, null
 * when there is none (FUN_00dbd610, its body not written) */
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key);

/* derived names: the value under a number (Lua's luaH_getnum): a whole
 * number of the array part reads the array, any other its node hashed by
 * its integer value; the nil object when there is none */
static inline HksObject getNumber(const HksTable *table, float number)
{
    if (HksObject *array = table->array) {
        const int index = static_cast<int>(number);
        const unsigned slot = index - 1;
        if (static_cast<float>(index) == number && slot < table->arraySize)
            return array[slot];
    }
    if (const HksNode *nodes = table->nodes) {
        const HksNode *node = &nodes[static_cast<int>(number) & table->mask];
        do {
            if ((node->key.type & 0xf) == 3 && node->key.value.number == number)
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* derived names: the value under a string (Lua's luaH_getstr), its node
 * hashed by its address (`p ^ p >> 5 ^ p >> 8` under the mask); the nil
 * object when there is none */
static inline HksObject getString(const HksTable *table, const HksObject *key)
{
    if (const HksNode *nodes = table->nodes) {
        const u64 p = reinterpret_cast<u64>(key->value.pointer);
        const HksNode *node = &nodes[table->mask & (p ^ (p >> 5) ^ (p >> 8))];
        do {
            if (node->key.value.pointer == key->value.pointer &&
                (node->key.type & 0xf) == (key->type & 0xf))
                return node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return D_1557370;
}

/* FUN_00d9bf30: a table's raw read of the value under a key (Lua's
 * luaH_get): a number by getNumber, a string (tag 4) by getString, any
 * other key the node FUN_00dbd610 finds; the nil object when there is
 * none. derived name */
// NONMATCHING: 358 bytes for 365 (3 compiles): the base tests the number (3) before the string
// (4) here reversed, keeps the string hash in 64 bits (`shr`/`xor` on rdi/rsi, here 32-bit
// xors) and ends every path in one pair of loads through two pointers (type and value, `lea
// r8, [x+0x10]; add x, 0x18`); a pointer result gave one phi, by value gives this
HksObject FUN_00d9bf30(HksTable *table, const HksObject *key)
{
    switch (key->type & 0xf) {
    case 3:
        return getNumber(table, key->value.number);
    case 4:
        return getString(table, key);
    default:
        if (const HksNode *node = FUN_00dbd610(table, key))
            return node->value;
        return D_1557370;
    }
}
