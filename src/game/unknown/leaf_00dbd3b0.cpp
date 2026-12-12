/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_table.h"

/* derived name: a table's raw store of a value under a number key (as
 * tableInsert, FUN_00d9c0e0, stores a number key; its checks are Table.cpp's,
 * checkTableInsertValid at lines 1774 and 1783): a key that is an integer of
 * the array part is stored there, any other as a number key through the hash
 * part's store (FUN_00dbc790); the value is barriered against the table after
 * either store (called by FUN_00dc9a30 and FUN_0149ada0) */
void FUN_00dbd3b0(HksTable *table, lua_State *s, const HksObject *value, float key)
{
    const int k = static_cast<int>(key);
    if (k > 0 && static_cast<float>(k) == key && u32(k - 1) < table->arraySize) {
        setArray(table, s, k - 1, *value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
        return;
    }
    HksObject number;
    number.value.number = key;
    number.type = 3;
    FUN_00dbc790(table, s, &number, value);
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}
