/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_libc.h"

extern const Type00503fb0 *D_5814678;
extern const Type00503fb0 *D_5814e08;

static const float EPSILON = 1e-5f; /* derived name */

static inline Float4A conjugate(const Float4A &q) /* derived name */
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

/* derived name: a rotation made unit length, or none (0, 0, 0, 1) when it is
 * shorter than the epsilon (as leaf_00764ff0.cpp's) */
static inline Float4A normalized(const Float4A &q) /* derived name */
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared > EPSILON * EPSILON) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
    }
    return Float4A(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived names: the body turned about x toward the mover's tilt: a tilt
 * no larger than the target's dead zone is none, the rest clamped to
 * [-1, 1] and taken as the sine of the angle (degrees), the angle held to
 * the target's rate over the step, the rotation of that angle normalized
 * and applied to the body's (rotateBy). Only while the mover's +0x1b4 is
 * above the dead zone; returns 1 without a mover, a target or its limits,
 * else 0. */
int FUN_0059d4e0(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Object016b85e0 *node = self->node;
    const float step = self->step;
    Body0059d4e0 *body = self->body;
    Mover0059d4e0 *mover = static_cast<Mover0059d4e0 *>(node->component(D_5814678));
    Target0059d4e0 *target = body->currentTarget();
    Limits0059d4e0 *limits = target ? target->firstLimits() : 0;
    if (!mover || !limits)
        return 1;
    const float deadZone = limits->deadZone;
    if (!(mover->unknown1b4 > deadZone))
        return 0;
    float sine = fabsf(mover->tilt) > deadZone ? mover->tilt : 0.0f;
    sine = sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f);
    float angle = asinf(sine) * 57.295776f;
    const float rate = step * limits->turnRate;
    angle = angle < -rate ? -rate : (angle < rate ? angle : rate);
    const Float4A by = normalized(Object00206a90(1.0f, 0.0f, 0.0f, angle).rotation);
    rotateBy(body->rotation, by);
    return 0;
}

/* derived names: the body moved down the slope of the mover's normal
 * (+0x1640: n x (n x up), the normal's height below one, its rest as the
 * speed) over the step and the target's +0x74; returns 1 without a mover
 * of the type at 0x5814e08 with +0x14d8 set, a target or its limits, or
 * for a normal near the vertical, else 0. */
// NONMATCHING: 23/133, 575 bytes against 571 in a mini with body0059d4e0_currenttarget.cpp: the
// lookup of the target is the base's (FUN_005a4e70's). Left: the base keeps the limits' null ways
// joined (`xor ecx, ecx` before the target's test and before the count's) and tests the slider,
// the limits and the flag in turn after them, with the 1 set at 0x5a4c3f; the build's last jump
// threading sends the null ways straight to the return (as the base itself does in FUN_005a6110,
// whose gate is the slider and the limits alone)
int FUN_005a4b00(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Object016b85e0 *node = self->node;
    const float step = self->step;
    Body0059d4e0 *body = self->body;
    Slider0059d4e0 *slider = static_cast<Slider0059d4e0 *>(node->component(D_5814e08));
    Target0059d4e0 *target = body->currentTarget();
    Limits0059d4e0 *limits = target ? target->firstLimits() : 0;
    if (!slider || !limits || !slider->unknown14d8)
        return 1;
    const float x = slider->normal[0];
    const float y = slider->normal[1];
    const float z = slider->normal[2];
    const float height = y < 0.0f ? -y : y;
    if (!(height >= 0.0f && height < 0.99999f))
        return 1;
    float speed = 1.0f - height;
    speed = speed < 0.0f ? 0.0f : (speed < 1.0f ? speed : 1.0f);
    speed = speed * step * limits->unknown74;
    body->position = body->position + speed * Vector0077bac0(y * x, x * -x - z * z, z * y);
    return 0;
}

/* derived names: the body moved by the mover's velocity over the step while
 * the mover's +0x1b4 is above the target's +0x48; returns 1 without a mover,
 * a target or its limits, else 0. */
int FUN_005a4e70(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Object016b85e0 *node = self->node;
    const float step = self->step;
    Body0059d4e0 *body = self->body;
    Mover0059d4e0 *mover = static_cast<Mover0059d4e0 *>(node->component(D_5814678));
    Target0059d4e0 *target = body->currentTarget();
    Limits0059d4e0 *limits = target ? target->firstLimits() : 0;
    if (!mover || !limits)
        return 1;
    if (mover->unknown1b4 > limits->unknown48)
        body->position = body->position + step * mover->velocity;
    return 0;
}

/* derived names: the body turned by the arc from up to the direction
 * (n x (n x up)) the mover's normal slopes toward, seen from the body: the
 * node's +0x140 turned by the top of the machine's rotations and by the
 * body's rotation, the slope taken back through that rotation and flattened
 * to x and z (its sign by the argument's node's +0x48), the arc's angle held
 * to the target's +0x58 over the step; the same gates as FUN_005a4b00. */
// NONMATCHING: 1125 bytes against 1095 in the same mini: FUN_005a4b00's gate; the slots, the arc's
// copy and the turn's are the base's (FUN_005a6110's, equal)
int FUN_005a5b90(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    const Argument0059d4e0 *argument = static_cast<const Argument0059d4e0 *>(arguments->node);
    Object016b85e0 *node = self->node;
    const float step = self->step;
    Body0059d4e0 *body = self->body;
    Slider0059d4e0 *slider = static_cast<Slider0059d4e0 *>(node->component(D_5814e08));
    Target0059d4e0 *target = body->currentTarget();
    Limits0059d4e0 *limits = target ? target->firstLimits() : 0;
    if (!slider || !limits || !slider->unknown14d8)
        return 1;
    const float normalY = slider->normal[1];
    const float height = normalY < 0.0f ? -normalY : normalY;
    if (!(height >= 0.0f && height < 0.99999f))
        return 1;
    const Float4A top = self->topRotation();
    const Float4Data &lanes = node->unknown140;
    const Float4A nodeRotation(lanes.x, lanes.y, lanes.z, lanes.w);
    const Float4A world = product(product(nodeRotation, top), body->rotation);
    const float x = slider->normal[0];
    const float y = slider->normal[1];
    const float z = slider->normal[2];
    const Float4A slope(y * -x, z * z + x * x, -(z * y), 0.0f);
    Float4A local;
    FUN_01343bb0(&local, slope, conjugate(world));
    const float scale = 1.0f / sqrtf(local.z * local.z + local.x * local.x);
    const float sign = argument->unknown48 ? -1.0f : 1.0f;
    Object00206a90 turn(
        Object0020d4b0(0.0f, 0.0f, 1.0f, local.x * scale * sign, 0.0f, local.z * scale * sign)
            .rotation);
    Float4A axis;
    float angle = FUN_0134bb20(turn.rotation, axis);
    const float rate = step * limits->unknown58;
    angle = angle < -rate ? -rate : (angle < rate ? angle : rate);
    turn.set(axis.x, axis.y, axis.z, angle);
    rotateBy(body->rotation, turn.rotation);
    return 0;
}

/* derived names: the body turned by the arc from up to the mover's +0x530
 * seen from the body (the node's +0x140 turned by the top of the machine's
 * rotations and by the body's rotation), the arc's angle held to the
 * target's +0x58 over the step; returns 1 without a mover of the type at
 * 0x5814e08, a target or its limits, else 0. */
// NONMATCHING: equal (185 instructions, 861 bytes) in a mini with FUN_005a4e70's copy and the
// callees but FUN_01343bb0; with that draft's body in the mini the link takes it in line (1009 bytes) where the base
// calls it: FUN_01343bb0's open class (leaf_01343bb0.cpp), the one thing left
int FUN_005a6110(void *vm, const CallArguments583950 *arguments) /* derived name */
{
    Stacks00c09610 *self = static_cast<Stacks00c09610 *>(vm);
    Object016b85e0 *node = self->node;
    const float step = self->step;
    Body0059d4e0 *body = self->body;
    Slider0059d4e0 *slider = static_cast<Slider0059d4e0 *>(node->component(D_5814e08));
    Target0059d4e0 *target = body->currentTarget();
    Limits0059d4e0 *limits = target ? target->firstLimits() : 0;
    if (!slider || !limits)
        return 1;
    const Float4A top = self->topRotation();
    const Float4Data &lanes = node->unknown140;
    const Float4A nodeRotation(lanes.x, lanes.y, lanes.z, lanes.w);
    const Float4A world = product(product(nodeRotation, top), body->rotation);
    Float4A local;
    FUN_01343bb0(&local, slider->up, conjugate(world));
    Object00206a90 turn(Object0020d4b0(0.0f, 0.0f, 1.0f, local.x, local.y, local.z).rotation);
    Float4A axis;
    float angle = FUN_0134bb20(turn.rotation, axis);
    const float rate = step * limits->unknown58;
    angle = angle < -rate ? -rate : (angle < rate ? angle : rate);
    turn.set(axis.x, axis.y, axis.z, angle);
    rotateBy(body->rotation, turn.rotation);
    return 0;
}
