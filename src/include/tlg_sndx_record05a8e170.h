/* src/include/tlg_sndx_record05a8e170.h: the sound runtime's record behind
 * the pointer at 0x5a8e170 (FUN_00f059c0 shuts it down). Every name here is
 * derived. */
#ifndef TLG_SNDX_RECORD05A8E170_H
#define TLG_SNDX_RECORD05A8E170_H

#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_sce_kernel.h"

/* derived names: a mutex of the sound runtime in 16 bytes; destroying it
 * destroys the kernel's and zeroes the record */
struct Mutex05a8e170 { /* derived name */

    void lock()
    {
        scePthreadMutexLock(&mutex);
    }

    void unlock()
    {
        scePthreadMutexUnlock(&mutex);
    }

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
    u8 unknown38[0x1788];
    u64 unknown17c0; /* +0x17c0: copied into a part stopped with mode 1 (FUN_00f0b5d0) */
    u8 unknown17c8[0x58];
    u32 now; /* +0x1820: the runtime's running sample count (FUN_00ef8a70 reads it) */
    u8 unknown1824[0x34];
};

extern Record05a8e170 *D_5a8e170;

#endif
