/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b6bc8.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script C function FUN_00a64050 registers (lea at
 * 0xa642aa) through FUN_00c87e30 under the script name "Subtitle_Start"
 * (its description "Subtitle_Start(name)"): the name the first
 * argument's string names (interned as a copy: the last argument of
 * FUN_013baad0 0; a null or empty string names nothing) passed with the
 * object the pointer at 0x5828450 holds to FUN_00b73e10; pushes its answer and returns 1 (one
 * result). The C function's own name is unknown; the callee answers a bool
 * (`movzx eax, al` at 0xa64537). */
extern Object016b6bc8 *D_5828450; /* the subtitles (tlg_game_object016b6bc8.h) */

int FUN_00a644b0(lua_State *state) /* derived name */
{
    const char *string = 0;
    if (state->base < state->top)
        string = FUN_00db6b20(state, state->base, 0);
    const unsigned interned = Name::intern(string);
    Name name(interned);
    pushBoolean(state, D_5828450->FUN_00b73e10(name));
    return 1;
}
