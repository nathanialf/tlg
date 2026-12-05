/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"

/* derived names: the 32-byte record the pointer at 0x5ace480 holds; its
 * fields are not traced */
struct Record05ace480 { /* derived name */
    u8 unknown0[0x20];
};

extern Record05ace480 *D_5ace480;

/* derived name: the record released when there is one: zeroed and the
 * pointer cleared; returns 0 */
int FUN_00f0ef10() /* derived name */
{
    if (D_5ace480 != 0) {
        clearMemory(D_5ace480, sizeof(Record05ace480));
        D_5ace480 = 0;
    }
    return 0;
}
