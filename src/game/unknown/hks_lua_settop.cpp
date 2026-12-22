/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's lua_settop: nil pushed up to the frame's base plus the index, which
 * becomes the top; a negative index counts from the top. It has no address
 * of its own: the link inlines it at every call, as lua_pushboolean
 * (hks_lua_pushboolean.cpp). Out of line, its two stores of the top keep the
 * two addresses their arms made: the arms begin alike (the top's load) only
 * once the link has folded the caller's index into the negative arm, so the
 * load is hoisted by the link's last pass and the stores stay (`mov rcx,
 * [rax+0x48]; js`, 0xa8566b and 0xb75a29, then a store in each arm). */
void lua_settop(lua_State *L, int index)
{
    if (index >= 0) {
        HksObject *top = L->top;
        HksObject *newTop = L->base + index;
        for (; top < newTop; ++top)
            top->type = 0;
        L->top = newTop;
    } else {
        L->top += index + 1;
    }
}
