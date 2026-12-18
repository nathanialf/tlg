/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task00ce9460.h"
#include "tlg_sce_kernel.h"

void FUN_00ce9460(Task00ce9460<Element00ce9460> *task); /* derived name; leaf_00ce9460.cpp */

/* derived name: slot6 of each object of a range of the list, given the
 * argument's value (the object eight places on fetched ahead) */
static inline void passSlot6(Argument00ce9460 *argument, List00ce9460<Element00ce9460> *list,
                             unsigned begin, unsigned end)
{
    for (unsigned i = begin, ahead = i + 8; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(list->at(ahead)), _MM_HINT_NTA);
        list->at(i)->slot6(argument->value);
    }
}

/* derived name: a job running FUN_00ce9460 on a range of the list */
static inline void startSlot6(
    const JobDescriptor00d680b0 &descriptor, Argument00ce9460 *argument,
    List00ce9460<Element00ce9460> *list, unsigned begin, unsigned end,
    // volatile: the parts' threads raise the count while this one waits (FUN_00ce5af0 reads it into a register before each compare, 0xce5e23, 0xce5e38)
    volatile unsigned *finished)
{
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object00ce9590 *task = new (job->space()) Object00ce9590(argument, list, begin, end, finished);
    job->attach(task);
    job->release();
}

/* derived name: slot6 of every object of the list given the argument's
 * value: here when the list holds fewer than 20, else four fifths of it in
 * four jobs (FUN_00ce9460) and the last fifth here, then a wait (a yield
 * between looks) until the four have counted themselves finished */
// NONMATCHING: 211/234 single-unit (same size; single-unit the function's address is a GOT load hoisted to the
// block's top, formed as the base's in a mini with leaf_00ce9460.cpp and leaf_00ce9590.cpp). the ids' loads are the base's since round 1674E (volatile, tlg_game_job00d680b0.h); left, four times, the release's -1: the base keeps ecx, this build's post-RA critical anti-dependency breaker (CriticalAntiDepBreaker, the mov's anti edge on the store of rcx is the critical step) renames it to edx; and in the
// third the GOT reload of r15 is placed before the store where the base has it after the -1
void FUN_00ce5af0(Argument00ce9460 *argument,
                  List00ce9460<Element00ce9460> *list) /* derived name */
{
    volatile unsigned finished = 0; /* volatile: the parts' threads raise it while this one waits */
    const unsigned count = list->count;
    if (count < 20) {
        passSlot6(argument, list, 0, count);
        return;
    }
    const unsigned part = count / 5;
    JobDescriptor00d680b0 descriptor(FUN_00ce9460, 0);
    startSlot6(descriptor, argument, list, 0, part, &finished);
    startSlot6(descriptor, argument, list, part, 2 * part, &finished);
    startSlot6(descriptor, argument, list, 2 * part, 3 * part, &finished);
    startSlot6(descriptor, argument, list, 3 * part, 4 * part, &finished);
    passSlot6(argument, list, 4 * part, count);
    __sync_synchronize();
    while (finished < 4) {
        scePthreadYield();
        __sync_synchronize();
    }
}
