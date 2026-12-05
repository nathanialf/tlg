/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_object01388080.h"
#include "tlg_hks.h"

/* derived names: the script C function "luaCommand" (the name FUN_00c83870
 * registers, lea at 0xc8464e): the first argument's string run as a game
 * command (FUN_00c52070); when that fails, the value at the top is popped
 * and logged as the script's error ("\nLUAERR: %s\n"), "Lua unknown error"
 * when it reads as no string. Returns 0. */
extern const char D_15b37e6[]; /* "\nLUAERR: %s\n" */
extern const char D_15b37d4[]; /* "Lua unknown error" */

int FUN_00c52070(Object05938c40 *game, const char *command); /* derived name */

int FUN_00c8b6b0(lua_State *state) /* derived name */
{
    HksObject *first = state->base;
    const char *command = first < state->top ? FUN_00db6b20(state, first, 0) : 0;
    if (FUN_00c52070(D_5938c40, command) == 0) {
        HksObject *top = state->top - 1;
        const char *error = top < state->base ? 0 : FUN_00db6b20(state, top, 0);
        pop(state, 1);
        FUN_00c831d0(state, D_15b37e6, error ? error : D_15b37d4);
    }
    return 0;
}
