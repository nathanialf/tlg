/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task00ce9460.h"

/* derived name: the task's range of the list (the object eight places on
 * fetched ahead, `prefetchnta`), each object's slot6 given the
 * argument's value, then the task counted finished (`lock inc`) */
void FUN_00ce9460(Task00ce9460<Element00ce9460> *task)
{
    const unsigned end = task->end;
    unsigned ahead = task->begin + 8;
    for (unsigned i = task->begin; i < end; ++i, ++ahead) {
        if (ahead < end)
            _mm_prefetch(reinterpret_cast<const char *>(task->list->at(ahead)), _MM_HINT_NTA);
        Element00ce9460 *element = task->list->at(i);
        void *value = task->argument->value;
        element->slot6(value);
    }
    __sync_fetch_and_add(task->finished, 1);
}
