/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_sndx_record05a8e170.h"

/* derived name: the record shut down when there is one: its mutexes
 * destroyed (+0x28, +0x0, +0x18), the record zeroed and the pointer
 * cleared; returns 0 */
int FUN_00f059c0() /* derived name */
{
    if (D_5a8e170 != 0) {
        D_5a8e170->lock28.destroy();
        D_5a8e170->lock0.destroy();
        D_5a8e170->lock18.destroy();
        sndxClear(D_5a8e170, sizeof(Record05a8e170));
        D_5a8e170 = 0;
    }
    return 0;
}
