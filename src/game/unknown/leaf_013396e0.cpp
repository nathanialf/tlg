/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016ba058.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_view01336680.h"

/* slot 5 (FUN_01338b20): under the owner's lock, the delay slept when it
 * is set, then each animated component held for its turn and handed the
 * step time through slot 10 while its +0x30 is set; the time read before
 * the sleep (0x1338c17), the array's ends once (`lea r12, [r15+rax*8]`) */
// NONMATCHING: 116/168 in a mini with func_00503fb0.cpp, 657 bytes as the base. The base
// tests the held component for null again before its release (`test rbx, rbx; je` at
// 0x1338cff) after `cmp dword [rbx+0x30], 0` and the slot's call through it; the build's
// stage 1 folds that test: Jump Threading, LazyValueInfo taking the pointer non-null in the
// blocks that load through it (with the loop's reference a copy, Early CSE merges the two
// tests first). FUN_01338dc0 keeps the same test after the same field (0x1338ff8, 0x1339206);
// no function of the base was found that folds a held reference's release test this way.
// Then the lock's retry orders `xor eax, eax` before the lock's reload (0x1338bff).
void Object016c6580::slot5()
{
    Owner01336680 *owner = D_57c9390->viewOwner();
    owner->lock38.lock();
    const unsigned delay = owner->delay13c;
    const float time = owner->time24;
    if (delay != 0)
        sleepMicroseconds(delay * 1000);
    for (Anim01338b20 *component : owner->anims58) {
        Ref00503fb0<Anim01338b20> held(component);
        if (component->unknown30)
            component->slot10(time);
    }
    owner->lock38.unlock();
}

/* slot 5 (FUN_01339550): under the owner's lock, the step time read once
 * and handed through slot 12 to each sensor whose node has bit 0 of its
 * +0x24 set and that bit 2 of its flags does not hold back; the count read
 * again after each call */
void Object016c6658::slot5()
{
    Owner01336680 *owner = D_57c9390->viewOwner();
    owner->lock38.lock();
    const float time = owner->time24;
    for (unsigned i = 0; i < owner->sensors88.size(); ++i) {
        Sensor01339550 *sensor = owner->sensors88.at(i);
        Object016b85e0 *node = sensor->node;
        if (node && (node->unknown24 & 1) && !(sensor->flags48 & 4))
            sensor->slot12(time);
    }
    owner->lock38.unlock();
}

/* slot 5 (FUN_013396e0): while the owner's step time is not near zero,
 * under the owner's lock, each RagdollExt object that steps and is not held
 * back by bit 2 of its flags handed its node and the step time through
 * slot 11; the time read from the owner at each object (0x1339814), the
 * count again after each call */
void Object016c66a0::slot5()
{
    Owner01336680 *owner = D_57c9390->viewOwner();
    if (fabs(owner->time24) < 0.00001f)
        return;
    owner->lock38.lock();
    for (unsigned i = 0; i < owner->ragdollsa0.size(); ++i) {
        Object016ba058 *object = static_cast<Object016ba058 *>(owner->ragdollsa0.at(i));
        if (!(object->unknown44 & 4) && object->steps(owner->time24))
            object->FUN_00d15960(object->node, owner->time24);
    }
    owner->lock38.unlock();
}
