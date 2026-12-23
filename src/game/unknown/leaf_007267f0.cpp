/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_object00cf14d0.h"
#include "tlg_game_scopedlock059458a4.h"

/* derived names: the character's component of the type "CustomProxyExt"
 * (0x70407e: 0xade0 bytes): its four rigid bodies, each registered
 * "RigidBodyExt", which FUN_007189f0 and FUN_00719c40 take out of the
 * snooper (the RBSnoopExt component of its node) and put into it */
struct Owner007267f0 { /* derived name */
    u8 unknown0[0xc00];
    Ref00503fb0<RigidBodyExt> bodyc00; /* +0xc00: "RigidBodyExt" */
    u8 unknownc08[0x278];
    Ref00503fb0<RigidBodyExt> bodye80; /* +0xe80: "RigidBodyExt" */
    u8 unknowne88[0x438];
    Ref00503fb0<RigidBodyExt> body12c0; /* +0x12c0: "RigidBodyExt" */
    u8 unknown12c8[0x1d0];
    Ref00503fb0<RigidBodyExt> body1498; /* +0x1498: "RigidBodyExt" */
};

/* derived names: the owner's rigid body entered in the snooper's array
 * under its lock unless it is there (FUN_007267f0 the one at +0xe80,
 * FUN_00b00e00 the one at +0x1498, FUN_00b01ae0 the ones at +0xc00 and
 * +0x12c0, the lock given back between them), or taken out of it
 * (FUN_00726a70, FUN_00b01080). */
void FUN_007267f0(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->bodye80.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const AtomicRef0045c470<RigidBodyExt> held(body);
    if (!snooper->elements.contains(held))
        new (snooper->elements.append()) AtomicRef0045c470<RigidBodyExt>(body);
}

void FUN_00726a70(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->bodye80.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const int index = snooper->elements.indexOf(AtomicRef0045c470<RigidBodyExt>(body));
    if (index != -1)
        snooper->elements.removeAt(index);
}

void FUN_00b00e00(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->body1498.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const AtomicRef0045c470<RigidBodyExt> held(body);
    if (!snooper->elements.contains(held))
        new (snooper->elements.append()) AtomicRef0045c470<RigidBodyExt>(body);
}

void FUN_00b01080(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->body1498.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const int index = snooper->elements.indexOf(AtomicRef0045c470<RigidBodyExt>(body));
    if (index != -1)
        snooper->elements.removeAt(index);
}

void FUN_00b01ae0(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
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
