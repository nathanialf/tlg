/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: hksi_lua_pushfstring (FUN_00d96630) */
const char *FUN_00d96630(lua_State *s, const char *format, ...);

/* hksi_lua_typename (hks_typename.cpp) */
const char *hksi_lua_typename(lua_State *s, int tp);

/* hksi_luaL_typerror (the name from its assertion message): the argument
 * error "<type> expected, got <its type>"; the call timed */
void FUN_00dd38c0(lua_State *s, int argument, const char *type)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xa1ad082, "s != NULL", "hksi_luaL_typerror",
               "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 1224);
        __builtin_trap();
    }
    HksApiTimer timer(s);
    const char *message = FUN_00d96630(s, "%s expected, got %s", type,
                                       hksi_lua_typename(s, hksi_lua_type(s, argument)));
    FUN_00dd3450(s, argument, message);
}
