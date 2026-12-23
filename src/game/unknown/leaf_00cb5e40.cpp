/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_trophies00cb5f90.h"
#include "tlg_sce_kernel.h"

/* The trophy imports this unit calls (their verified NID names; the types
 * are read from the calls in the base: the context and the handle 32-bit) */
int sceNpTrophyRegisterContext(int context, int handle, u64 options);
int sceNpTrophyGetTrophyUnlockState(int context, int handle, TrophyFlags00cb5f90 *flags,
                                    int *count);
int sceNpTrophyUnlockTrophy(int context, int handle, int trophy, int *platinum);

/* derived name: the trophy thread's body: the context registered and the
 * unlock flags read (the count 0 when they cannot be), then at each wake of
 * the semaphore, until the state is 2, the trophy unlocked and the state
 * set back to 0 */
void FUN_00cb5e40(void *argument) /* derived name */
{
    Trophies00cb5f90 *self = static_cast<Trophies00cb5f90 *>(argument);
    if (sceNpTrophyRegisterContext(self->context, self->handle, 0) < 0)
        return;
    if (sceNpTrophyGetTrophyUnlockState(self->context, self->handle, &self->flags,
                                        &self->count188) < 0) {
        self->count188 = 0;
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
