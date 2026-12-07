/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_table.h"
#include "tlg_libc.h"

extern const char D_15bea8d[99];  /* the assertion's format */
extern const char D_15ba12d[21];  /* "!isUsedForReffing(s)" */
extern const char D_15ba121[12];  /* "tableInsert" */
extern const char D_15ba142[72];  /* the reffing table's message */
extern const char D_15ba03c[108]; /* Table.cpp's name, as its assertions pass it */

/* tableInsert (the name from its assertion message; home Table.cpp): a
 * table's raw store of a value under a key. A number key that is an
 * integer of the array part is stored there (checkTableInsertValid first);
 * any other integer key in a table prepared for luaL_ref is refused; the
 * rest go to the hash part's store (FUN_00dbc790). The value is
 * barriered against the table after either store. */
void FUN_00d9c0e0(HksTable *table, lua_State *state, const HksObject *key, const HksObject *value)
{
    if ((key->type & 0xf) == 3) {
        const float number = key->value.number;
        const int k = static_cast<int>(number);
        if (static_cast<float>(k) == number) {
            if (k > 0 && u32(k - 1) < table->arraySize) {
                setArray(table, state, k - 1, *value);
                gcBarrier(state, reinterpret_cast<HksGcObject *>(table), value);
                return;
            }
            if (!(!isUsedForReffing(table, state))) {
                printf(D_15bea8d, 0x4723fd11, D_15ba12d, D_15ba121, D_15ba142, D_15ba03c, 1654);
                __builtin_trap();
            }
        }
    }
    FUN_00dbc790(table, state, key, value);
    gcBarrier(state, reinterpret_cast<HksGcObject *>(table), value);
}
