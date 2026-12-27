/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: the runtime's state emptied: each pool's players given back
 * by its kind's own function (none for a null one), the state read again
 * after each call, then the state's 0x60 bytes cleared and the pointer to it
 * made null; 0 is returned. */
int FUN_00edbf60() /* derived name */
{
    if (D_5a8e010) {
        for (u32 i = 0; i < D_5a8e010->poolCount; ++i) {
            PlayerPool00edc860 &pool = D_5a8e010->pools[i];
            if (pool.ops->finalize)
                pool.ops->finalize(pool.players, pool.stride, pool.count);
        }
        clearMemory(D_5a8e010, sizeof(RampPool00eddac0));
        D_5a8e010 = 0;
    }
    return 0;
}
