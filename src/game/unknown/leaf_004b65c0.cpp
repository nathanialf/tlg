/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object004b63a0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: whether the target takes its component and is hidden by it
 * (SoldierTargetInfo::shown() asks the same, 0x459100 to 0x45911b): every failure before
 * the two flags leaves through one block (0x4b674e) */
static inline bool isHidden(const SoldierTarget *target) /* derived name */
{
    if (const GameObjectExt *component = target->slot5() ? target->component.get() : 0)
        return target->hidden || (component->flags5c & 1);
    return false;
}

/* derived name: the first half of the check (FUN_004b63e0): the rigid body
 * kept at +0x70 when it is live and the target's (the target read once,
 * before the body's tests), else the usable target's own found and kept
 * (false for none); true when that body's int at +0xac is 1 and the target
 * has moved, since slot 9 kept its position at +0x60, less than 1/120, or
 * 1/300 while its component is hidden (by its own flag, or bit 0 of the
 * component's "Flags") */
bool FUN_004b65c0(SoldierTargetItem *self)
{
    RigidBodyExt *body = static_cast<RigidBodyExt *>(self->held70.get());
    Object016b85e0 *target = self->entity.get();
    if (!body || !body->unknown30 || body->node != target) {
        if (!target || !(target->unknown24 & 1))
            return false;
        body = static_cast<RigidBodyExt *>(target->component(D_5946a58));
        if (!body)
            return false;
        self->held70.set(body);
    }
    if (body->unknownac != 1)
        return false;
    const float limit = isHidden(self) ? 1.0f / 300.0f : 1.0f / 120.0f;
    const float dx = self->position.x - self->unknown60.x;
    const float dy = self->position.y - self->unknown60.y;
    const float dz = self->position.z - self->unknown60.z;
    return dx * dx + dy * dy + dz * dz < limit * limit;
}
