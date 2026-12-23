/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clamp.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object016ac8c8.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include <algorithm>

/* derived names: FUN_00762e20 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15946d1[11];
extern const char D_1595794[18];
extern const char D_15ca367[8];

Name D_58174a4(D_15ca367, false);
Name D_58174a0(D_1595794, false);
Name D_58174a8(D_15946d1, false);

/* derived name: a value without its sign (0x762880: the y one a choice of the
 * two values; the others the sign bit cleared) */
static inline float magnitude(float value)
{
    return value > 0.0f ? value : -value;
}

/* derived name: a value kept between two bounds, by value: both choices are
 * made without a branch (0x761f75, 0x7626e8, 0x762776) */
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: a point's x, y and z each by its own ratio, its w kept (slot
 * 7's state 1, twice: for the speed at 0x76269f, of which y alone is used but
 * all three ratios are read as floats, 0x76269f, 0x762701 and 0x762709, and
 * for the velocity at 0x7627f9). FUN_00e7e8d0, the scripts' VectorMul3, is
 * the same product of two vectors with the w of one kept */
static inline Float4A operator*(const Vector0077bac0 &ratio, const Float4A &v)
{
    return Float4A(ratio.x * v.x, ratio.y * v.y, ratio.z * v.z, v.w);
}

/* derived name: a vector's x, y and z without their signs, its w kept (the
 * three lanes together, 0x76287c to 0x762893 and 0x7628dd to 0x7628ed) */
static inline Float4A magnitude(const Float4A &v)
{
    return Float4A(magnitude(v.x), magnitude(v.y), magnitude(v.z), v.w);
}

/* derived name: the vector the other way, its w kept, as leaf_00a66790.cpp's */
static inline Float4A operator-(const Float4A &v)
{
    return Float4A(-v.x, -v.y, -v.z, v.w);
}

/* derived name: a point's x, y and z each kept between those of two others,
 * its w kept: all of the low one is stored before the first lane is read
 * through the address chosen (0x7629c5 to 0x762a30) */
static inline Float4A clampLanes(const Float4A &v, const Float4A &low, const Float4A &high)
{
    return Float4A(clampTo(v.x, low.x, high.x), clampTo(v.y, low.y, high.y),
                   clampTo(v.z, low.z, high.z), v.w);
}

/* derived name: the inner state by the body's int at +0x1c18: 11 falls when
 * the pose's point is below zero. Several returns: the tests are for 9, 11 and
 * then 10 (0x761fc4 to 0x761fe3), and the state is stored once (0x761ff4) */
static inline unsigned innerStateOf(int mode, const Pose0077bac0 *pose)
{
    switch (mode) {
    case 9:
        return 0;
    case 10:
        return 1;
    case 11:
        return pose->point90.y < 0.0f;
    default:
        return 2;
    }
}

/* derived name: a point kept within a bound on each axis and its opposite in
 * the space of a rotation: turned back, each lane limited, turned again. The
 * bound is its own, stored before the first turn (0x762905 to 0x76292a, in
 * slots the rotation's part has left), the opposite a temporary of four floats
 * whose lanes the compiler splits: at -0x90, -0x94 and -0x98, aligned to 16, 4
 * and 8 as the lanes of a 16-aligned object are (three floats of their own
 * stand at -0x84, -0x88 and -0x8c: measured). Both stand in slot 7's frame in
 * front of its own objects */
static inline Float4A limitedIn(const Float4A &rotation, const Float4A &point, const Float4A &most)
{
    const Float4A bound = magnitude(most);
    Float4A local = FUN_01343bb0(point, Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    local = clampLanes(local, -bound, bound);
    return FUN_01343bb0(local, rotation);
}

/* derived name: a rotation turned upright: the turn from VECTOR_Y to VECTOR_Y
 * seen from the rotation put behind it. Its five objects are the frame's first
 * in this order (the turned axis, the axis, the opposite, the copy of the
 * turn, the turn: -0x40 to -0x80) and their slots are used again after it.
 * Object00774560::trackMember() makes the same turn for its angle */
static inline Float4A uprighted(const Float4A &rotation)
{
    const Float4A turned =
        FUN_01343bb0(Float4A(VECTOR_Y), Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w));
    const Vector4 &up = VECTOR_Y;
    const Float4A upright(
        Object0020d4b0(lane(up.v, 0), lane(up.v, 1), lane(up.v, 2), turned.x, turned.y, turned.z)
            .rotation.xyzw);
    return product(rotation, upright);
}

/* derived names: slot 7 of the registered "DynamicsAerial": the body in the
 * air. The first step not entering a transit takes the inner state from the
 * body and starts it from the unit rotation. The rotation is the pose's and
 * the body's, turned upright, then the turn left over, then PivotRotation,
 * with the pose's own taken out. In state 0 the body follows the root motion,
 * in state 1 it falls. Last the offset that keeps the held joint where it is. */
void Object016ac8c8::slot7(Pose0077bac0 *pose)
{
    const Float4A &own = pose->rotationd0.xyzw;
    const float elapsed = pose->unknown4;
    const float weight = clamp(ElapsedTime / inheritLerpTime, 0.0f, 1.0f);
    const Vector0077bac0 whole(1.0f, 1.0f, 1.0f);
    Vector0077bac0 ratio = whole + weight * (Vector0077bac0(inheritVelocityRatio) - whole);
    if (!IsTransitEnter) {
        PreviousInnerState = InnerState;
        InnerState = innerStateOf(unknown68->unknown1c18, pose);
        unknown68->rotation.xyzw = Float4A(VECTOR_W);
    }
    Float4A offset(VECTOR_W);
    /* The rotation's part is a block of its own: the slots of its named objects
     * are used again by state 1 (current's -0xb0 and facing's -0xc0 by two of
     * the bounds, 0x76291a and 0x76292a; rotation's -0x50, result's -0x60 and
     * jointPoint's -0x70 by its rotations, moved's -0x80 by the first bound, 0x762905),
     * those of its temporaries (-0xd0, -0xe0, -0xf0) are not: the bounds'
     * opposites have slots of their own at -0x90 to -0x98. An inline function
     * ends the temporaries too (measured: frame 0x138 for 0x158) */
    {
        const Float4A current = product(own, unknown68->rotation.xyzw);
        const Float4A facing = uprighted(current);
        const Float4A left = FUN_0136b280();
        const Float4A rotation = product(product(facing, left), unknownb0);
        const Float4A result = product(Float4A(-own.x, -own.y, -own.z, own.w), rotation);
        unknown68->rotation.xyzw = result;
        if (joint != -1 && IsTransitioning) {
            const Entry00c14000 &placement = currentPlacement(&unknown68->joints1aa0, joint);
            const Float4A place =
                FUN_01343bb0(placement.transform.position, own) + Vector0077bac0(pose->pointe0);
            const Float4Data &at = pose->transforms[joint].transform.position;
            const Float4A jointPoint(at.x, at.y, at.z, at.w);
            const Float4A moved = FUN_01343bb0(jointPoint, rotation);
            const Vector0077bac0 way =
                Vector0077bac0(place) - Vector0077bac0(moved) - Vector0077bac0(pose->pointe0);
            offset = Float4A(way.x, way.y, way.z, offset.w);
        }
    }
    /* both formed ahead of their reads (0x762389; 0x76242f, before turn()), as
     * Object016accb0::slot7 names the two */
    const Float4A &by = pose->rotation80;
    const Float4A &point = pose->point90;
    if (InnerState == 0) {
        unknown68->turn(by);
        if (PreviousInnerState == 1) {
            inheritVelocity = unknown68->position / elapsed;
            inheritVelocityRatio = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
            ratio = Vector0077bac0(inheritVelocityRatio);
        }
        unknown68->position = point;
        if (unknown68->flagsae0 & 8)
            unknown68->move(Vector0077bac0(elapsed * ratio.x * inheritVelocity.x,
                                           elapsed * ratio.y * inheritVelocity.y,
                                           elapsed * ratio.z * inheritVelocity.z));
        unknown24.LandUpperVelocityTest = unknown68->position.y >= 0.0f;
    } else if (InnerState == 1) {
        /* the ratio copied before the first call, lane by lane as integers
         * (0x7623bd to 0x7623ca), where state 0 reads the first as floats */
        Vector0077bac0 scale(ratio);
        unknown68->turn(by);
        if (PreviousInnerState != 1) {
            if (PreviousInnerState == 0) {
                inheritVelocity = unknown68->position / elapsed;
                inheritVelocityRatio = Float4A(1.0f, 1.0f, 1.0f, 1.0f);
                scale = Vector0077bac0(inheritVelocityRatio);
            }
            fallVelocity = Float4A(VECTOR_W);
            fallTime = 0.0f;
        }
        const Held00773d80 *held = pose->unknown58;
        const Float4A given(held ? held->unknowne0 : FallMaxVelocityOs.unaligned());
        const Float4A limit = DebugFallMaxVelocityOs ? FallMaxVelocityOs : given;
        const float time = held && held->convergeTime >= 0.0f
                               ? held->convergeTime
                               : GravityAccelerationConvergeToZeroTime;
        const float speed = (Vector0077bac0(fallVelocity) + scale * inheritVelocity).y;
        const float gravity = pose->acceleration.y;
        const float threshold = std::min(-limit.y - 0.5f * time * gravity, 0.0f);
        float share = 1.0f;
        if (fallLerpTime >= 0.0f)
            share = clamp(ElapsedTime / fallLerpTime, 0.0f, 1.0f);
        float brake = 0.0f;
        if (time > 0.0f && speed < threshold) {
            brake = sqrtf(2.0f * time * (speed - threshold) / gravity);
            share = clamp(1.0f - brake / time, 0.0f, 1.0f);
        }
        fallVelocity = fallVelocity + Vector0077bac0(share * pose->fallStep);
        fallRatio = share;
        brakeTime = brake;
        brakeVelocity = threshold;
        velocity = scale * inheritVelocity + Vector0077bac0(fallVelocity);
        unknown68->position = elapsed * velocity;
        const Float4A most = elapsed * magnitude(limit);
        const Float4A facing = product(own, unknown68->rotation.xyzw);
        Float4A &position = unknown68->position;
        position = limitedIn(facing, position, most);
        fallTime += elapsed;
        unknown24.LandUpperVelocityTest = 0;
    }
    rootPosition = unknown68->position;
    unknown68->move(Vector0077bac0(offset));
}

/* derived names: what FUN_0136a480 is handed: a target, this file's
 * VECTOR_W (copied whole as plain floats, then lane by lane: two 64-bit
 * loads, four 32-bit stores), a point, then a scale and two flags; the
 * fields' meaning is not traced */
struct Request0136a480 { /* derived name */
    void *target;        /* +0x0 */
    Float4A rotation;    /* +0x10 */
    Float4A position;    /* +0x20 */
    int unknown30;       /* +0x30 */
    float scale;         /* +0x34 */
    float unknown38;     /* +0x38 */
    float unknown3c;     /* +0x3c */
    int unknown40;       /* +0x40 */
    int unknown44;       /* +0x44 */
};

struct Queue0136a480 { /* derived name: not traced */
};

void FUN_0136a480(Queue0136a480 *queue, const Request0136a480 *request); /* derived name */

/* derived names: the object at +0x70 of slot 19's: the queue at +0xb0 */
struct Owner0136a480 { /* derived name */
    u8 unknown0[0xb0];
    Queue0136a480 queue; /* +0xb0 */
};

/* derived names: slot 19's argument: the step's length at +0x4, a point at
 * +0x180 and a target at +0x190 */
struct Step00762d20 { /* derived name */
    u8 unknown0[0x4];
    float length; /* +0x4 */
    u8 unknown8[0x178];
    Float4A position; /* +0x180 */
    void *target;     /* +0x190 */
};

/* derived names: the body at +0x68 of the object: a float at +0xd0 and the
 * total at +0x2394 */
struct Body00762d20 { /* derived name */
    u8 unknown0[0xd0];
    float unknownd0; /* +0xd0 */
    u8 unknownd4[0x22c0];
    float total; /* +0x2394 */
};

/* derived names: the class whose vtable is at 0x16ac8c8 (leaf_00761150.cpp)
 * as far as its slot 19 reads it */
struct Object00762d20 { /* derived name */
    u8 unknown0[0x44];
    int requested; /* +0x44 */
    u8 unknown48[0x20];
    Body00762d20 *body;   /* +0x68 */
    Owner0136a480 *owner; /* +0x70 */
    u8 unknown78[0x8c];
    float unknown104; /* +0x104 */
};

/* derived names: slot 19 of the vtable at 0x16ac8c8: the body's total
 * raised by the float at +0x104, at most zero, times the body's float at
 * +0xd0, over the step's length (the reciprocal taken first); with a
 * target the request handed to the owner's queue first and +0x44 set */
void FUN_00762d20(Object00762d20 *self, const Step00762d20 *step) /* derived name */
{
    const float amount =
        std::min(self->unknown104, 0.0f) * self->body->unknownd0 * (1.0f / step->length);
    void *target = step->target;
    self->requested = 0;
    if (target) {
        const Float4A unit(VECTOR_W);
        Request0136a480 request;
        request.rotation = unit;
        request.target = target;
        request.position = step->position;
        request.unknown30 = 0;
        request.scale = amount;
        request.unknown38 = 0.0f;
        request.unknown3c = 1.0f;
        request.unknown40 = 1;
        request.unknown44 = 0;
        FUN_0136a480(&self->owner->queue, &request);
        self->requested = 1;
    }
    self->body->total += amount;
}
