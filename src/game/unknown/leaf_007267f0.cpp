/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_scopedlock059458a4.h"

/* derived names: the character's component of the type "CustomProxyExt"
 * (0x70407e: 0xade0 bytes): its two rigid bodies, each registered
 * "RigidBodyExt", which FUN_007189f0 and FUN_00719c40 take out of the
 * snooper (the RBSnoopExt component of its node) and put into it */
struct Owner007267f0 { /* derived name */
    u8 unknown0[0xe80];
    Ref00503fb0<RigidBodyExt> bodye80; /* +0xe80: "RigidBodyExt" */
    u8 unknowne88[0x610];
    Ref00503fb0<RigidBodyExt> body1498; /* +0x1498: "RigidBodyExt" */
};

/* derived names: the owner's rigid body entered in the snooper's array
 * under its lock unless it is there (FUN_007267f0 the one at +0xe80,
 * FUN_00b00e00 the one at +0x1498), or taken out of it (FUN_00726a70,
 * FUN_00b01080). */
void FUN_007267f0(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->bodye80.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const AtomicRef0045c470<RigidBodyExt> held(body);
    if (!snooper->elements.contains(held))
        snooper->elements.pushObject(body);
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
        snooper->elements.pushObject(body);
}

void FUN_00b01080(Owner007267f0 *owner, Object00cf14d0 *snooper) /* derived name */
{
    RigidBodyExt *body = owner->body1498.get();
    ScopedLock059458a4 lock(snooper->elements.lock);
    const int index = snooper->elements.indexOf(AtomicRef0045c470<RigidBodyExt>(body));
    if (index != -1)
        snooper->elements.removeAt(index);
}
