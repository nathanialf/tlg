/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_table.h"

/* derived names: a table's value under an integer key set (Lua's
 * luaH_setnum by its arguments, the callee of FUN_00db8c70): in the array
 * part when the key falls in it, else under the key as a number; then the
 * collector's barrier for the table */
// NONMATCHING: the barrier's FUN_00dc6090 is a tail call in the base and a call here: the number key is a local whose address goes to FUN_00dbc790 before it (equal otherwise; FUN_00dbd3b0, the same setter under a float, has the call form in its own key path)
void FUN_00db8f50(HksTable *table, lua_State *s, int n, const HksObject *value) /* derived name */
{
    const u32 index = n - 1;
    if (index < table->arraySize) {
        setArray(table, s, index, *value);
    } else {
        HksObject key;
        key.value.number = static_cast<float>(n);
        key.type = 3;
        FUN_00dbc790(table, s, &key, value);
    }
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}
