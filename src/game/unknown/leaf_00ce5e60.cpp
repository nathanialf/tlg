/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task00ce9460.h"
#include "tlg_sce_kernel.h"

void FUN_00ce94d0(Task00ce9460<Element00ce9460> *task); /* derived name; leaf_00ce94d0.cpp */

/* derived name: slot7 of each object of a range of the list, given the
 * address of the argument's four ints (the object eight places on fetched ahead) */
static inline void passSlot7(Argument00ce9460 *argument, List00ce9460<Element00ce9460> *list,
                             unsigned begin, unsigned end)
{
    for (unsigned i = begin, ahead = i + 8; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(list->at(ahead)), _MM_HINT_NTA);
        list->at(i)->slot7(&argument->pass);
    }
}

/* derived name: a job running FUN_00ce94d0 on a range of the list */
static inline void startSlot7(
    const JobDescriptor00d680b0 &descriptor, Argument00ce9460 *argument,
    List00ce9460<Element00ce9460> *list, unsigned begin, unsigned end,
    // volatile: the parts' threads raise the count while this one waits (FUN_00ce5e60 reads it into a register before each compare, 0xce6193, 0xce61a8)
    volatile unsigned *finished)
{
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object00ce9570 *task = new (job->space()) Object00ce9570(argument, list, begin, end, finished);
    job->attach(task);
    job->release();
}

/* derived name: slot7 of every object of the list given the argument's
 * the four ints: here when the list holds fewer than 20, else four fifths of it in
 * four jobs (FUN_00ce94d0) and the last fifth here, then a wait (a yield
 * between looks) until the four have counted themselves finished */
// NONMATCHING: 862 bytes for 878, 226 of 232 aligned, with leaf_00d6b750.cpp in the mini, where the link drops the
// unread -1 for FUN_00d6b750 four times (single-unit the function's address is a GOT load hoisted to the block's
// top; leaf_00ce5af0.cpp's mini form): the ids' loads are the base's since round 1674E (volatile, tlg_game_job00d680b0.h); left, four times, the release's -1: the base keeps ecx, this build's post-RA critical anti-dependency breaker (CriticalAntiDepBreaker, the mov's anti edge on the store of rcx is the critical step) renames it to edx
void FUN_00ce5e60(Argument00ce9460 *argument,
                  List00ce9460<Element00ce9460> *list) /* derived name */
{
    volatile unsigned finished = 0; /* volatile: the parts' threads raise it while this one waits */
    const unsigned count = list->count;
    if (count < 20) {
        passSlot7(argument, list, 0, count);
        return;
    }
    const unsigned part = count / 5;
    JobDescriptor00d680b0 descriptor(FUN_00ce94d0);
    startSlot7(descriptor, argument, list, 0, part, &finished);
    startSlot7(descriptor, argument, list, part, 2 * part, &finished);
    startSlot7(descriptor, argument, list, 2 * part, 3 * part, &finished);
    startSlot7(descriptor, argument, list, 3 * part, 4 * part, &finished);
    passSlot7(argument, list, 4 * part, count);
    __sync_synchronize();
    while (finished < 4) {
        scePthreadYield();
        __sync_synchronize();
    }
}
