/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the values given stored in a table's array part from
 * index `first` to `last` (from 1), the array grown to hold `last` first
 * (the table barriered after the resize), each store barriered (Lua's
 * OP_SETLIST) */
void FUN_00dbb1c0(HksTable *table, lua_State *s, int first, int last, const HksObject *values)
{
    if (table->arraySize < static_cast<u32>(last)) {
        const u32 size = last + 1;
        if (table->arraySize < size) {
            FUN_00dbd7a0(table, s, size, table->mask + 1);
            HksGlobal *global = s->global;
            if (global->collector.gcState == 1 && (table->flags & 1))
                FUN_00dc6280(&global->collector, table);
        }
    }
    u32 index = first - 1;
    for (u32 count = last - first + 1; count; --count, ++index, ++values) {
        const int type = values->type;
        void *const value = values->value.pointer;
        HksObject *slot = &table->array[index];
        slot->type = type;
        slot->value.pointer = value;
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), values);
    }
}
