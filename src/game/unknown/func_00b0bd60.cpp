/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013e7030.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object00b0a9f0.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b0bd60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ab602[41];
extern const char D_15ab62b[15];

Name D_58312ac(D_15ab602, false);
Name D_58313e0(D_15ab62b, false);

/* derived names: FUN_00b09040 eases a level toward a target over a tenth of
 * a second. The target is the level of the object the step holds at +0x58,
 * or, where the character's markers have the name D_58312ac
 * (Object016ac7c8's markersByName, the table of 32 buckets at +0x1ed8), the
 * first such marker's "eventArg" read as a number (the empty name 0); a
 * target that moves by more than 1e-5 restarts the ease from the current
 * level. Called by FUN_00719c40 with the member at +0x508 of the character
 * and the step's record (0x71c0d9). */
void FUN_00b09040(Ease00b09040 *self, const Start00774760 *step)
{
    float target = step->unknown58->level;
    self->duration = target == 0.0f ? 0.0f : 0.1f;
    if (MarkerEntry00719c40 *entry = self->owner->markersByName.find(D_58312ac.index)) {
        const Name &text = entry->value->at(0)->eventArg;
        target = text.index ? (float)atof(text.string()) : 0.0f;
    }
    float elapsed = step->unknown4;
    float difference = self->target - target;
    if ((difference > 0.0f ? difference : -difference) > 1e-5f) {
        self->time = 0.0f;
        self->from = self->level;
        self->target = target;
    }
    self->time += elapsed;
    float t;
    if (self->duration != 0.0f) {
        t = self->time / self->duration;
        t = t < 0.0f ? 0.0f : (t < 1.0f ? t : 1.0f);
    } else
        t = 1.0f;
    self->level = self->from + (self->target - self->from) * t;
}

extern const Type00503fb0
    *D_5814678; /* derived name: the mover's type (tlg_game_mover0059d4e0.h) */

/* derived names: the object of the vtable at 0x16b4780: its angle, kept from step to step */
struct Object00b09d20 { /* derived name */
    u8 unknown0[0xc];
    float angle; /* +0xc */
};

/* derived name: a rotation made unit length, or none (VECTOR_W) when it is
 * shorter than the epsilon (as leaf_00764ff0.cpp's) */
static inline Float4A normalized(const Float4A &q) /* derived name */
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
    }
    return Float4A(VECTOR_W);
}

/* derived names: the rotation turned about x toward the mover's tilt, as
 * FUN_0059d4e0 does it at once: here five times a tilt outside the dead zone
 * (0.2 without limits) is added to the angle over the step, the angle held to
 * the limits' rate, its product with the step taken as the sine of the turn
 * (degrees), and a tenth of the angle lost each time. With bit 0x20 of the
 * owner's flags the node's rotation at +0x140 is multiplied by the turn and
 * the product not used (0xb09f55: [rbp - 0x70] is never read). Slot 4 of the
 * vtable at 0x16b4780, reached through it only. */
void FUN_00b09d20(Object00b09d20 *self, Reference00b0a9f0 *step) /* derived name */
{
    const Owner00b0a9f0 *owner = step->owner;
    const Limits0059d4e0 *limits = step->limits;
    const float elapsed = step->step;
    Object016b85e0 *node = owner->body;
    const Mover0059d4e0 *mover = static_cast<Mover0059d4e0 *>(node->component(D_5814678));
    if (!mover)
        return;
    const float deadZone = limits ? limits->deadZone : 0.2f;
    self->angle += (fabsf(mover->tilt) > deadZone ? mover->tilt * 5.0f : 0.0f) * elapsed;
    self->angle = fade013e7030::clamp(self->angle, -limits->turnRate, limits->turnRate);
    float sine = self->angle * elapsed;
    sine = sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f);
    const float angle = asinf(sine) * 57.295776f;
    const Float4Data &axis = VECTOR_X.data();
    Quaternion turn;
    turn.xyzw = normalized(Object00206a90(axis.x, axis.y, axis.z, angle).rotation);
    Quaternion nodeTurned;
    if (owner->flagsae8 & 0x20)
        FUN_013439c0(&nodeTurned.xyzw, &node->unknown140.xyzw, &turn.xyzw);
    rotateBy(step->rotation, turn.xyzw);
    self->angle *= 0.9f;
}

/* derived names: the rotation of the step turned about the upright toward the object's mark: the
 * mark is brought into the frame of the node's rotation and the step's one after the other, laid
 * flat (its y dropped) and made unit, nothing where it is shorter than the epsilon; the arc from z
 * to it, as an axis and an angle, is held to the owner's rate over the step (0xb0ab78 to 0xb0ab91)
 * and the step's rotation multiplied by it. With bit 0x20 of the owner's flags the node's rotation
 * is multiplied by the outcome and the product not used, as in FUN_00b09d20 (0xb0abe2). */
void FUN_00b0a9f0(Object00b0a9f0 *self, Reference00b0a9f0 *reference)
{
    const Owner00b0a9f0 *owner = reference->owner;
    const float elapsed = reference->step;
    const Float4A nodeRotation(owner->body->unknown140.xyzw.data());
    Float4A rotation;
    FUN_013439c0(&rotation, &nodeRotation, &reference->rotation);
    const Float4A forward(VECTOR_Z);
    Float4A direction;
    FUN_01343bb0(&direction, reinterpret_cast<const Float4A &>(self->offset),
                 Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Float4A flat(direction.x, 0.0f, direction.z, direction.w);
    const float square = flat.x * flat.x + flat.y * flat.y + flat.z * flat.z;
    const float scale = square - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
    Object00206a90 turn(
        Object0020d4b0(forward, Float4A(scale * flat.x, scale * flat.y, scale * flat.z, flat.w))
            .rotation.xyzw);
    Float4A axis;
    const float angle = FUN_0134bb20(turn.rotation, axis);
    const float limit = elapsed * owner->turnRate;
    const float held = fade013e7030::clamp(angle, -limit, limit);
    turn.set(axis.x, axis.y, axis.z, held);
    rotateBy(reference->rotation, turn.rotation);
    Float4A nodeTurned;
    if (owner->flagsae8 & 0x20)
        FUN_013439c0(&nodeTurned, &nodeRotation, &reference->rotation);
}
