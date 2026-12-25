/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb3c90.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ba7f8.h"

/* derived names: an emitter that has ended put on the list the script function
 * "Sound_GetEndEmitters" hands out in pairs (FUN_00a45680), the emitter's name
 * and then its parent's, unless the emitter is on it; the emitter is then told
 * (its slot 15, empty in both classes traced). The parent is the object
 * parent_orgName names, where this thread may use it, else the emitter's node;
 * with neither, the name handed in. The thread's flag is read by
 * threadMayUse(), as usableNamed() has it (`movzx; and 1; cmp 1` in a block of
 * its own, 0xeb67bc to 0xeb67d7, as at 0x618b26 in FUN_00618b00). The usable
 * object and the node's own test enter one block, which takes the name
 * (0xeb67e9): one condition with the node as its second half, INFERRED from
 * those blocks. The usable object is taken as the node's class, as
 * FUN_00455180 takes its owner: INFERRED from the branch at 0xeb67d7, whose
 * compare with 1 has the usable path in a block of its own. Called four times
 * by FUN_00eb6be0 (0xeb6c5f with the name "standalone", the others with the
 * emitter's slot 11's), which FUN_00ebbba0 runs over the emitters' list. */
void Object00eb3c90::FUN_00eb6660(Object016ba7f8 *emitter, const Name &parent)
{
    names110.lock.lock();
    if (names110.indexOf(emitter->name) < 0) {
        names110.add(emitter->name);
        const Name *name = &parent;
        Object016b85e0 *owner = static_cast<Object016b85e0 *>(usableNamed(emitter->parent_orgName));
        if (owner || (owner = emitter->node))
            name = &owner->name;
        names110.add(*name);
    }
    names110.lock.unlock();
    emitter->slot15();
}
