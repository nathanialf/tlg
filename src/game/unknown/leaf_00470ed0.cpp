/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

/* derived name: a blank character: a control character, the space or DEL
 * (as leaf_0046b6c0.cpp's) */
static inline bool isBlank(unsigned char c)
{
    return c < 0x21 || c == 0x7f;
}

/* derived names: pushes the text from `begin` up to `end` with the blanks
 * at both ends left out (a buffer filled and its pieces joined), or the
 * empty string when either end is null or nothing but blanks is left.
 * Called by FUN_0046b6c0 for each part of `type(a,b)`. */
// NONMATCHING: 494 bytes as the base (one compile): the leading blanks' loop stays unrotated in the
// base (`mov r15, rsi; mov al, [r15]; test al, al; je; lea rsi, [r15 + 1]`, both blank tests
// back to it), the build rotates it with the first load peeled: leaf_0046b6c0.cpp's unrotated loop
// class; the trailing loop, the buffer's fill and both pushes of the empty string are the base's
void FUN_00470ed0(lua_State *state, const char *begin, const char *end)
{
    if (!begin || !end) {
        FUN_013aacc0(state, "", 0);
        return;
    }
    while (*begin && isBlank(*begin))
        ++begin;
    while (begin < end && isBlank(end[-1]))
        --end;
    if (begin == end) {
        FUN_013aacc0(state, "", 0);
        return;
    }
    luaL_Buffer buffer;
    hksi_luaL_buffinit(state, &buffer);
    hksi_luaL_addlstring(&buffer, begin, end - begin);
    luaL_pushresult(&buffer);
}
