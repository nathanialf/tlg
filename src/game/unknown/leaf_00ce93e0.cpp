/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task00ce9460.h"

void FUN_00cdcdd0(void *value, Element00ce9460 *element); /* derived name; not traced */

/* derived name: the task's range of the list (the object eight places on
 * fetched ahead, `prefetchnta`), each object whose bit 1 of +0x16 is set
 * handed to FUN_00cdcdd0 with the argument's value, then the task counted
 * finished (`lock inc`) */
// NONMATCHING: 20/41: the loop's exit compares the counter itself (`inc ebx; cmp r15d, ebx`) where the
// base, as FUN_00ce61d0 (cookbook 7050), keeps the ahead index in r12 across the call and tests through it
// (`add r12d, -7; cmp r12d, r15d`); with the call behind the bit's test the two counters fold here (one
// counter gives the same)
void FUN_00ce93e0(Task00ce9460 *task)
{
    const unsigned end = task->end;
    for (unsigned i = task->begin, ahead = i + 8; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(task->list->at(ahead)), _MM_HINT_NTA);
        Element00ce9460 *element = task->list->at(i);
        if (element->flags16 & 2)
            FUN_00cdcdd0(task->argument->value, element);
    }
    __sync_fetch_and_add(task->finished, 1);
}
