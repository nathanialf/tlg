/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: a lock word (sndxSpinLock's) and the pointer it guards,
 * set by the function at 0xee7a03 and read at 0xee7d02; neither traced */
extern s32 D_5a8e0a0;
extern void *D_5a8e0a8;

/* derived name: clears the guarded pointer under its lock; 0 */
// NONMATCHING: unit alone, not linked: 218 bytes against 219, 55 instructions against
// 50 (nops apart), 36 of them the base's. The base joins the lock's two
// tries (0xee7aba jumps to the loop's); the build keeps them apart (tailmerge-01)
int FUN_00ee7a90() /* derived name */
{
    sndxSpinLock(&D_5a8e0a0);
    D_5a8e0a8 = 0;
    sndxSpinUnlock(&D_5a8e0a0);
    return 0;
}
