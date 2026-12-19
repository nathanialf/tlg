/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: a value's type checked against the one expected, the error
 * raised with the formatted message when they differ (leaf_00ddc540.cpp) */
void FUN_00ddc540(lua_State *s, int expectedType, const void *expected, int actualType,
                  const void *actual, const char *format, va_list arguments);

/* FUN_00dba2b0: a value checked against the type of the structure's slot
 * it is stored in, a structure against the slot's structure type; the
 * message and its arguments are the error's when the types differ.
 * derived name */
void FUN_00dba2b0(lua_State *s, const HksStructSlot *slot, const HksObject *value,
                  const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    const HksStructurePrototype *expected = 0;
    const int expectedType = slot->type;
    if (expectedType == 12) {
        const u32 number = slot->structure - 1;
        expected = s->global->structuresById[number];
    }
    const HksStructurePrototype *actual = 0;
    const int actualType = value->type & 0xf;
    if (actualType == 12)
        actual = value->value.structure->type;
    FUN_00ddc540(s, expectedType, expected, actualType, actual, format, arguments);
    va_end(arguments);
}
