/* src/include/tlg_hks_metatable.h: what Havok Script's MetaTable.h holds
 * inline (the file its assertions name, HKS_METATABLE_FILE) and the units
 * that inline it use: the weakness a table's metatable gives it
 * (FUN_00db9f20, the collector's FUN_00dc4d60). */
#ifndef TLG_HKS_METATABLE_H
#define TLG_HKS_METATABLE_H

#include "tlg_hks.h"

/* getTableWeakness (the name from its assertion message), inlined: the
 * weakness its metatable's mode string gives a table (1 for a 'v', weak
 * values, 2 for a 'k', weak keys), the metatable a table's (the first
 * event's name looked up in it) or a structure's (FUN_00dc74e0); weak
 * values are not allowed in a table used by luaL_ref */
static inline int getTableWeakness(lua_State *s, const HksTable *table)
{
    const u64 metatable = reinterpret_cast<u64>(table->metatable);
    if (!metatable)
        return 0;
    HksObject mode;
    if (metatable & 1)
        mode = FUN_00dc74e0(s->global, reinterpret_cast<const HksStruct *>(metatable & ~1ull), 0);
    else
        mode = getKey(reinterpret_cast<const HksTable *>(metatable), s->global->unknown208[0]);
    if ((mode.type & 0xf) != 4)
        return 0;
    const HksString *string = static_cast<const HksString *>(mode.value.pointer);
    int weakness = 0;
    for (size_t i = 0; i < string->length(); ++i) {
        const char c = string->data[i];
        if (c == 'k') {
            weakness |= 2;
        } else if (c == 'v') {
            if (isUsedForReffing(table, s)) {
                printf(
                    "Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
                    "%s() : \"%s\"\n\tat %s(%d)\n",
                    0x251b78aa, "!table->isUsedForReffing(s)", "getTableWeakness",
                    "It is not safe to have weak values in a table which has been used by "
                    "luaL_ref.",
                    HKS_METATABLE_FILE, 393);
                __builtin_trap();
            }
            weakness |= 1;
        }
    }
    return weakness;
}

#endif
