/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the node of a table's hash part that holds a key, null
 * when there is none (FUN_00dbd610, its body not written) */
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key);

/* FUN_00d9bf30: a table's raw read of the value under a key (Lua's
 * luaH_get): a string (tag 4) by getKey, a number by getNumber, any other
 * key the node FUN_00dbd610 finds; the nil object when there is none.
 * derived name */
HksObject FUN_00d9bf30(HksTable *table, const HksObject *key)
{
    switch (key->type & 0xf) {
    case 4:
        return getKey(table, *key);
    case 3:
        return getNumber(table, key->value.number);
    default:
        if (const HksNode *node = FUN_00dbd610(table, key))
            return node->value;
        return D_1557370;
    }
}
