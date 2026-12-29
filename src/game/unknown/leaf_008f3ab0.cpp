/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_object016b0888.h"
#include "tlg_game_readlock.h"
#include "tlg_types.h"

/* derived name: the job's function (FUN_008f2900 hands its address to
 * FUN_00d680b0): the largest value of the object's grid, taken under the
 * grid's reader count, put in the task's float */
void FUN_008f3ab0(JobTask00d680b0 *task_) /* derived name */
{
    Object016b0888 *task = static_cast<Object016b0888 *>(task_);
    Object016b54b8 *object = task->object;
    ReadLock01331c10 *lock = &object->simulation->readers;
    FUN_01331c10(lock);
    const float *values = object->simulation->queue.heights;
    const float *end = values + object->unknown54 * object->unknown58;
    float *result = task->result;
    *result = *std::max_element(values, end);
    __sync_fetch_and_sub(&lock->count, 1);
}
