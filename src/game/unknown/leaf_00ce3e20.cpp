/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task00ce9460.h"
#include "tlg_sce_kernel.h"

void FUN_00ce93e0(Task00ce9460<Element00ce9460> *task);   /* derived name; leaf_00ce93e0.cpp */
void FUN_00cdcdd0(void *value, Element00ce9460 *element); /* derived name; not traced */

/* derived name: each object of a range of the list with bit 1 of +0x16 set
 * handed to FUN_00cdcdd0 with the argument's value (the object eight places
 * on fetched ahead) */
static inline void passMarked(Argument00ce9460 *argument, List00ce9460<Element00ce9460> *list,
                              unsigned begin, unsigned end)
{
    unsigned ahead = begin + 8;
    for (unsigned i = begin; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(list->at(ahead)), _MM_HINT_NTA);
        Element00ce9460 *element = list->at(i);
        if (element->flags16 & 2)
            FUN_00cdcdd0(argument->value, element);
    }
}

/* derived name: a job running FUN_00ce93e0 on a range of the list */
static inline void startMarked(
    const JobDescriptor00d680b0 &descriptor, Argument00ce9460 *argument,
    List00ce9460<Element00ce9460> *list, unsigned begin, unsigned end,
    // volatile: the parts' threads raise the count while this one waits (FUN_00ce3e20 reads it into a register before each compare, 0xce4158, 0xce4168)
    volatile unsigned *finished)
{
    Job00d680b0 *job = FUN_00d680b0(descriptor);
    Object00ce9670 *task = new (job->space()) Object00ce9670(argument, list, begin, end, finished);
    job->attach(task);
    job->release();
}

/* derived name: every object of the list with bit 1 of +0x16 set handed to
 * FUN_00cdcdd0 with the argument's value: here when the list holds fewer than 20, else four fifths of it in
 * four jobs (FUN_00ce93e0) and the last fifth here, then a wait (a yield
 * between looks) until the four have counted themselves finished */
// NONMATCHING: 862 bytes for 878, 226 of 232 aligned, with leaf_00d6b750.cpp in the mini, where the link drops the
// unread -1 for FUN_00d6b750 four times: the short list's loop is
// the base's now (the ahead index declared before the counter, as FUN_00ce93e0: `mov ebx, 8; lea eax,
// [rbx-8]`); left FUN_00ce5af0's residual (leaf_00ce5af0.cpp): the release's -1 in ecx four times (the
// anti-dependency breaker's rename) and, single-unit only, the function's address as a GOT load.
void FUN_00ce3e20(Argument00ce9460 *argument,
                  List00ce9460<Element00ce9460> *list) /* derived name */
{
    volatile unsigned finished = 0; /* volatile: the parts' threads raise it while this one waits */
    const unsigned count = list->count;
    if (count < 20) {
        passMarked(argument, list, 0, count);
        return;
    }
    const unsigned part = count / 5;
    JobDescriptor00d680b0 descriptor(FUN_00ce93e0);
    startMarked(descriptor, argument, list, 0, part, &finished);
    startMarked(descriptor, argument, list, part, 2 * part, &finished);
    startMarked(descriptor, argument, list, 2 * part, 3 * part, &finished);
    startMarked(descriptor, argument, list, 3 * part, 4 * part, &finished);
    passMarked(argument, list, 4 * part, count);
    __sync_synchronize();
    while (finished < 4) {
        scePthreadYield();
        __sync_synchronize();
    }
}
