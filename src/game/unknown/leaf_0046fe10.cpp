/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_links002e1b30.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_hks.h"

/* derived names: the script C function "Soldier_SomeOne_HasMirrorShield"
 * (registered through FUN_00c89b70 at 0x22357a): pushes the boolean whether
 * any soldier has a bit in the holder's mask at +0x148, and returns 1. The
 * mask is volatile, as its writer treats it (tlg_game_soldiers00481ec0.h):
 * its read is ordered, so the scheduler keeps the stack top's load after
 * the compare (0x46fe22). */
int FUN_0046fe10(lua_State *state) /* derived name */
{
    pushBoolean(state, D_57c9390->world38->soldiers900->mask148 != 0);
    return 1;
}
