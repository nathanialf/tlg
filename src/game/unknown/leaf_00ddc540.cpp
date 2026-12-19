/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived names: the names of the script VM's types from type -2
 * (leaf_00db3710.cpp's) */
extern const char *const D_16bc020[];

/* derived names: the script compiler's formatter (leaf_00dd2820.cpp),
 * hksi_luaL_where (leaf_00dd41f0.cpp), hksi_lua_pushvfstring (its body not
 * written), Lua's lua_concat (FUN_00d94bc0), the error raised with a status
 * (FUN_00db3c80) and the stack traceback of a thread pushed (FUN_00d96830,
 * "stack traceback:", its body not written) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);
void FUN_00dd41f0(lua_State *s, int level);
const char *FUN_00dd44b0(lua_State *s, const char *format, va_list arguments);
void FUN_00db3c80(lua_State *state, int code);
void FUN_00d96830(lua_State *s, lua_State *thread, int level); /* derived name */

/* derived name: a value's type checked against the one expected (a
 * structure's by its type): when both are known and differ, the error
 * raised with the place, the message formatted, what was expected and
 * what came, and the stack traceback */
void FUN_00ddc540(lua_State *s, int expectedType, const void *expected, int actualType,
                  const void *actual, const char *format, va_list arguments)
{
    if (expectedType == 0 || actualType == 0)
        return;
    if (expectedType == actualType && (expectedType != 12 || expected == actual))
        return;
    char buffer[512];
    int length;
    if (expectedType == 12)
        length = FUN_00d95b60(buffer, sizeof buffer, " (expected instance of '%s'",
                              static_cast<const HksString *>(
                                  static_cast<const HksStructurePrototype *>(expected)->name)
                                  ->data);
    else
        length =
            FUN_00d95b60(buffer, sizeof buffer, " (expected '%s'", D_16bc020[expectedType + 2]);
    if (actualType == 12)
        FUN_00d95b60(
            buffer + length, sizeof buffer - length, ", but got instance of '%s')",
            static_cast<const HksString *>(static_cast<const HksStructurePrototype *>(actual)->name)
                ->data);
    else
        FUN_00d95b60(buffer + length, sizeof buffer - length, ", but got '%s')",
                     D_16bc020[actualType + 2]);
    FUN_00dd41f0(s, 0);
    FUN_00dd44b0(s, format, arguments);
    pushString(s, buffer);
    pushString(s, "\n");
    FUN_00d96830(s, s, 0);
    FUN_00d94bc0(s, 5);
    FUN_00db3c80(s, -100);
}
