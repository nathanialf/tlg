/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the node of a table's hash part that holds a key, null
 * when there is none (FUN_00dbd610, its body not written) */
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key);

/* FUN_00d9bf30: a table's raw read of the value under a key (Lua's
 * luaH_get, its luaH_getstr and luaH_getnum written in place): a string
 * (tag 4) by its node hashed by its address (`p ^ p >> 5 ^ p >> 8` under
 * the mask), a number from the array part when it is a whole number in
 * range, else by its node hashed by its integer value, any other key the
 * node FUN_00dbd610 finds; the nil object when there is none. derived name */
// NONMATCHING: 363 bytes for 365: the base keeps the string hash's xors in 64 bits (here
// `xor edi, edx; xor esi, edi`), tests the tag difference with `and esi, 0xf` (here `test sil`),
// places the string's found block after the default's and loads the type before the value
HksObject FUN_00d9bf30(HksTable *table, const HksObject *key)
{
    switch (key->type & 0xf) {
    case 4:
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
    case 3: {
        const float number = key->value.number;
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
    default:
        if (const HksNode *node = FUN_00dbd610(table, key))
            return node->value;
        return D_1557370;
    }
}
