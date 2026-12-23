/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_task016d1d58.h"

/* derived name: the function of the jobs FUN_00ce1d20 makes (its address
 * taken at 0xce1ded): slot 13 of the task's entry with the task's time, as a
 * tail call, when the entry's word at +0xdc is still 0 */
void FUN_013b0c40(Object016d1d58 *task) /* derived name */
{
    Entry05938c40 *entry = task->entry;
    if (entry->unknowndc == 0) {
        entry->slot13(task->time);
    }
}
