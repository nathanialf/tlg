/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_hks.h"

/* derived names: the script C function FUN_00874ec0 registers through
 * FUN_00c87e30 under the script name "Guide_Restart" (its description
 * "Guide_Mediate()" is the string before it): the guide's fade started over
 * (Object016b4ce0::restartFade); returns 0 (no results). The C function's
 * own name is unknown. */
// NONMATCHING: the push's growth reads the block's owner with the tag test kept (`cmp edx, 0xa` at 0x875ce8); the build folds it (equal in a probe with growOwned: tlg_game_block.h's open split)
int FUN_00875bd0(lua_State *) /* derived name */
{
    D_581e3a8->restartFade();
    return 0;
}
