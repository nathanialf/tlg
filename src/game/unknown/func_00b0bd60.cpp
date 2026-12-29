/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_heading.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object00b0a9f0.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_unitdirection.h"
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
 * (CustomProxyExt's markersByName, the table of 32 buckets at +0x1ed8), the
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

/* derived name: what is up for a rotation, its y axis, the rotation read where its squares are made: z
 * and w take xmm5 and xmm7 at 0xb0a533 and 0xb0a53b, as in FUN_00755ac0 (0x755b80, 0x755b88), where
 * upOf()'s copy (tlg_game_rotationaxis.h) has them behind x and y */
static inline Float4A upAxisOf(const Float4A &turn) /* derived name */
{
    const float inverse =
        1.0f / (turn.x * turn.x + turn.y * turn.y + turn.z * turn.z + turn.w * turn.w);
    return Float4A(2.0f * (turn.x * turn.y - turn.z * turn.w) * inverse,
                   (turn.y * turn.y - turn.x * turn.x - turn.z * turn.z + turn.w * turn.w) *
                       inverse,
                   2.0f * (turn.y * turn.z + turn.x * turn.w) * inverse, 1.0f);
}

/* derived names: the object that turns a character on a slope */
struct Object00b09fe0 { /* derived name */
    u8 unknown0[0xc];
    int facesDown; /* +0xc: down the slope, else up it */
};

/* derived names: the step's rotation set toward the slope the owner stands on, up it or down it by
 * the object's flag. The normal is FUN_00b0a4f0's; nothing is turned on the flat. The way up the
 * slope is brought into the frame of the node's rotation, laid flat (its y dropped) and made unit;
 * the arc from z to it, as an axis and an angle, is held to the owner's rate over the step. With
 * bit 0x20 of the owner's flags the node's rotation, the direction and z are turned by the outcome
 * and the products not used, as in FUN_00b09d20 (0xb0a404 to 0xb0a45b). */
// NONMATCHING: 1184 bytes against 1186, 191 of 244 instructions in place (round 2824C, a mini)
void FUN_00b09fe0(Object00b09fe0 *self, Reference00b0a9f0 *reference) /* derived name */
{
    const Owner00b0a9f0 *owner = reference->owner;
    const Limits0059d4e0 *limits = reference->limits;
    const float elapsed = reference->step;
    Float4A normal;
    if (limits->slideByRotation)
        normal = upAxisOf(owner->rotation14e0);
    else if (owner->hasNormal)
        normal = owner->normal;
    else
        return;
    const Float4A &up = VECTOR_Y.floats();
    const float along = normal.x * up.x + normal.y * up.y + normal.z * up.z;
    const float cosine = along > 0.0f ? along : -along;
    if (cosine < 0.0f || cosine >= 0.99999f)
        return;
    const Float4A nodeRotation(owner->body->unknown140.xyzw.data());
    const Float4A across =
        unitDirection(Float4A(up.y * normal.z - up.z * normal.y, up.z * normal.x - up.x * normal.z,
                              up.x * normal.y - up.y * normal.x, 0.0f));
    const Float4A slope(across.z * normal.y - across.y * normal.z,
                        across.x * normal.z - across.z * normal.x,
                        across.y * normal.x - across.x * normal.y, 0.0f);
    Float4A local;
    FUN_01343bb0(&local, slope,
                 Float4A(-nodeRotation.x, -nodeRotation.y, -nodeRotation.z, nodeRotation.w));
    const Float4A forward(VECTOR_Z);
    const Float4A flat(local.x, 0.0f, local.z, 1.0f);
    const float square = flat.x * flat.x + flat.y * flat.y + flat.z * flat.z;
    const float beyond = square - VECTOR_EPSILON_SQ_VALUE; /* once, for both ways (0xb0a276) */
    Float4A direction;
    if (self->facesDown) {
        const float scale = beyond > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
        direction = Float4A(-(scale * flat.x), -(scale * flat.y), -(scale * flat.z), flat.w);
    } else {
        const float scale = beyond > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
        direction = Float4A(scale * flat.x, scale * flat.y, scale * flat.z, flat.w);
    }
    Object00206a90 turn(Object0020d4b0(forward, direction).rotation.xyzw);
    Float4A axis;
    const float angle = FUN_0134bb20(turn.rotation, axis);
    const float limit = elapsed * owner->turnRate;
    const float held = fade013e7030::clamp(angle, -limit, limit);
    turn.set(axis.x, axis.y, axis.z, held);
    reference->rotation = turn.rotation;
    if (owner->flagsae8 & 0x20) {
        Float4A nodeTurned;
        FUN_013439c0(&nodeTurned, &nodeRotation, &reference->rotation);
        Float4A directionTurned;
        FUN_01343bb0(&directionTurned, direction, nodeRotation);
        Float4A forwardTurned;
        FUN_01343bb0(&forwardTurned, Float4A(VECTOR_Z), nodeTurned);
    }
}

/* derived names: the object that slows a character down a slope: the part of the speed kept a
 * step where the limits name none, and the speed kept from step to step */
struct Object00b0a4f0 { /* derived name */
    u8 unknown0[0xc];
    float keep;  /* +0xc */
    float speed; /* +0x10 */
};

/* derived names: the step's place moved down the slope the owner stands on. The slope's normal is
 * the up of the owner's rotation at +0x14e0 where the limits ask for it, else the normal at
 * +0x2110 where one is set; nothing is moved on the flat or under an overhang. The speed is the
 * owner's own, or the limits' where that is negative, by the slope's steepness; where the limits
 * ask for it, a sensor's float at +0x1b4 no greater than the limits' at +0x48 has the last step's
 * speed slowed in its place. */
void FUN_00b0a4f0(Object00b0a4f0 *self, Reference00b0a9f0 *reference) /* derived name */
{
    const Owner00b0a9f0 *owner = reference->owner;
    const Limits0059d4e0 *limits = reference->limits;
    const float elapsed = reference->step;
    Float4A normal;
    if (limits->slideByRotation)
        normal = upAxisOf(owner->rotation14e0);
    else if (owner->hasNormal)
        normal = owner->normal;
    else
        return;
    const Float4A &up = VECTOR_Y.floats();
    const float cosine = normal.x * up.x + normal.y * up.y + normal.z * up.z;
    if (cosine < 0.0f || cosine >= 0.99999f)
        return;
    const float steepness = fade013e7030::clamp(1.0f - cosine, 0.0f, 1.0f);
    const float limitsSpeed = limits ? limits->unknown74 : 0.0f;
    float speed = (owner->slideSpeed < 0.0f ? limitsSpeed : owner->slideSpeed) * steepness;
    if (limits->slideSlows) {
        const Mover0059d4e0 *mover =
            static_cast<Mover0059d4e0 *>(owner->body->component(D_5814678));
        if (mover) {
            if (mover->unknown1b4 <= limits->unknown48) {
                float keep = limits->slideKeep;
                if (keep < 0.0f)
                    keep = self->keep;
                speed = keep * self->speed;
                self->speed = speed;
            } else {
                self->speed = speed;
            }
        }
    }
    const Float4A across(up.y * normal.z - up.z * normal.y, up.z * normal.x - up.x * normal.z,
                         up.x * normal.y - up.y * normal.x, 0.0f);
    const float square = across.x * across.x + across.y * across.y + across.z * across.z;
    const float scale = square - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
    const Float4A axis(scale * across.x, scale * across.y, scale * across.z, 0.0f);
    const Float4A slope(axis.z * normal.y - axis.y * normal.z,
                        axis.x * normal.z - axis.z * normal.x,
                        axis.y * normal.x - axis.x * normal.y, 0.0f);
    const Float4A down(-slope.x, -slope.y, -slope.z, 0.0f);
    const float distance = speed * elapsed;
    reference->position = reference->position +
                          Float4A(down.x * distance, down.y * distance, down.z * distance, 0.0f);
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

/* derived name: two vectors' product lane by lane, the first's w kept; the same product stands in line in
 * FUN_00e7e8d0 (leaf_00e7e8d0.cpp, the script's product of two vectors) */
static inline Float4A operator*(const Float4A &a, const Float4A &b)
{
    return Float4A(a.x * b.x, a.y * b.y, a.z * b.z, a.w);
}

/* derived name: a vector's x, y and z raised by another's in place, w not written (0xb0bb4b to
 * 0xb0bb78), as leaf_0021d210.cpp's and func_01061fe0.cpp's; the right operand by value, as
 * tlg_game_float4a_sums.h's sum takes it: the left one stands first in the addition */
static inline Float4A &operator+=(Float4A &sum, Float4A by)
{
    const float x = sum.x + by.x;
    const float y = sum.y + by.y;
    const float z = sum.z + by.z;
    sum.x = x;
    sum.y = y;
    sum.z = z;
    return sum;
}

/* derived names: the object that carries what pushes a character: how fast the place kept follows
 * the sensor's, and that place */
struct Object00b0b6c0 { /* derived name */
    u8 unknown0[0x10];
    float fastest; /* +0x10: a step, where the two are a unit from nothing or more */
    float slowest; /* +0x14 */
    u8 unknown18[0x8];
    Float4A velocity; /* +0x20 */
};

/* derived names: the sensor's velocity followed by the object's: it is brought into the frame of
 * the node's rotation and the step's, and the object's is moved toward it by a step that grows with
 * the lengths of the two, never past it. The outcome, by the limits' four floats and the step's
 * time, is turned back and added to the step's place. Where the sensor's float at +0x1b4 is no
 * greater than the limits' (0.2 without limits) the velocity kept is none (VECTOR_W). */
// NONMATCHING: 1254 bytes against 1254, 207 of 268 instructions in place (round 2824C, a mini)
void FUN_00b0b6c0(Object00b0b6c0 *self, Reference00b0a9f0 *reference) /* derived name */
{
    Object016b85e0 *node = reference->owner->body;
    const float elapsed = reference->step;
    const Limits0059d4e0 *limits = reference->limits;
    const SensorState007aa900 *sensor = static_cast<Mover0059d4e0 *>(node->component(D_5814678));
    if (!sensor)
        return;
    const float least = limits ? limits->unknown48 : 0.2f;
    if (least >= sensor->unknown1b4) {
        self->velocity = Float4A(VECTOR_W);
        return;
    }
    const Float4A nodeRotation(node->unknown140.xyzw.data());
    Float4A rotation;
    FUN_013439c0(&rotation, &nodeRotation, &reference->rotation);
    Float4A local;
    FUN_01343bb0(&local, sensor->velocity,
                 Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Float4A kept = self->velocity;
    const Float4A difference = local - kept;
    const float square =
        difference.x * difference.x + difference.y * difference.y + difference.z * difference.z;
    const Float4A direction = normalized<Float4A>(difference);
    Float4A next = local;
    if (sqrtf(square) >= 1e-5f) {
        const float lengths = sqrtf(kept.x * kept.x + kept.y * kept.y + kept.z * kept.z) +
                              sqrtf(local.x * local.x + local.y * local.y + local.z * local.z);
        const float rate =
            (self->fastest - self->slowest) * (lengths < 1.0f ? lengths : 1.0f) + self->slowest;
        const Float4A move = direction * rate;
        if (!(dotProductXYZ(move, move) > square))
            next = kept + move;
    }
    self->velocity = next;
    const Float4A scale = limits ? limits->pushScale * elapsed : Float4A(1.0f, 1.0f, 1.0f, 1.0f);
    const Float4A moved = scale * next;
    Float4A push;
    FUN_01343bb0(&push, moved, rotation);
    reference->position += push;
}
