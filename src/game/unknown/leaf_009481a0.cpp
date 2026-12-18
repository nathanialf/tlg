/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_a8.h"
#include "tlg_game_object016b9108.h"

/* derived names: the objects slots 8 and 9 of the vtables at 0x16b0d90 and
 * 0x16c79e0 hand over (leaf_0092ac30.cpp, leaf_0092ac50.cpp): objects of
 * the root class, the pointer taken as it is */
struct Object0092ac30 : public Object016b9108 { /* derived name */
};

struct Object0092ac50 : public Object016b9108 { /* derived name */
};

/* derived names: the node entered in the registry's ring with 1
 * (FUN_009481a0) or 0 (FUN_009483a0) beside it: the slot made before the
 * lock is taken (its reference raised at 0x9481d4), copied into the ring
 * under the lock (the ring's counts read afresh, volatile), and released
 * after it (0x94830b) */
void FUN_009481a0(Member057c9390_a8 *member, Object0092ac30 *object)
{
    const Slot016b0f48 slot = {AtomicRef0045c470<Object016b9108>(object), 1};
    member->ring.lock.lock();
    member->ring.push(slot);
    member->ring.lock.unlock();
}

void FUN_009483a0(Member057c9390_a8 *member, Object0092ac50 *object)
{
    const Slot016b0f48 slot = {AtomicRef0045c470<Object016b9108>(object), 0};
    member->ring.lock.lock();
    member->ring.push(slot);
    member->ring.lock.unlock();
}
