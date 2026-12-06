/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task00ce9460.h"

void FUN_00cdd100(void *value, Element00ce9460 *element); /* derived name; not traced */

/* derived name: the task's range of the list (the object eight places on
 * fetched ahead, `prefetchnta`), each object whose bit 1 of +0x16 is set
 * and that has bit 0 or 1 of +0x20 handed to FUN_00cdd100 with the
 * argument's value, then the task counted
 * finished (`lock inc`) */
// NONMATCHING: 22/43: FUN_00ce93e0's residual (leaf_00ce93e0.cpp): the exit compares the counter, not the
// ahead index kept in r12 across the call as the base does
void FUN_00ce4c90(Task00ce9460 *task)
{
    const unsigned end = task->end;
    for (unsigned i = task->begin, ahead = i + 8; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(task->list->at(ahead)), _MM_HINT_NTA);
        Element00ce9460 *element = task->list->at(i);
        if ((element->flags16 & 2) && (element->flags20 & 3))
            FUN_00cdd100(task->argument->value, element);
    }
    __sync_fetch_and_add(task->finished, 1);
}
