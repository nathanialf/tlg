/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_readlock.h"
#include "tlg_types.h"

/* derived names: the grid of floats the object at +0x108 of FUN_008f3ab0's
 * object holds, read under its reader count at +0x298; not traced past
 * them */
struct Grid008f3ab0 { /* derived name */
    u8 unknown0[0x268];
    float *values; /* +0x268 */
    u8 unknown270[0x28];
    ReadLock01331c10 readers; /* +0x298 */
};

/* derived names: the object whose grid it is: its width and height at
 * +0x54 and +0x58 */
struct Object008f3ab0 { /* derived name */
    u8 unknown0[0x54];
    unsigned width;  /* +0x54 */
    unsigned height; /* +0x58 */
    u8 unknown5c[0xac];
    Grid008f3ab0 *grid; /* +0x108 */
};

/* derived names: the task at +0x30 of FUN_00d680b0's job, as FUN_008f2900
 * fills it (the object at +0x40 of its own, the float at its +0xc4) */
struct Task008f3ab0 { /* derived name */
    u8 unknown0[0x10];
    Object008f3ab0 *object; /* +0x10 */
    float *result;          /* +0x18 */
};

/* derived name: the job's function (FUN_008f2900 hands its address to
 * FUN_00d680b0): the largest value of the object's grid, taken under the
 * grid's reader count */
void FUN_008f3ab0(Task008f3ab0 *task) /* derived name */
{
    Object008f3ab0 *object = task->object;
    ReadLock01331c10 *lock = &object->grid->readers;
    FUN_01331c10(lock);
    const float *values = object->grid->values;
    const float *end = values + object->width * object->height;
    float *result = task->result;
    *result = *std::max_element(values, end);
    __sync_fetch_and_sub(&lock->count, 1);
}
