/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cef280.h"
#include "tlg_game_task00ce9460.h"

void FUN_00ce4970(Task00ce9460<Target00ea8480> *task, unsigned begin,
                  unsigned end); /* derived name; leaf_00ce4970.cpp */

/* derived names: a job callback (its address taken by FUN_00cdde30, lea at
 * 0xce084d): runs FUN_00ce4970 on its task with the range at +0x20 and
 * +0x24, then raises the count of finished parts its pointer at +0x28 names
 * with one locked increment */
void FUN_00ce4c60(Task00ce9460<Target00ea8480> *task) /* derived name */
{
    FUN_00ce4970(task, task->begin, task->end);
    __sync_fetch_and_add(task->finished, 1);
}
