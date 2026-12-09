/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_referenced.h"
#include "tlg_lib_unknown.h"

/* The router the game's thread-local pointer at 0x16dc0c0 (tp offset -16)
 * holds (leaf_00e9a310.cpp). */
extern __thread hkMemoryRouter *D_16dc0c0;

/* the base system's thread shutdown (src/libs/unknown/func_00009ad0.cpp) */
hkResult FUN_00009ad0(); /* derived name */

/* derived names: Object016be490 (leaf_00e98f30.cpp) seen through the fields
 * its slot 4 tears down: a heap block at +0x3e0, the two thread hooks at
 * +0x3e8 and +0x3f0 it hands to the object at 0x5989c08, three Havok
 * objects held by reference at +0x3f8..+0x408 and the job queue at +0x410.
 * A view of its own: the class's header brings the game's <new>
 * (tlg_game_array.h), whose placement new the Havok headers that declare
 * hkJobQueue define again (the wall of leaf_00eb2950.cpp). */
struct Object00e99a40 /* derived name */
{
    u8 unknown0[0x3e0];
    void *block3e0;                                     /* +0x3e0 */
    void (*threadStarted)(pthread_t thread, int value); /* +0x3e8 */
    void (*threadEnded)(pthread_t thread);              /* +0x3f0 */
    Referenced00eaaec0 *referenced3f8;                  /* +0x3f8 */
    Referenced00eaaec0 *referenced400;                  /* +0x400 */
    Referenced00eaaec0 *referenced408;                  /* +0x408 */
    hkJobQueue *jobQueue;                               /* +0x410 */
};

/* derived names: a view of Object016c8208 (tlg_game_object016c8208.h, the
 * registered "TaskManager", the object the pointer at 0x5989c08 holds) as
 * far as its two thread hooks at +0xf0 and +0xf8. This unit cannot include
 * the class: its header brings tlg_game_array.h and with it the game's
 * <new> (src/include/new: the global placement new, noexcept), and the
 * Havok headers this unit needs for hkJobQueue (tlg_lib_unknown.h, then
 * tlg_hk_reflect.h) define the same global placement new without the
 * exception specification: a redefinition (round 1640D's compile). The
 * view stays until one placement new serves both */
struct TaskManager00e99a40 { /* derived name */
    u8 unknown0[0xf0];
    void (*threadStarted)(pthread_t thread, int value); /* +0xf0 */
    void (*threadEnded)(pthread_t thread);              /* +0xf8 */
};

extern TaskManager00e99a40 *D_5989c08;

/* Object016b93f8's slot 4, which slot 4 of the class over it calls first
 * (not written) */
void FUN_00cd9230(Object00e99a40 *self); /* derived name */

/* derived name: slot 4 of the vtable at 0x16be490 (Object016be490): the
 * thread hooks handed over to the object at 0x5989c08 and cleared, the
 * base's slot 4, then the job queue destroyed and its block given back to
 * the thread's heap, the three referenced objects released (last first),
 * the base system's thread state taken down when the thread holds a
 * router, and the block at +0x3e0 released */
void FUN_00e99a40(Object00e99a40 *self) /* derived name */
{
    TaskManager00e99a40 *threads = D_5989c08;
    threads->threadStarted = self->threadStarted;
    threads->threadEnded = self->threadEnded;
    self->threadStarted = 0;
    self->threadEnded = 0;
    FUN_00cd9230(self);
    if (hkJobQueue *queue = self->jobQueue) {
        queue->~hkJobQueue();
        D_16dc070->temp58->blockFree(queue, 0x330);
        self->jobQueue = 0;
    }
    if (self->referenced408) {
        self->referenced408->removeReference();
        self->referenced408 = 0;
    }
    if (self->referenced400) {
        self->referenced400->removeReference();
        self->referenced400 = 0;
    }
    if (self->referenced3f8) {
        self->referenced3f8->removeReference();
        self->referenced3f8 = 0;
    }
    if (D_16dc0c0) {
        FUN_00009ad0();
        FUN_00017ab0();
        D_16dc0c0 = 0;
    }
    releaseBlock(self->block3e0);
    self->block3e0 = 0;
}
