/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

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

/* assertCanUseForReffing (the name from its assertion messages): a table
 * handed to luaL_ref must not have weak values, and unless it is prepared
 * for luaL_ref already its second array slot must not hold a light
 * userdata */
void FUN_00db9f20(HksTable *table, lua_State *s)
{
    if (!(getTableWeakness(s, table) != 1)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xfe7a8b23, "getTableWeakness(s, this) != HKS_WEAKVALUES", "assertCanUseForReffing",
               "Do not ref into tables with weak values.", HKS_TABLE_FILE, 1718);
        __builtin_trap();
    }
    if (!(isUsedForReffing(table, s) || table->arraySize < 2 ||
          (table->array[1].type & 0xf) != 2)) {
        printf(
            "Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
            "%s() : \"%s\"\n\tat %s(%d)\n",
            0xf37b8b00,
            "isUsedForReffing(s) || m_arraySize < 2 || RegType(m_arrayPart[1]) != TLIGHTUSERDATA",
            "assertCanUseForReffing", "luaL_ref table already has values in integer positions",
            HKS_TABLE_FILE, 1721);
        __builtin_trap();
    }
}
