/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"

/* derived names: a mutex of the sound runtime in 16 bytes; destroying it
 * destroys the kernel's and zeroes the record */
struct Mutex05a8e170 { /* derived name */

    void destroy()
    {
        scePthreadMutexDestroy(&mutex);
        clearMemory(this, sizeof(*this));
    }

    pthread_mutex_t mutex;
    u8 unknown8[0x8];
};

/* derived names: the 0x1858-byte record the pointer at 0x5a8e170 holds,
 * with three mutexes at +0x0, +0x18 and +0x28 */
struct Record05a8e170 {  /* derived name */
    Mutex05a8e170 lock0; /* +0x0 */
    u8 unknown10[0x8];
    Mutex05a8e170 lock18; /* +0x18 */
    Mutex05a8e170 lock28; /* +0x28 */
    u8 unknown38[0x1820];
};

extern Record05a8e170 *D_5a8e170;

/* derived name: the record shut down when there is one: its mutexes
 * destroyed (+0x28, +0x0, +0x18), the record zeroed and the pointer
 * cleared; returns 0 */
int FUN_00f059c0() /* derived name */
{
    if (D_5a8e170 != 0) {
        D_5a8e170->lock28.destroy();
        D_5a8e170->lock0.destroy();
        D_5a8e170->lock18.destroy();
        clearMemory(D_5a8e170, sizeof(Record05a8e170));
        D_5a8e170 = 0;
    }
    return 0;
}
