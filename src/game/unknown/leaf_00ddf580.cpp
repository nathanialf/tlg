/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: a sort's comparison (Lua's sort_comp, leaf_00ddfa00.cpp) */
int FUN_00ddfa00(lua_State *s, int a, int b, int plain);

/* derived name: Lua's set2: the two values on top stored at i and j of the
 * table in the first argument */
static inline void set2(lua_State *s, int i, int j)
{
    hksi_lua_rawseti(s, 1, i);
    hksi_lua_rawseti(s, 1, j);
}

/* derived names: Lua's auxsort: the table in the first argument sorted from
 * l to u (a quicksort, the smaller half recursively), the comparison's mode
 * passed on to it */
// NONMATCHING: 297/299, 1141 bytes for 1141 in a mini with hks_assert.cpp (rounds 1778S, 1780S). Left:
// hksi_lua_remove's index test: the base `cmp eax, 1; jle` (0xddf6de), here `cmp eax, 2; jl`. The
// same inline with the same index gives `cmp edx, 2; jl` in the rowed FUN_00dc1650 (0xdc19e3), so the
// header's form is right there; here the base had the assertion's block as the test's layout successor
// at instruction selection (the inverted branch), this build the remove loop's preheader (LoopSimplify
// places it after the test). Lead: when the remove is inlined (unit or link stage) in this function.
void FUN_00ddf580(lua_State *s, int l, int u, int plain)
{
    if (u <= l)
        return;
    hksi_lua_rawgeti(s, 1, l);
    hksi_lua_rawgeti(s, 1, u);
    if (FUN_00ddfa00(s, -1, -2, plain))
        set2(s, l, u);
    else
        hksi_lua_pop(s, 2);
    if (u - l == 1)
        return;
    int i = (l + u) / 2;
    hksi_lua_rawgeti(s, 1, l);
    hksi_lua_rawgeti(s, 1, i);
    if (FUN_00ddfa00(s, -2, -1, plain)) {
        hksi_lua_remove(s, -2);
        hksi_lua_rawgeti(s, 1, u);
        if (FUN_00ddfa00(s, -2, -1, plain))
            hksi_lua_pop(s, 2);
        else
            set2(s, i, u);
    } else {
        set2(s, l, i);
    }
    if (u - l == 2)
        return;
    hksi_lua_rawgeti(s, 1, i);
    int j = u - 1;
    i = l + 1;
    while (i <= j) {
        hksi_lua_rawgeti(s, 1, i);
        while (FUN_00ddfa00(s, -1, -2, plain)) {
            hksi_lua_pop(s, 1);
            hksi_lua_rawgeti(s, 1, ++i);
        }
        hksi_lua_rawgeti(s, 1, j);
        while (FUN_00ddfa00(s, -3, -1, plain)) {
            hksi_lua_pop(s, 1);
            hksi_lua_rawgeti(s, 1, --j);
        }
        if (i <= j) {
            if (i == j)
                hksi_lua_pop(s, 2);
            else
                set2(s, i, j);
            ++i;
            --j;
        } else {
            hksi_lua_pop(s, 2);
        }
    }
    hksi_lua_pop(s, 1);
    FUN_00ddf580(s, l, j, plain);
    FUN_00ddf580(s, i, u, plain);
}
