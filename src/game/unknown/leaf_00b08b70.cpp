/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_rotation.h"
#include "tlg_game_segment0135ead0.h"
#include "tlg_game_vector.h"

/* derived names: the character's capture collider kept from going through what is in its way: the
 * character's shape is sent from where the step leaves it to where the collider's own shape stands
 * (0xb08d57), and where it meets something the collider's node is moved back by the way left behind the
 * point met (0xb08e71 to 0xb08ef2) and the queue told of the collider's body (0xb08f03 to 0xb08fed) */
// NONMATCHING: 1231 bytes against 1231, 233 of 234 instructions in place (round 2788C, a mini): the
// fraction of the point met is read behind x's two lanes (0xb08e2d), here behind y's
void FUN_00b08b70(Object016ac7c8 *self, Pose0077bac0 *step) /* derived name */
{
    if (self->ColliderFlags & 0x200 || !self->unknown12b0)
        return;
    const Float4A &stepRotation = step->rotationd0.xyzw;
    const Float4A position = step->pointe0 + self->posDelta;
    Float4A rotation;
    FUN_013439c0(&rotation, &stepRotation, &self->rotDelta.xyzw);
    const Float4A offset(static_cast<PhysicsShape *>(self->unknownc28)->translation.data());
    Float4A turned;
    FUN_01343bb0(&turned, offset, rotation);
    const Float4A from = position + turned;
    Float4A colliderTurned;
    FUN_01343bb0(&colliderTurned, self->body12c0.get()->PhysicsShape.get()->translation,
                 self->entity12b8.get()->unknown140.xyzw);
    const Float4 to(self->entity12b8.get()->unknown120 + colliderTurned);
    detectUnturned(&self->colliderDetector, from, to,
                   self->bodyc00.get()->targetFilter & ~self->colliderFilterOff, 0, 0, 1);
    if (!self->colliderDetector.hasPoint())
        return;
    const Float4A met(self->colliderDetector.point());
    Object016b85e0 *entity = self->entity12b8.get();
    entity->setPosition(entity->unknown120 + (met - Float4A(to)));
    self->entity12b8.get()->FUN_00c59010();
    CommandQueue05938c40 *queue = D_5938c40->queue;
    Name name;
    name = self->body12c0.get()->name;
    queue->lock.lock();
    queue->push<Object016cb830>(name);
    queue->lock.unlock();
}
