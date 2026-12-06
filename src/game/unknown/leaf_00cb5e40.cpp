/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_sce_kernel.h"

/* derived name: the trophies' unlock flags, a bit for each of 128 */
struct TrophyFlags00cb5e40 { /* derived name */
    u32 bits[4];
};

/* The trophy imports this unit calls (their verified NID names; the types
 * are read from the calls in the base: the context and the handle 32-bit) */
int sceNpTrophyRegisterContext(int context, int handle, u64 options);
int sceNpTrophyGetTrophyUnlockState(int context, int handle, TrophyFlags00cb5e40 *flags,
                                    u32 *count);
int sceNpTrophyUnlockTrophy(int context, int handle, int trophy, int *platinum);

/* derived names: the object of the trophy thread: the trophy context and
 * handle at +0x144 and +0x148, the unlock flags at +0x14c, the trophy to
 * unlock at +0x15c, the semaphore that wakes the thread at +0x168, the
 * request's state at +0x178 (2 ends the thread) and the count of trophies
 * at +0x188 */
struct Trophies00cb5e40 { /* derived name */
    u8 unknown0[0x144];
    int context;               /* +0x144 */
    int handle;                /* +0x148 */
    TrophyFlags00cb5e40 flags; /* +0x14c */
    int trophy;                /* +0x15c */
    u8 unknown160[8];
    SceKernelSema sema; /* +0x168 */
    u8 unknown170[8];
    /* volatile: set by the threads that post a trophy and by this one */
    volatile int state; /* +0x178 */
    u8 unknown17c[0x188 - 0x17c];
    u32 count; /* +0x188 */
};

/* derived name: the trophy thread's body: the context registered and the
 * unlock flags read (the count 0 when they cannot be), then at each wake of
 * the semaphore, until the state is 2, the trophy unlocked and the state
 * set back to 0 */
void FUN_00cb5e40(Trophies00cb5e40 *self) /* derived name */
{
    if (sceNpTrophyRegisterContext(self->context, self->handle, 0) < 0)
        return;
    if (sceNpTrophyGetTrophyUnlockState(self->context, self->handle, &self->flags, &self->count) <
        0) {
        self->count = 0;
        return;
    }
    sceKernelWaitSema(self->sema, 1, 0);
    __sync_synchronize();
    while (self->state != 2) {
        int platinum = -1;
        sceNpTrophyUnlockTrophy(self->context, self->handle, self->trophy, &platinum);
        int old;
        do {
            old = self->state;
        } while (compareAndSwap(&self->state, old, 0) != old);
        sceKernelWaitSema(self->sema, 1, 0);
        __sync_synchronize();
    }
}
