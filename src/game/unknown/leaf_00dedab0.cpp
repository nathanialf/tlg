/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: a script C function: pushes the value of the shared state's
 * array at +0x208 that the type tag of its first argument (its low four bits)
 * plus 27 selects, and returns 1 (one result). */
// NONMATCHING: registers only (51 bytes both, round 1219B): the base's index in eax, the
// shared state in rcx and the top in rdx; this build rotates them (index in edx, state in
// rax, top in rcx). The 32-bit add of 27 is the base's under the game line; the top read once
// into a local gives the base's store of top + 1 (`add rdx, 0x10; mov [rdi+0x48], rdx`).
int FUN_00dedab0(lua_State *state) /* derived name */
{
    HksObject *top = state->top;
    *top = state->global->unknown208[(state->base->type & 0xf) + 27];
    state->top = top + 1;
    return 1;
}
