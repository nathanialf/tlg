/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_hks.h"

/* the default second name, three characters */
extern const char D_15b34b8[4];

/* the script C function "PostEvent" (FUN_001bd010 registers it): with at
 * least one argument, the first three as names (the second, when there is
 * none, the default D_15b34b8; the third the empty name) make a message,
 * whose copy goes to the dispatcher at +0xd0 of the object at 0x5938c40. The
 * message copies the three names (`lock inc` at 0x1b0b7d to 0x1b0b8d) before
 * the arguments' temporaries are released, the third first; the dispatcher is
 * read after that, and the message's own names go last. Returns 0. */
// NONMATCHING: mini 187/191 at the base's 697 bytes. Left: the third name's count address
// (`lea rdx, [rax+r14+0x10]`, 0x1b0b71) formed before the message's first `lock inc` where this
// build forms it after the third; and `mov rsi, rbx` (0x1b0c39) before the copy's first `lock inc`
int FUN_001b0a40(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    if (count > 0) {
        Object016a7620 message(nameArgument(state, 1),
                               count > 1 ? nameArgument(state, 2) : Name(D_15b34b8),
                               count > 2 ? nameArgument(state, 3) : Name());
        D_5938c40->links->sendCopy(message);
    }
    return 0;
}
