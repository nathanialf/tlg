/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* derived name: the function of the job FUN_00d6c0a0 hands FUN_00d680b0
 * (stored at 0xd6c457; its task is not read): the calling thread's current
 * task (the registered "Task", its "taskFlags" at +0x84) runs its slot 5
 * unless bit 0 of its flags is set, or bit 3 is and the manager's bit 1,
 * or bit 4 is clear and the manager's bit 2 is set */
void FUN_00d6c040(void *task)
{
    Object016c81c0 *current = D_16dc0b8;
    const unsigned flags = current->flags84;
    if (flags & 1)
        return;
    if ((flags & 8) && (D_5989c08->getFlags() & 2))
        return;
    if (!(flags & 0x10) && (D_5989c08->getFlags() & 4))
        return;
    current->slot5();
}
