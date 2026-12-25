/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_scopedlock059458a4.h"

/* derived names: the four rigid bodies of the character's "CustomProxyExt"
 * (tlg_game_object016ac7c8.h), each registered "RigidBodyExt", which FUN_007189f0 and
 * FUN_00719c40 take out of the snooper (the RBSnoopExt component of its node) and put into
 * it: the owner's rigid body entered in the snooper's array
 * under its lock unless it is there (FUN_007267f0 the one at +0xe80,
 * FUN_00b00e00 the one at +0x1498, FUN_00b01ae0 the ones at +0xc00 and
 * +0x12c0, the lock given back between them), or taken out of it
 * (FUN_00726a70, FUN_00b01080). */
void FUN_007267f0(Object016ac7c8 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->bodye80.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const AtomicRef0045c470<RigidBodyExt> held(body);
    if (!snooper->elements.contains(held))
        new (snooper->elements.append()) AtomicRef0045c470<RigidBodyExt>(body);
}

void FUN_00726a70(Object016ac7c8 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->bodye80.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const int index = snooper->elements.indexOf(AtomicRef0045c470<RigidBodyExt>(body));
    if (index != -1)
        snooper->elements.removeAt(index);
}

void FUN_00b00e00(Object016ac7c8 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->body1498.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const AtomicRef0045c470<RigidBodyExt> held(body);
    if (!snooper->elements.contains(held))
        new (snooper->elements.append()) AtomicRef0045c470<RigidBodyExt>(body);
}

void FUN_00b01080(Object016ac7c8 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->body1498.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const int index = snooper->elements.indexOf(AtomicRef0045c470<RigidBodyExt>(body));
    if (index != -1)
        snooper->elements.removeAt(index);
}

void FUN_00b01ae0(Object016ac7c8 *owner, Object00cf14d0 *snooper) /* derived name */
{
    {
        RigidBodyExt *body = owner->bodyc00.get();
        ScopedLock059458a4 lock(snooper->elements.lock);
        const AtomicRef0045c470<RigidBodyExt> held(body);
        if (!snooper->elements.contains(held))
            new (snooper->elements.append()) AtomicRef0045c470<RigidBodyExt>(body);
    }
    {
        RigidBodyExt *body = owner->body12c0.get();
        ScopedLock059458a4 lock(snooper->elements.lock);
        const AtomicRef0045c470<RigidBodyExt> held(body);
        if (!snooper->elements.contains(held))
            new (snooper->elements.append()) AtomicRef0045c470<RigidBodyExt>(body);
    }
}
