/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* luaL_optinteger (leaf_00dc0440.cpp) */
int FUN_00dc0440(lua_State *s, int argument, int def);

/* The script base library's "tonumber" (Lua's luaB_tonumber; its entry in
 * the table at 0x16bc680, derived name): in base 10 a number argument as it
 * is, else the number it converts to, nil when it converts to none; in
 * another base (2 to 36) the string argument read as an unsigned number
 * with only spaces after it, else nil; one result. */
int FUN_00dedd30(lua_State *s) /* derived name */
{
    luaL_checkany(s, 1);
    const int base = FUN_00dc0440(s, 2, 10);
    setTop(s, 1);
    if (base == 10) {
        if (typeOf(s, 1) == 3)
            return 1;
        const float n = toNumber(s, 1);
        if (n != 0 || isNumber(s, 1)) {
            pushNumber(s, n);
            return 1;
        }
    } else {
        const char *s1 = hksi_luaL_checklstring(s, 1, 0);
        if (!(2 <= base && base <= 36))
            FUN_00dd3450(s, 2, "base out of range");
        char *s2;
        const unsigned long n = _Stoul(s1, &s2, base);
        if (s1 != s2) {
            while (isspace(*s2))
                s2++;
            if (*s2 == '\0') {
                pushNumber(s, (float)n);
                return 1;
            }
        }
    }
    pushNil(s);
    return 1;
}
