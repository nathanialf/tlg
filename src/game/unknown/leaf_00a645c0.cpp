/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b6bc8.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script C function FUN_00a64050 registers (lea at
 * 0xa642ef) through FUN_00c87e30 under the script name "Subtitle_PreLoad"
 * (its description "Subtitle_PreLoad(name)"): the name the first
 * argument's string names (interned as a copy: the last argument of
 * FUN_013baad0 0; a null or empty string names nothing) passed with the
 * subtitles the pointer at 0x5828450 holds to FUN_00b739c0; returns 0 (no
 * results). The C function's own name is unknown; the callee's return type
 * is not traced. */
extern Object016b6bc8 *D_5828450; /* the subtitles (tlg_game_object016b6bc8.h) */

// NONMATCHING: the name's keep (module, 194 bytes against 191): the base keeps its index in ebx across FUN_00b739c0
// and the release's `lock xadd`; the build reloads it from the slot, the only difference left. Round 960B: the
// callee is written (func_00b74520.cpp, a draft for D88's flags copy) and the probe of the two units still
// reloads: the callee hands the name on to FUN_00b73b40. Round 969B: FUN_00b73b40 written (a draft in
// func_00b74520.cpp); a probe with it still reloads: it hands the name to FUN_00e96620 (0x2fa, not written,
// a D88 spin lock's wait loop), so the link cannot mark it read-only. The name is made once from its index
// (Name::intern), as FUN_00875410's.
// The base keeps the name's index in ebx across FUN_00b739c0 and the release's `lock xadd`
// by the memory dependence rule (tools/patches/llvm-3.7.1-atomic-01-ordered-rmw-uncaptured-local.patch).
int FUN_00a645c0(lua_State *state) /* derived name */
{
    const char *string = 0;
    if (state->base < state->top)
        string = FUN_00db6b20(state, state->base, 0);
    const unsigned interned = Name::intern(string);
    Name name(interned);
    D_5828450->FUN_00b739c0(name);
    return 0;
}
