/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00be8900: the base keeps the kind's offset (`lea r15, [rax+rax*2]`) and addresses the list through it, spilling the count's address across the growth; the build keeps the list's two addresses (441 bytes against 484). */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_owner0052c710.h"

int FUN_0139e960(const void *first, const void *second); /* derived name */

/* derived name: the task added to the list `kind` unless it is there
 * already (a counted reference held for the call; the count read once,
 * `test rbx, rbx` before the search, as push() reads it), then the list sorted
 * by the tasks' delay (FUN_0139e960) when it holds two or more */
void FUN_00be8900(Owner0052c710 *owner, void *task, unsigned kind) /* derived name */
{
    Array05943280<Ref00503fb0<Task00be8900>> &list = owner->lists[kind];
    Ref00503fb0<Task00be8900> reference(static_cast<Task00be8900 *>(task));
    if (!list.contains(reference))
        list.push(reference);
    if (list.size() >= 2)
        qsort(list.begin(), list.size(), sizeof(Ref00503fb0<Task00be8900>), FUN_0139e960);
}
