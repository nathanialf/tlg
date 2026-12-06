/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* the marker of a table prepared for luaL_ref (tlg_hks.h) */
HksString D_598c450;

/* derived name: a table's value under any key set (its body not written) */
void FUN_00dbc790(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value);

/* derived name: a table's value under a number key set (the callee of
 * FUN_00db8f50 outside the array part, which declares it; no copy of its
 * own in the executable: the link inlines it) */
void setNumberKey(HksTable *table, lua_State *s, float number, const HksObject *value)
{
    HksObject key;
    key.value.number = number;
    key.type = 3;
    FUN_00dbc790(table, s, &key, value);
}

/* prepareForReffing (the name from its assertion message): the table
 * readied for luaL_ref: an array part of at least four slots (the table
 * barriered after the resize), the marker in slot 0, and the free slots
 * from 2 linked as light userdata, each holding the next one's index (0
 * ends the list) in slot 1; the first free slot returned, or the list's
 * head when the table is prepared already */
int FUN_00dba130(HksTable *table, lua_State *s)
{
    if (table->arraySize < 4) {
        FUN_00dbd7a0(table, s, 4, table->mask + 1);
        HksGlobal *global = s->global;
        if (global->gcState == 1 && (table->flags & 1))
            FUN_00dc6280(global->gray, table);
    }
    HksObject *array = table->array;
    if (!(array[0].value.pointer == &D_598c450 || (array[0].type & 0xf) == 4)) {
        if (!((array[0].type & 0xf) == 0 && (array[1].type & 0xf) == 0 &&
              (array[table->arraySize - 1].type & 0xf) == 0)) {
            printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
                   "%s() : \"%s\"\n\tat %s(%d)\n",
                   0x418f7421,
                   "(RegType(m_arrayPart[0]) == TNIL) && (RegType(m_arrayPart[1]) == TNIL) && "
                   "(RegType(m_arrayPart[m_arraySize - 1]) == TNIL)",
                   "prepareForReffing", "The array part must be empty before calling luaL_ref",
                   HKS_TABLE_FILE, 1737);
            __builtin_trap();
        }
        array[0].type = 4;
        array[0].value.pointer = &D_598c450;
        HksObject *head = &table->array[1];
        head->type = 2;
        head->value.pointer = reinterpret_cast<void *>(2);
        for (u32 i = 2; i < table->arraySize - 1; ++i) {
            HksObject *slot = &table->array[i];
            if (!((slot->type & 0xf) == 0)) {
                printf(
                    "Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
                    "%s() : \"%s\"\n\tat %s(%d)\n",
                    0x418f7422, "RegType(m_arrayPart[i]) == TNIL", "prepareForReffing",
                    "The array part must be empty before calling luaL_ref", HKS_TABLE_FILE, 1747);
                __builtin_trap();
            }
            slot->type = 2;
            slot->value.pointer = reinterpret_cast<void *>(static_cast<size_t>(i + 1));
        }
        HksObject *last = &table->array[table->arraySize - 1];
        last->type = 2;
        last->value.pointer = 0;
        return 2;
    }
    return array[1].value.boolean;
}
