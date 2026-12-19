/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* The script table library's "maxn" (its table at 0x16bd100, name and
 * function in turn): the largest number among its table argument's keys, 0
 * for none; one result. */
// NONMATCHING: 483 bytes for 501 in a mini with vm-aux.cpp and hks_assert.cpp (round 2070S): through the
// header's hksi_lua_next the pop is in its own block as the base's (FUN_00dde760 and FUN_00dbc000 equal by
// it). Left: the loop's carried values: the base carries the top after the pop (r15) with the key r12 =
// top - 1 and r13 = top + 1 made at the loop's head (0xddf1d2), and the value's slot for the type test and
// numberAt as a phi of its own (rbx: setTop's base + 1 on entry, `mov rbx, r12` at 0xddf211 and 0xddf268);
// the build carries top + 1 (r12) and makes both slots from it, one register fewer (r13 unsaved). The
// API pop (hksi_lua_pop) in the loop gives the same 483 bytes. Before round 2070S: 501 bytes, 12/133,
// the pop speculated into a `cmove`.
int FUN_00ddf100(lua_State *s) /* derived name */
{
    float max = 0;
    hksi_hksL_checktable(s, 1);
    setTop(s, 1);
    pushNil(s);
    while (hksi_lua_next(s, 1)) {
        pop(s, 1);
        if (hksi_lua_type(s, -1) == 3) {
            const float v = numberAt(s, -1);
            if (v > max)
                max = v;
        }
    }
    setTop(s, 0);
    pushNumber(s, max);
    return 1;
}
