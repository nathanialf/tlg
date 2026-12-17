/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016ae088.h"

/* derived name: the pool given up (PoolRef01343090::shutdown()), the list at
 * +0xa0 emptied, then the name "DemoMngr_Command" handed to the script
 * registry (FUN_00c89a10, a tail call) */
void FUN_007ec5a0(Object016ae088 *self) /* derived name */
{
    self->pool2e98.shutdown();
    FUN_0138c3b0(&self->lista0);
    FUN_00c89a10(D_5938c40->functions, "DemoMngr_Command");
}
