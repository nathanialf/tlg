/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* derived names: the object of slot 2 of the vtable at 0x16ba8f0 (stored by
 * FUN_00d5f7d0, leaf_013b9d60.cpp): a mutex at +0x8 and, at +0x14, whether
 * it was made */
struct Object00d5fad0 { /* derived name */
    u8 unknown0[0x8];
    pthread_mutex_t mutex; /* +0x8 */
    u8 unknown10[0x4];
    int created; /* +0x14 */
};

/* derived name: makes the recursive (type 3) mutex named "_sound" once;
 * 0 when it was already made, else whether it was made now */
int FUN_00d5fad0(Object00d5fad0 *self)
{
    if (self->created)
        return 0;
    pthread_mutexattr_t attr;
    scePthreadMutexattrInit(&attr);
    scePthreadMutexattrSettype(&attr, 3);
    scePthreadMutexattrSetprotocol(&attr, 0);
    const int result = scePthreadMutexInit(&self->mutex, &attr, "_sound");
    scePthreadMutexattrDestroy(&attr);
    self->created = result == 0;
    return self->created;
}
