/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_hks.h"

/* the default second name, three characters */
extern const char D_15b34b8[4];

/* derived names: the three names of an event as the script gives them,
 * each copied from its argument's temporary: the three copies (`lock inc`
 * at 0x1b0b7d to 0x1b0b8d) come after the three are read and before the
 * temporaries are released, the third first */
struct EventNames001b0a40 { /* derived name */

    EventNames001b0a40(const Name &a, const Name &b, const Name &c) : a(a), b(b), c(c) {}

    Name a; /* +0x0 */
    Name b; /* +0x4 */
    Name c; /* +0x8 */
};

/* the script C function "PostEvent" (FUN_001bd010 registers it): with at
 * least one argument, the first three as names (the second, when there is
 * none, the default D_15b34b8; the third the empty name) posted to the
 * dispatcher at +0xd0 of the object at 0x5938c40, which is read after the
 * temporaries are gone. Returns 0. */
// NONMATCHING: mini (with func_00503fb0.cpp) 168/191 at the base's 697 bytes, one compile. Left: the
// third name's count address (`lea rdx, [rax+r14+0x10]`, spilled to -0x48) formed before the first
// copy's `lock inc` where this build forms it after the third; and each release's `mov eax, -1`
// placed before its reload of the spilled address (scheduling around the same spill slots)
int FUN_001b0a40(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count > 0) {
        EventNames001b0a40 names(nameArgument(state, 1),
                                 count > 1 ? nameArgument(state, 2) : Name(D_15b34b8),
                                 count > 2 ? nameArgument(state, 3) : Name());
        D_5938c40->links->send(names.a, names.b, names.c);
    }
    return 0;
}
