/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx.h"
#include "tlg_types.h"

/* derived name: the game's frame state (tlg_game_speed.h), here only the
 * frame's time step at +0x190 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x190];
    float step; /* +0x190 */ /* derived name */
};

extern Object05938c40 *D_5938c40;

/* the runtime advanced by the frame's time step (sceSndxUpdate, tlg_sndx.h, held inlined) */
void FUN_00ebdda0() /* derived name */
{
    sceSndxUpdate(D_5938c40->step);
}
