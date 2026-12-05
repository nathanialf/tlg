/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: an optional integer argument, the default when it is absent
 * (FUN_00dc0440, leaf_00de14d0.cpp's declaration) */
int FUN_00dc0440(lua_State *s, int argument, int def);

/* derived name: Lua's posrelat: a position counted from the end made one
 * from the start */
static inline int posrelat(int pos, size_t len)
{
    if (pos < 0)
        pos += (int)len + 1;
    return pos;
}

/* derived name: the string library's "byte" (Lua's str_byte; its entry in
 * the table at 0x16bcfa0): the codes of the first argument's characters
 * from the second position (1 by default) to the third (the second by
 * default), one number each */
int FUN_00de0ef0(lua_State *state)
{
    size_t l = 0;
    const char *s = hksi_luaL_checklstring(state, 1, &l);
    int posi = FUN_00dc0440(state, 2, 1);
    int pose = FUN_00dc0440(state, 3, posi);
    posi = posrelat(posi, l);
    pose = posrelat(pose, l);
    if (posi <= 0)
        posi = 1;
    pose = pose < (int)l + 1 ? pose : (int)l;
    if (posi > pose)
        return 0;
    const int n = pose - posi + 1;
    hksi_luaL_checkstack(state, n, "string slice too long");
    for (int i = posi; i <= pose; i++)
        pushInteger(state, (unsigned char)*(s + i - 1));
    return n;
}
