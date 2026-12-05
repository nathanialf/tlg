/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the type check of a value against the one expected
 * (leaf_00ddc540.cpp) */
void FUN_00ddc540(lua_State *s, int expectedType, const void *expected, int actualType,
                  const void *actual, const char *format, va_list arguments);

/* derived name: a value checked against the type expected (a structure's
 * by its structure type), the message formatted from `format` when they
 * differ (FUN_00ddc540) */
void FUN_00dbaf60(lua_State *s, int expectedType, const void *expected, const HksObject *value,
                  const char *format, ...) /* derived name */
{
    va_list arguments;
    va_start(arguments, format);
    const int type = value->type & 0xf;
    FUN_00ddc540(s, expectedType, expected, type, type == 12 ? value->value.structure->type : 0,
                 format, arguments);
    va_end(arguments);
}
