/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task016b7c58.h"

/* derived name: the function of FUN_013a3900's jobs (its address taken at
 * 0x13a4940): the object's slot 9 with the time when its int at +0x30 is
 * set, else its slot 11 */
void FUN_00bedaa0(Object016b7c58 *task) /* derived name */
{
    Object013a3900 *object = task->object;
    if (object->unknown30 != 0) {
        object->slot9(task->time);
    } else {
        object->slot11();
    }
}
