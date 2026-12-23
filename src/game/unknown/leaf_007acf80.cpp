/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object007ac460.h"
#include "tlg_game_object016c7880.h"
#include "tlg_game_object016d2178.h"

extern const Type00503fb0 *D_5814e08; /* derived name: the character's type, CustomProxyExt */

struct Step007755e0;                                                             /* derived name */
void FUN_007755e0(Step007755e0 *self, Slider0059d4e0 *character, float elapsed); /* derived name */

/* derived names: a character's step as FUN_007755e0 sets it up, 0x130 bytes
 * (its last store is at +0x120; the caller's frame ends there), the first
 * part of what the action objects' slots are handed (Pose0077bac0): the
 * rotation and the point the character stands at */
struct Step007755e0 { /* derived name */

    Step007755e0(Slider0059d4e0 *character, float elapsed)
    {
        FUN_007755e0(this, character, elapsed);
    }

    u8 unknown0[0xd0];
    Quaternion rotation; /* +0xd0 */
    Float4A point;       /* +0xe0 */
    u8 unknownf0[0x40];
};

/* RagdollConstraintController's step before the physics (slot 10): with a
 * ragdoll in use and the character's CustomProxyExt found, the place the
 * character will have after its step (the rotation turned by rotDelta, the
 * point moved by posDelta) handed to each constraint: a started one steps
 * (slot 6); one still waiting has the time added and starts (slot 5) once
 * its delay is over, with the parent of the character's node or, while the
 * proxy's +0x14d8 is set, of the node at +0x1508. The last constraint of
 * the highest priority is found and not used (0x7ad1f0 to 0x7ad20b: rbx is
 * read by the search alone). */
void Object007ac460::FUN_00d15950(Object016b85e0 *ragdoll, float elapsed)
{
    if (!static_cast<Object016d2178 *>(ragdoll)->active || !character)
        return;
    Object016b8c98 *node = character;
    Slider0059d4e0 *proxy = static_cast<Slider0059d4e0 *>(node->component(D_5814e08));
    if (!proxy)
        return;
    const Step007755e0 step(proxy, elapsed);
    Object016b85e0 *parent = proxy->unknown14d8 ? proxy->node1508->parent : node->parent;
    if (!RagdollNodeConstraint.size())
        return;
    const Float4A point(step.point);
    const Quaternion before(step.rotation.xyzw);
    const Float4A offset(proxy->posDelta);
    const Float4A position = point + Vector0077bac0(offset);
    const Quaternion rotation = product(before, proxy->rotDelta);
    const class RagdollNodeConstraint *highest = 0;
    for (unsigned i = 0; i < RagdollNodeConstraint.size(); ++i) {
        class RagdollNodeConstraint *constraint =
            static_cast<class RagdollNodeConstraint *>(RagdollNodeConstraint.at(i).get());
        if (constraint->isActive) {
            constraint->slot6(rotation, position, elapsed);
        } else {
            constraint->elapsedTime += elapsed;
            if (constraint->elapsedTime >= constraint->parameter.get()->DelayActiveTime)
                constraint->slot5(node, parent, rotation, position, offset, elapsed);
        }
        if (!highest || constraint->parameter.get()->Priority >= highest->parameter.get()->Priority)
            highest = constraint;
    }
}
