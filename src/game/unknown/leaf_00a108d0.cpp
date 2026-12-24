/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived names: under the lock of the components registered as
 * "PostPhysicsPushExt" (tlg_game_object00b45590.h), every one (the count
 * read once) is asked its slot 11 and, where that returns nonzero, given
 * its slot 12 (`call [rax+0x58]`, `call [rax+0x60]`, the element read again
 * for the second). The game's start sets it as the queue's callback
 * (0x1d6d79), which is handed an event; it reads none of it. */
void FUN_00a108d0(Pass00ce9460 *) /* derived name */
{
    Object00b45590 *list = D_57c9390->physics()->held38.get();
    list->pushers.lock.lock();
    const unsigned count = list->pushers.size();
    for (unsigned i = 0; i < count; ++i) {
        if (list->pushers.at(i)->slot11())
            list->pushers.at(i)->slot12();
    }
    list->pushers.lock.unlock();
}
