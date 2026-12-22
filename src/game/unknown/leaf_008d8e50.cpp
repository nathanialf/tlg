/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"
#include "tlg_hks.h"

/* derived names: the game (0x57c9390) as far as the demo manager at +0x70 */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x70];
    Object016ae088 *demoManager; /* +0x70 */
};

extern Object057c9390 *D_57c9390;

/* derived name: a script C function: the demos put back (FUN_007f1290) and
 * bit 0 of the manager's flags set, which stops its step (FUN_007efe90).
 * Returns no result. */
int FUN_008d8e50(lua_State *) /* derived name */
{
    FUN_007f1290(D_57c9390->demoManager);
    D_57c9390->demoManager->flags |= 1;
    return 0;
}
