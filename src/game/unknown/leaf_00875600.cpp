/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script C function FUN_00874ec0 registers through
 * FUN_00c87e30 under the script name "Guide_fadeOut": the name the second
 * argument's string names (interned as a copy; a null or empty string names
 * nothing) added to the guide's fading names with the first argument's
 * number as the time (Object016b4ce0::fadeOut, held in line); returns 0 (no
 * results). The C function's own name is unknown. */
int FUN_00875600(lua_State *state) /* derived name */
{
    const char *string = 0;
    if (state->base + 1 < state->top)
        string = FUN_00db6b20(state, state->base + 1, 0);
    const unsigned interned = Name::intern(string);
    Name name(interned);
    const float time = toNumber(state, 1);
    D_581e3a8->fadeOut(name, time);
    return 0;
}
