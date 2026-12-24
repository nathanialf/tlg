/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array058339c0.h"
#include "tlg_game_event00a104a0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b1bf0.h"
#include "tlg_game_object016b6c20.h"
#include "tlg_game_object016b6c98.h"
#include "tlg_game_object016c7cb8.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_vector.h"

/* derived names: the table of eleven event handlers at 0x5826b70, each a
 * name made from a string and the function called for it. FUN_00a104a0, this
 * file's static initializer, builds the vector constants of
 * tlg_game_vector.h (config/header_statics.base.txt) and two names, fills
 * the table and registers FUN_00a117f0, the array's destructor, which drops
 * the eleven names from the last to the first.
 * FUN_00a092d0 reads the table. */
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5826d50(D_15cb5dd, false);
Name D_5826d54(D_15cb5e6, false);

extern const char D_15a31fc[32];
extern const char D_15a321c[48];
extern const char D_15a324c[43];
extern const char D_15a3277[34];
extern const char D_15a3299[31];
extern const char D_15a32b8[39];
extern const char D_15a32df[40];
extern const char D_15a3307[37];
extern const char D_15a332c[38];
extern const char D_15a3352[27];
extern const char D_15a336d[27];

void FUN_00a11860(Object016a7620 *event);
void FUN_00a11ee0(Object016a7620 *event);
void FUN_00a11f90(Object016a7620 *event);
void FUN_00a12040(Object016a7620 *event);
void FUN_00a120e0(Object016a7620 *event);
void FUN_00a12180(Object016a7620 *event);
void FUN_00a12270(Object016a7620 *event);
void FUN_00a12360(Object016a7620 *event);
void FUN_00a12460(Object016a7620 *event);
void FUN_00a12560(Object016a7620 *event);
void FUN_00a12740(Object016a7620 *event);

/* a name and the function it stands for, 16 bytes */
struct Entry00a104a0 {       /* derived name */
    Name name;               /* +0x0 */
    Handler00a104a0 handler; /* +0x8 */
};

static Entry00a104a0 D_5826b70[] = {
    {Name(D_15a31fc), FUN_00a11860}, {Name(D_15a321c), FUN_00a11ee0},
    {Name(D_15a324c), FUN_00a11f90}, {Name(D_15a3277), FUN_00a12040},
    {Name(D_15a3299), FUN_00a120e0}, {Name(D_15a32b8), FUN_00a12180},
    {Name(D_15a32df), FUN_00a12270}, {Name(D_15a3307), FUN_00a12360},
    {Name(D_15a332c), FUN_00a12460}, {Name(D_15a3352), FUN_00a12560},
    {Name(D_15a336d), FUN_00a12740},
};

extern Type00503fb0 *D_5835768; /* derived name */
extern Type00503fb0 *D_5835c40; /* derived name */

void FUN_00b868e0(Object016b7058 *component);               /* derived name */
void FUN_009f5c80(RigidBodyExt *self, RigidBodyExt *other); /* derived name */

/* derived name: a body attached to another with the transform given relative
 * to it, FUN_009f5c80's counterpart: the kind at +0xac made the other's, then
 * the command of kind 8 queued for a kind of 1 to 3, and for one of 0 or 2
 * the node itself put at its place (0xa0aa18 to 0xa0b083: the two nodes read
 * again there) */
static inline void attachBody(RigidBodyExt *self, RigidBodyExt *other, const Matrix01343890 &local)
{
    Object016b85e0 *node = self->node;
    if (!node)
        return;
    const Object016b85e0 *otherNode = other->node;
    if (!otherNode)
        return;
    self->setUnknownac(other->unknownac);
    if (other->unknownac >= 1 && other->unknownac <= 3) {
        Name name;
        Name attachedTo;
        Matrix01343890 transform;
        attachedTo = other->name;
        name = self->name;
        transform = local;
        CommandQueue05938c40 *queue = D_5938c40->queue;
        queue->lock.lock();
        queue->push<Object016cdf90>(name, attachedTo, transform);
        queue->lock.unlock();
    }
    if (other->unknownac == 0 || other->unknownac == 2) {
        const Matrix01343890 placed = local * localTransform(otherNode);
        FUN_00c587f0(node, &placed, 0);
        node->FUN_00c59010();
    }
}

/* derived name: a push on a body for the wind that reached one of its
 * probes, 48 bytes (0xa0cb1f to 0xa0cb53) */
struct WindPush00a092d0 {
    RigidBodyExt *body; /* +0x0 */
    Float4A force;      /* +0x10 */
    Float4A point;      /* +0x20 */
};

/* derived name: a direction made a force: x, y and z scaled, w kept
 * (0xa0c90c to 0xa0c91e, 0xa0ea76 to 0xa0eab2) */
template <class V> static inline Float4 scaledBy(const V &v, float scale)
{
    return Float4(v.x * scale, v.y * scale, v.z * scale, v.w);
}

/* derived name: a point given in a node's space taken through the node's
 * matrix */
static inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4 &point)
{
    const Float4A *m = matrix.rows;
    return Float4(point.x * m[0][0] + point.y * m[1][0] + point.z * m[2][0] + m[3][0],
                  point.x * m[0][1] + point.y * m[1][1] + point.z * m[2][1] + m[3][1],
                  point.x * m[0][2] + point.y * m[1][2] + point.z * m[2][2] + m[3][2], 1.0f);
}

/* derived name: the command of kind 7 queued for the body of a name a force
 * was given to: after the wind's (0xa0cc74, the caller's queue) and after a
 * force field's (0xa0ebd4, the queue read once the name is copied) */
static inline void queueWake(CommandQueue05938c40 *queue, const Name &name)
{
    queue->lock.lock();
    queue->push<Object016cb870>(name);
    queue->lock.unlock();
}

/* derived name: the lower of two values, the second where they are equal
 * (0xa0bb97, 0xa0dba7, 0xa0e723, 0xa0e733), as leaf_01406110.cpp's */
static inline float lower(float a, float b)
{
    return a < b ? a : b;
}

/* derived name: the higher of two values, the second where they are equal
 * (0xa0bba0, 0xa0db7c, 0xa0dc45, 0xa0e746, 0xa0e74a) */
static inline float higher(float a, float b)
{
    return a > b ? a : b;
}

/* derived name: v made of unit length, or `fallback` where it is shorter
 * than 0.00001, its w kept: twice in FUN_00a092d0 (0xa0bc9e, 0xa0bd7b). The
 * four are read whole behind the fallback's making (0xa0bd83, 0xa0bd8b), the
 * lanes taken from the register */
template <class V> static inline Float4 directionOr(const V &direction, const Float4A &fallback)
{
    const Vector4 v(direction);
    const float length = lengthOf(v.floats());
    const Vec4 lengths = _mm_set1_ps(length);
    Float4A quotient;
    _mm_store_ps(&quotient.x, _mm_div_ps(v.v, length < 0.00001f ? _mm_set1_ps(1.0f) : lengths));
    const Float4A &unit = length < 0.00001f ? fallback : quotient;
    return Float4(unit.x, unit.y, unit.z, lane(v.v, 3));
}

/* derived name: the same for four floats worked out one by one, put in the
 * register only where they are divided, behind the divisor (0xa0d91c,
 * 0xa0da1f, 0xa0dc4d), as directionBetween()'s (tlg_game_direction.h). The
 * quotient is of the fallback's type: the field's own direction is a Float4
 * (single loads at 0xa0d94a), the others aligned (one quadword, 0xa0e0ad) */
template <class F> static inline Float4 unitOr(const Float4A &v, const F &fallback)
{
    const float length = lengthOf(v);
    const bool tiny = length < 0.00001f;
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : lengths;
    F quotient;
    _mm_store_ps(&quotient.x, _mm_div_ps(_mm_setr_ps(v.x, v.y, v.z, v.w), divisor));
    const F &unit = tiny ? fallback : quotient;
    return Float4(unit.x, unit.y, unit.z, v.w);
}

/* derived name: from one value to another along a cubic that starts and ends
 * flat, `t` from 0 to 1 (0xa0bf7a to 0xa0bfb2, twice) */
static inline float ease(float from, float to, float t)
{
    return from + t * t * (2.0f * t * (from - to) + 3.0f * (to - from));
}

/* derived name: a floating body before the step (0xa0bb10 to 0xa0c040): the
 * axes it is steadied about, how much of it is under water, and its damping
 * and gravity for that */
static inline void updateFloatBody(Object016b6d10 *component)
{
    FUN_009f5540(&component->held210, component->node);
    RigidBodyExt *body = static_cast<RigidBodyExt *>(component->held210.get());
    memset(&component->state, 0, sizeof(component->state));
    const int off = component->floatBodyFlag & 1;
    if (!body || off)
        return;
    const bool simulated = body->unknownac == 1 || body->unknownac == 3;
    if (!simulated)
        return;
    const int inside = component->insideWater;
    if (component->Object016b9108::flags & 1) {
        Float4A axis = Vector4(component->stabilizeAxisLocal);
        const float *range = component->stabilizeAxisOffsetRange;
        const float low = lower(range[0], range[1]);
        const float high = higher(low, range[1]);
        if (high + low > 0.00001f && high - low > 0.0001f) {
            const float angle = high + (low - high) * (rand() / (float)RAND_MAX);
            const Float4A around = component->twistAxis();
            const Object00206a90 turn(around.x, around.y, around.z, angle);
            axis = FUN_01343bb0(axis, turn.rotation);
        }
        component->stabilizeAxisLocalNormalized =
            directionOr(axis, Vector4(0.0f, 1.0f, 0.0f, 0.0f).floats());
        component->unknown1a0 =
            directionOr(component->alignAxisLocal, Vector4(0.0f, 1.0f, 0.0f, 0.0f).floats());
        component->Object016b9108::flags = 0;
    }
    component->saved = 1;
    component->savedAngularDamping = body->angularDamping;
    component->savedGravityFactor = body->gravityFactor;
    if (inside) {
        const float size = component->size;
        const float depth = component->depth - component->radius;
        const float line = -component->waterLineYOffset;
        const float reach = size * 0.5f - component->waterLineYOffset;
        float ratio = 0.0f;
        if (depth >= -reach)
            ratio = depth > reach ? 1.0f : (reach + depth) / (reach + reach);
        component->state.size = size;
        component->state.depth = depth;
        component->state.line = line;
        component->state.reach = reach;
        component->state.ratio = ratio;
        component->state.unknown18 = 0;
        component->state.unknown1c = 0;
        component->state.valid = 1;
        if (!(component->floatBodyFlag & 2)) {
            const float ownDamping = body->angularDamping;
            const float ownGravity = body->gravityFactor;
            float damping = ownDamping * component->wetAngularDampingFactor;
            float gravity = 0.0f;
            if (ratio < 1.0f) {
                gravity = ease(ownGravity, 0.0f, ratio);
                damping = ease(ownDamping, damping, ratio);
            }
            body->setGravityFactor(gravity);
            component->submergeRatio = ratio;
            component->wetGravityFactor = gravity;
            if (component->floatBodyFlag & 8) {
                body->setAngularDamping(damping);
                component->wetAngularDamping = damping;
            }
        }
    } else {
        component->submergeRatio = 0.0f;
    }
}

/* derived name: a "ChildSelectionCycler" moved on by the time gone by
 * (0xa0c160 to 0xa0c1da): the child its node shows follows the time at
 * thirty a second, from 0 when the time is not set yet; past the last child
 * mode 1 marks the node and mode 2 starts over */
static inline void stepChildSelection(Object016cffe8 *cycler, float elapsed)
{
    if (!(elapsed > 0.0f))
        return;
    Object016b85e0 *node = cycler->node;
    if (!node)
        return;
    if (cycler->time < 0.0f) {
        cycler->time = 0.0f;
        cycler->frame = 0;
    } else {
        cycler->time += elapsed;
        cycler->frame = int(floorf((cycler->time + 0.0001f) * 30.0f));
        const int count = node->children.size();
        if (cycler->mode == 1) {
            if (cycler->frame >= count)
                node->unknown24 |= 0x80;
        } else if (cycler->mode == 2) {
            if (cycler->frame >= count) {
                cycler->time = 0.0f;
                cycler->frame = 0;
            }
        }
    }
    node->unknown220 = cycler->frame;
}

/* derived name: unitOr() lane by lane over four floats: a vector level
 * with the ground, twice (0xa0d7d7 to 0xa0d8a0, 0xa0dfee to 0xa0e0b6) */
template <class F> static inline Float4 levelDirectionOr(const Float4 &v, const F &fallback)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A lengths(length, length, length, length);
    const Float4Data &divisor = tiny ? FLOAT4_ONE : static_cast<const Float4Data &>(lengths);
    const F quotient(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w);
    const F &unit = tiny ? fallback : quotient;
    return Float4(unit.x, unit.y, unit.z, v.w);
}

/* derived name: the magnitude written out, as leaf_00616f50.cpp's */
static inline float absolute(float x)
{
    return x > 0.0f ? x : -x;
}

/* derived name: the product of two rotations, the terms in the order of
 * FUN_013cf1d0's lanes. The second is a copy, as the rotation of rotated()
 * is: its lanes are read ahead of the first's, so in every sum y's term is
 * added behind z's (0xa0e387; 0xa0e34c, 0xa0e36b, 0xa0e383) */
static inline Float4A rotationProduct(const Float4A &a, const Float4A &rotation)
{
    const Float4A b(rotation);
    return Float4A(a.x * b.w + a.w * b.x - a.z * b.y + a.y * b.z,
                   a.y * b.w + a.z * b.x + a.w * b.y - a.x * b.z,
                   a.z * b.w - a.y * b.x + a.x * b.y + a.w * b.z,
                   a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}

/* derived name: a vector turned by a rotation: the rotation times the
 * vector, its four lanes written out (0xa0e2bd to 0xa0e32d, 0xa0e5a7 to
 * 0xa0e629: the same sums at both), then times the conjugate, the last lane
 * worked out too. The rotation is copied: its lanes are read in turn before
 * the first product (0xa0e28d to 0xa0e2cd, 0xa0e564 to 0xa0e584), and the
 * conjugate made before it (0xa0e593, 0xa0e597). The third lane takes y * x
 * off the sum of the two others: all three products are made before either
 * sum (0xa0e2d9, 0xa0e2ed, 0xa0e2f6; 0xa0e2fa, 0xa0e303) */
template <class R> static inline Float4A rotated(const R &rotation, float x, float y, float z)
{
    const R r(rotation);
    const Float4A conjugate(-r.x, -r.y, -r.z, r.w);
    const Float4A product(r.w * x - r.z * y + r.y * z, r.z * x + r.w * y - r.x * z,
                          -(r.y * x) + (r.x * y + r.w * z), -(r.x * x) - r.y * y - r.z * z);
    return rotationProduct(product, conjugate);
}

/* derived name: the cosine of an angle in degrees held against a cone's
 * edge: 1 for none, 0 from a half turn on (0xa0dcba, 0xa0de0d) */
static inline float coneCosine(float angle)
{
    if (angle <= 0.00001f)
        return 1.0f;
    if (angle >= 180.0f)
        return 0.0f;
    return cosf(angle * 0.0174533f);
}

/* derived name: a field's strength at a part of the way to its edge, all of
 * it at 0 and `falloff` of it at 1 */
static inline float strengthAt(const Element00a02680 &field, float ratio)
{
    return field.strength * ((field.falloff - 1.0f) * ratio + 1.0f);
}

/* derived name: the axis one direction turns about towards another: their
 * cross product made of unit length (0xa0e0d8 to 0xa0e15e, 0xa0e1f7 to
 * 0xa0e262) */
static inline Float4A axisBetween(const Float4A &from, float x, float y, float z)
{
    const float axisX = from.y * z - from.z * y;
    const float axisY = from.z * x - from.x * z;
    const float axisZ = from.x * y - from.y * x;
    const float inverse = 1.0f / sqrtf(axisX * axisX + axisY * axisY + axisZ * axisZ);
    return Float4A(axisX * inverse, axisY * inverse, axisZ * inverse, 1.0f);
}

/* derived name: the command of kind 3 queued: a force on a body at a point
 * given in its node's space, the command dropped before the body is woken
 * (0xa0ea1e to 0xa0ebb4). The force and the step are multiplied behind the
 * name's raise (0xa0ea76) */
static inline void pushForce(const RigidBodyExt *body, const Object016b85e0 *node,
                             const Float4 &offset, const Float4 &direction, float force, float step)
{
    Object016cb850 command;
    command.name = body->name;
    command.force = scaledBy(direction, force * step);
    /* a copy: x, y and z are read before the first product (xmm0, xmm1, xmm2
     * at 0xa0eabc to 0xa0eac8), as the wind's */
    const Float4 point(offset);
    command.point = transformPoint(localTransform(node), point);
    D_5938c40->queue->push(&command, 1);
}

/* derived name: one field's force on one probe for a step (0xa0d783 to
 * 0xa0ecd0): how strong the field is at the probe's node by its shape, 0
 * outside it (0xa0e41e to 0xa0e9e3), then which way it pushes there by its
 * kind (0xa0d783 to 0xa0e3c1). Kind 4 pushes away from the centre, held in
 * the cone between two angles about the field's own direction: turned to the
 * nearer edge where it lies outside. One body: the two rotations' slots
 * (rbp-0xb0, rbp-0xe0) are shared with none of the kinds' own */
static inline void applyField(const Element00a02680 &field, Object016b1af0 *component, float step)
{
    if (component->flags & 1)
        return;
    Object016b85e0 *node = component->node;
    FUN_009f5540(&component->held50, node);
    RigidBodyExt *body = static_cast<RigidBodyExt *>(component->held50.get());
    if (!body)
        return;
    if (body->unknownac != 1 && body->unknownac != 3)
        return;
    const Float4A &position = node->unknown120;
    const Float4A &centre = field.centre;
    Float4 direction(0.0f, 1.0f, 0.0f, 0.0f);
    float strength = 0.0f;
    switch (field.shape) {
    case 0: {
        const float dx = centre.x - position.x;
        const float dy = centre.y - position.y;
        const float dz = centre.z - position.z;
        const float square = dx * dx + dy * dy + dz * dz;
        const float distance = square > 0.0f ? sqrtf(square) : 0.0f;
        if (distance < field.size.sphere.radius)
            strength = strengthAt(field, distance / field.size.sphere.radius);
        break;
    }
    case 1: {
        const float dx = centre.x - position.x;
        const float dy = centre.y - position.y;
        const float dz = centre.z - position.z;
        const Float4A local = rotated(rotationY(-field.size.box.angle).xyzw, dx, dy, dz);
        const float offX = absolute(local.x);
        const float offY = absolute(local.y);
        const float offZ = absolute(local.z);
        const float *half = field.size.box.halfSize;
        const float x = absolute(half[0]);
        const float y = absolute(half[1]);
        const float z = absolute(half[2]);
        const float inside = lower(lower(x - offX, y - offY), z - offZ);
        if (inside > 0.0f)
            strength = strengthAt(field, inside / higher(higher(x, y), z));
        break;
    }
    case 2: {
        if (fabsf(centre.y - position.y) > field.size.cylinder.halfHeight)
            break;
        const float dx = position.x - centre.x;
        const float dz = position.z - centre.z;
        const float distance = sqrtf(dx * dx + dz * dz);
        if (distance < field.size.cylinder.radius)
            strength = strengthAt(field, distance / field.size.cylinder.radius);
        break;
    }
    case 3: {
        if (fabsf(centre.y - position.y) > field.size.sector.halfHeight)
            break;
        const float dx = position.x - centre.x;
        const float dz = position.z - centre.z;
        const float distance = sqrtf(dx * dx + dz * dz);
        const float radius = field.size.sector.radius;
        if (distance >= radius)
            break;
        if (distance > 0.00001f && field.size.sector.angle < 180.0f) {
            const float inverse = 1.0f / distance;
            const float along = dx * inverse * field.size.sector.direction[0] +
                                dz * inverse * field.size.sector.direction[2];
            if (along > cosf(field.size.sector.angle * 0.0174533f))
                strength = strengthAt(field, distance / radius);
        } else {
            strength = field.strength;
        }
        break;
    }
    }
    if (strength > 0.0f) {
        switch (field.directionKind) {
        case 0:
            direction = Float4(field.direction[0], field.direction[1], field.direction[2], 1.0f);
            break;
        case 1: {
            const Float4A heading(field.direction[0], field.direction[1], field.direction[2], 1.0f);
            const Float4 facing =
                levelDirectionOr(Float4(field.facing.x, 0.0f, field.facing.z, 1.0f), field.facing);
            direction = unitOr(Float4A(facing.x * heading.z, heading.y, facing.z * heading.z, 1.0f),
                               field.facing);
            break;
        }
        case 2:
            direction = unitOr(Float4A(position.x - centre.x, position.y - centre.y,
                                       position.z - centre.z, position.w),
                               Vector4(0.0f, 1.0f, 0.0f, 0.0f).floats());
            break;
        case 3: {
            /* the place is a copy here too: its two lanes are read before the
             * centre's (0xa0da6e, 0xa0da78; 0xa0da86, 0xa0da8a) */
            const Float4A place(position);
            Float4 across(place.x - centre.x, 0.0f, place.z - centre.z, 1.0f);
            const float acrossX = absolute(across.x);
            const float acrossZ = absolute(across.z);
            if (sqrtf(acrossX * acrossX + acrossZ * acrossZ) < 0.00001f) {
                static bool D_5826350;
                across =
                    D_5826350 ? Float4A(1.0f, 0.0f, 0.0f, 0.0f) : Float4A(0.0f, 0.0f, 1.0f, 0.0f);
                D_5826350 = !D_5826350;
            }
            direction = levelDirectionOr(across, Vector4(0.0f, 1.0f, 0.0f, 0.0f).floats());
            break;
        }
        case 4: {
            /* the place is a copy, read before anything else (0xa0db49 to 0xa0db6e) */
            const Float4A place(position);
            const float inner = higher(0.0f, field.innerAngle);
            const float outer = higher(inner, lower(field.outerAngle, 180.0f));
            const Float4A heading(field.direction[0], field.direction[1], field.direction[2], 1.0f);
            const Float4 away =
                unitOr(Float4A(place.x - centre.x, place.y - centre.y, place.z - centre.z, place.w),
                       heading);
            const float along = away.x * heading.x + away.y * heading.y + away.z * heading.z;
            const float innerCosine = coneCosine(inner);
            const float outerCosine = coneCosine(outer);
            const bool beyond = along > innerCosine;
            const bool held = !beyond && along >= outerCosine;
            if (held) {
                direction = away;
                break;
            }
            Float4A axis;
            if (fabsf(fabsf(along) - 1.0f) < 0.00001f) {
                const float fromX = heading.x - 1.0f;
                Float4A from;
                if (fromX * fromX + heading.y * heading.y + heading.z * heading.z > 0.00001f)
                    from = Float4A(centre.x + 0.01f, centre.y, centre.z, 1.0f);
                else
                    from = Float4A(centre.x, centre.y, centre.z + 0.01f, 1.0f);
                const Float4A apart(place.x - from.x, place.y - from.y, place.z - from.z, place.w);
                const float inverse = 1.0f / lengthOf(apart);
                const Float4A beside(inverse * apart.x, inverse * apart.y, inverse * apart.z, 1.0f);
                axis = axisBetween(heading, beside.x, beside.y, beside.z);
            } else {
                axis = axisBetween(heading, away.x, away.y, away.z);
            }
            direction = Float4(rotated(
                Object00206a90(axis.x, axis.y, axis.z, (beyond ? inner : outer) * 0.0174533f)
                    .rotation,
                heading.x, heading.y, heading.z));
            break;
        }
        }
    }
    const float force = strength * component->forceScale;
    if (force > 0.00001f) {
        pushForce(body, node, component->forceOffset, direction, force, step);
        Name name;
        name = body->name;
        queueWake(D_5938c40->queue, name);
    }
}

/* derived name: the components of the list whose node lies deeper or less
 * deep than when they were put in it, taken out and put back at their place
 * (0xa0eec0 to 0xa0f1b8: the list of them given back before the requests'
 * lock is taken) */
static inline void reorderPushers(Object00b45590 *list)
{
    const unsigned size = list->pushers.size();
    Array01343a80<Object016b6c20 *> moved;
    moved.reserve(size);
    for (int i = size - 1; i >= 0; --i) {
        Object016b6c20 *pusher = list->pushers.at(i);
        unsigned depth = 0;
        for (const Object016b85e0 *node = pusher->node; node; node = node->parent)
            ++depth;
        if (depth != pusher->depth) {
            moved.pushOwned(pusher);
            list->pushers.at(i)->depth = depth;
            list->pushers.removeAt(i);
        }
    }
    for (unsigned i = 0; i < moved.size(); ++i)
        FUN_00b45600(list, moved.at(i));
}

/* derived name: a node brought up to date under the world's lock
 * (0xa0f7e0 to 0xa0f836; the same calls at 0x1333b70's, 0x1340bf0's and
 * 0x69d410's sites), beside updateTransform() */
static inline void refreshNode(Object016b85e0 *node)
{
    D_5938c40->world->lockRead();
    FUN_00c56950(node);
    D_5938c40->world->unlockRead();
}

/* derived name: every component of the list told to push (slot 10), then
 * the nodes of those that copy a transform and did so brought up to date
 * (0xa0f5d5 to 0xa0f887), counted apart from the array (0xa0f7a5 beside
 * 0xa0f6cc: the loop over them goes by the count at rbp-0x130) */
static inline void movePushers(Object00b45590 *list)
{
    const unsigned size = list->pushers.size();
    Array01343a80<Object016b85e0 *> nodes;
    nodes.reserve(size);
    unsigned moved = 0;
    for (unsigned i = 0; i < size; ++i) {
        list->pushers.at(i)->slot10();
        if (list->pushers.at(i)->isKindOf(D_5835768) &&
            FUN_00b78360(static_cast<Object016b6c98 *>(list->pushers.at(i)))) {
            Object016b85e0 *node = list->pushers.at(i)->node;
            nodes.pushOwned(node);
            ++moved;
        }
    }
    for (unsigned i = 0; i < moved; ++i)
        refreshNode(nodes.at(i));
}

/* derived name: a constraint's depth worked out again: the constraint of
 * its entity, that one's entity's and so on, counted (0xa0fa7f to 0xa0fb0e,
 * 0xa0fe3e to 0xa0fed3) */
static inline void updateDepth(Object016b6dc8 *constraint)
{
    unsigned depth = 0;
    Object016b85e0 *entity = constraint->held50.get();
    while (entity) {
        const Object016b6dc8 *parent =
            static_cast<const Object016b6dc8 *>(entity->component(D_5835c40));
        ++depth;
        if (!parent)
            break;
        entity = parent->held50.get();
    }
    constraint->depth = depth;
}

/* derived name: as reorderPushers(), for the constraints; each is put back
 * by a request (0xa0f98c to 0xa0fd06) */
static inline void reorderConstraints(Object00b46c90 *list)
{
    const unsigned size = list->components.size();
    Array01343a80<Object016b6dc8 *> moved;
    moved.reserve(size);
    for (int i = size - 1; i >= 0; --i) {
        Object016b6dc8 *constraint = list->components.at(i);
        const unsigned previous = constraint->depth;
        updateDepth(constraint);
        if (previous != constraint->depth) {
            moved.pushOwned(list->components.at(i));
            list->components.removeAt(i);
        }
    }
    for (unsigned i = 0; i < moved.size(); ++i)
        FUN_00b46d00(list, moved.at(i));
}

/* derived name: every constraint of the list given the time gone, beside
 * movePushers() (0xa10413 to 0xa1045f). The array is read from the list
 * itself (`[r13+0x10]` at 0xa10440, as `[rbx+0x10]` at 0xa0f66a): in
 * FUN_00a092d0's own body, where the removal reads it too, the two reads
 * share the array's address, which the base makes for the append only
 * (0xa0fe18) */
static inline void updateConstraints(Object00b46c90 *list)
{
    const unsigned size = list->components.size();
    const float gone = D_5938c40->unknown19c;
    for (unsigned i = 0; i < size; ++i)
        FUN_00b7f890(list->components.at(i), gone);
}

/* the physics' queue linked under each name of the table, with an empty
 * second name (0x1d6d16 to 0x1d6d62); the game's is read at the top of each
 * turn (0x1d6d30) and the queue's function is set by the caller */
void linkPhysicsMessages(Object016b1bf0 *physics) /* derived name */
{
    for (int i = 0; i < int(sizeof(D_5826b70) / sizeof(D_5826b70[0])); ++i)
        FUN_00c633b0(D_5938c40->links, D_5826b70[i].name, Name(), physics->held58);
}

/* derived name: the physics' extensions brought up to date before the step
 * (FUN_01334f20 hands the game's on): the messages to the physics first,
 * each to the handler of its name, then list by list under the list's lock:
 * the requests to add or remove a component, then the components. */
// NONMATCHING: written whole. Left, for the compiler study: registers and
// spills of the wind's part (0xa0c20b to 0xa0ce38), the 1 a lock takes made
// ahead of the release (0xa0b9e4, 0xa0c132), the ones made again in the bodies'
// loop (0xa0bd05 to 0xa0be19) with 16 bytes of the frame. No text found: the
// order of two of a field's addresses (+0x1c ahead of +0x68, 0xa0d6d6).
void FUN_00a092d0(Object016b1bf0 *physics) /* derived name */
{
    for (Ref00503fb0<Object016a7620> message; FUN_0134d990(physics->held58.get(), &message);) {
        for (int i = 0; i < int(sizeof(D_5826b70) / sizeof(D_5826b70[0])); ++i) {
            if (message.get()->first() == D_5826b70[i].name) {
                D_5826b70[i].handler(message.get());
                break;
            }
        }
    }

    Object00b49750 *relays = physics->held50.get();
    relays->components.lock.lock();
    relays->requests.lock.lock();
    for (const Entry0139b6b0 *request = relays->requests.begin(), *last = relays->requests.end();
         request != last; ++request) {
        if (request->value) {
            relays->components.pushOwned(request->object);
        } else {
            const int index = relays->components.indexOf(request->object);
            if (index >= 0)
                relays->components.removeAt(index);
        }
    }
    relays->requests.clearOwned();
    relays->requests.lock.unlock();
    const unsigned count = relays->components.size();
    for (unsigned i = 0; i < count; ++i)
        FUN_00b868e0(relays->components.at(i));
    relays->components.lock.unlock();

    Object016b19c8 *bodies = physics->held10.get();
    bodies->attached.lock.lock();
    bodies->added.lock.lock();
    for (const Ref00503fb0<Object016b9108> *added = bodies->added.begin(),
                                           *last = bodies->added.end();
         added != last; ++added) {
        Object01387dd0 entry;
        entry.attached = *added;
        entry.body.clear();
        bodies->attached.pushOwned(entry);
    }
    bodies->added.clearOwned();
    bodies->added.lock.unlock();
    for (int i = bodies->attached.size() - 1; i >= 0; --i) {
        const Object01387dd0 &entry = bodies->attached.at(i);
        if (static_cast<Object016b1970 *>(entry.attached.get())->unknown30)
            continue;
        if (entry.own.get())
            FUN_009f5c80(static_cast<RigidBodyExt *>(entry.own.get()), entry.body.get());
        bodies->attached.removeSwap(i);
    }
    const int attached = bodies->attached.size();
    for (int i = 0; i < attached; ++i) {
        Object016b1970 *component =
            static_cast<Object016b1970 *>(bodies->attached.at(i).attached.get());
        FUN_009f5540(&component->held40, component->node);
        RigidBodyExt *own = static_cast<RigidBodyExt *>(component->held40.get());
        RigidBodyExt *body = component->body.get();
        RigidBodyExt *previous = bodies->attached.at(i).body.get();
        if (!own || !previous)
            continue;
        if (body != previous || component->flag & 1) {
            FUN_009f5c80(own, previous);
        } else if (body) {
            if (!body->unknown30) {
                FUN_009f5c80(own, body);
                component->body.clear();
            } else if (!own->unknown30) {
                FUN_009f5c80(own, body);
            }
        }
    }
    for (int i = 0; i < attached; ++i) {
        Object016b1970 *component =
            static_cast<Object016b1970 *>(bodies->attached.at(i).attached.get());
        FUN_009f5540(&component->held40, component->node);
        RigidBodyExt *own = static_cast<RigidBodyExt *>(component->held40.get());
        const Object016b1970 *entry =
            static_cast<Object016b1970 *>(bodies->attached.at(i).attached.get());
        RigidBodyExt *body = entry->body.get();
        Object016b85e0 *node = own ? own->node : 0;
        Object016b85e0 *bodyNode = body ? body->node : 0;
        const unsigned held = entry->flag & 1;
        if (node && !held) {
            const unsigned usable = node->unknown24 & 1; /* derived name */
            if (bodyNode && usable && bodyNode->unknown24 & 1) {
                if (bodies->attached.at(i).own.get() != own ||
                    bodies->attached.at(i).body.get() != body) {
                    updateTransform(bodyNode);
                    updateTransform(node);
                    bodies->attached.at(i).local = localTransform(node) * bodyNode->worldMatrix;
                }
                attachBody(own, body, bodies->attached.at(i).local);
                bodies->attached.at(i).own.set(own);
                bodies->attached.at(i).body.set(body);
                continue;
            }
        }
        bodies->attached.at(i).own.clear();
        bodies->attached.at(i).body.clear();
    }
    bodies->attached.lock.unlock();

    Object016b6138 *floats = physics->held20.get();
    const float elapsed = D_5938c40->unknown19c;
    floats->requests.lock.lock();
    for (const Entry0139b6b0 *request = floats->requests.begin(), *last = floats->requests.end();
         request != last; ++request) {
        Object016b6d10 *component = static_cast<Object016b6d10 *>(request->object.get());
        if (request->value) {
            const Ref00503fb0<Object016b6d10> added(component);
            floats->components.push(added);
        } else {
            floats->components.lock.lock();
            const int index = floats->components.indexOf(Ref00503fb0<Object016b9108>(component));
            if (index >= 0)
                floats->components.removeUnordered(index);
            floats->components.lock.unlock();
        }
    }
    floats->requests.clearOwned();
    floats->requests.lock.unlock();
    if (elapsed >= 0.0001f) {
        floats->components.lock.lock();
        const unsigned size = floats->components.size();
        for (unsigned i = 0; i < size; ++i)
            updateFloatBody(floats->components.at(i));
        D_58339c0.lock.lock();
        const unsigned cyclers = D_58339c0.size();
        for (unsigned i = 0; i < cyclers; ++i)
            stepChildSelection(D_58339c0.at(i).get(), elapsed);
        D_58339c0.lock.unlock();
        floats->components.lock.unlock();
    }

    Object00b46660 *probes = physics->held28.get();
    probes->components.lock.lock();
    probes->requests.lock.lock();
    for (const Entry0139b6b0 *request = probes->requests.begin(), *last = probes->requests.end();
         request != last; ++request) {
        if (request->value) {
            probes->components.pushOwned(request->object);
        } else {
            const int index = probes->components.indexOf(request->object);
            if (index >= 0)
                probes->components.removeUnordered(index);
        }
    }
    probes->requests.clearOwned();
    probes->requests.lock.unlock();
    if (!D_5938c40->unknown1bc) {
        Array01343a80<WindPush00a092d0> pushes;
        const unsigned size = probes->components.size();
        CommandQueue05938c40 *queue = D_5938c40->queue;
        for (unsigned i = 0; i < size; ++i) {
            Object016b6d70 *component = probes->components.at(i);
            if (!component->unknown30)
                continue;
            Object016b85e0 *node = component->node;
            FUN_009f5540(&component->held110, node);
            RigidBodyExt *body = static_cast<RigidBodyExt *>(component->held110.get());
            if (!body || body->unknownac != 1)
                continue;
            const float scaled = component->strength * component->scale;
            const float cutOff = component->cutOff;
            component->flags |= 0x40000;
            const float limited = std::min(scaled, cutOff);
            const float result = cutOff >= 0.0f ? limited : scaled;
            if (result > 0.00001f) {
                /* a copy: its three lanes are read before the first product
                 * (xmm0, xmm2, xmm1 at 0xa0c8ea to 0xa0c8fc) */
                const Float4 offset(component->offset);
                WindPush00a092d0 push;
                push.body = body;
                push.force = scaledBy(component->direction, result);
                push.point = transformPoint(localTransform(node), offset);
                pushes.pushOwned(push);
            }
            component->result = result;
        }
        for (unsigned i = 0; i < pushes.size(); ++i) {
            const WindPush00a092d0 &push = pushes.at(i);
            Object016d0040 command;
            command.name = push.body->name;
            command.force = push.force;
            command.point = push.point;
            queue->push(&command, 1);
            Name name;
            name = push.body->name;
            queueWake(queue, name);
        }
    }
    probes->components.lock.unlock();

    const float passed = D_5938c40->unknown19c;
    if (passed > 0.00001f) {
        Object016b1ac8 *forces = physics->held30.get();
        forces->components.lock.lock();
        forces->fields.lock.lock();
        forces->requests.lock.lock();
        for (const Entry0139b6b0 *request = forces->requests.begin(),
                                 *last = forces->requests.end();
             request != last; ++request) {
            if (request->value) {
                forces->components.pushOwned(request->object);
            } else {
                const int index = forces->components.indexOf(request->object);
                if (index >= 0)
                    forces->components.removeAt(index);
            }
        }
        forces->requests.clearOwned();
        forces->requests.lock.unlock();
        forces->pending.lock.lock();
        for (const Element00a02680 *added = forces->pending.begin(), *last = forces->pending.end();
             added != last; ++added)
            forces->fields.push(*added);
        forces->pending.clearOwned();
        forces->pending.lock.unlock();
        const unsigned fields = forces->fields.size();
        const unsigned size = forces->components.size();
        const float step = passed * 30.0f;
        for (unsigned i = 0; i < fields; ++i) {
            Element00a02680 &field = forces->fields.at(i);
            if (field.delay <= 0.0f) {
                for (unsigned j = 0; j < size; ++j)
                    applyField(field, forces->components.at(j), step);
            }
            field.life -= passed;
            field.delay -= passed;
        }
        for (unsigned i = fields; i > 0; --i) {
            if (forces->fields.at(i - 1).life <= 0.00001f)
                forces->fields.removeAt(i - 1);
        }
        forces->fields.lock.unlock();
        forces->components.lock.unlock();
    }

    Object00b45590 *pushing = physics->held38.get();
    pushing->pushers.lock.lock();
    reorderPushers(pushing);
    pushing->requests.lock.lock();
    for (const Entry0139b6b0 *request = pushing->requests.begin(), *last = pushing->requests.end();
         request != last; ++request) {
        Object016b6c20 *pusher = static_cast<Object016b6c20 *>(request->object.get());
        if (request->value) {
            FUN_00b45600(pushing, pusher);
        } else {
            const int index = pushing->pushers.indexOf(Ref00503fb0<Object016b9108>(pusher));
            if (index >= 0)
                pushing->pushers.removeAt(index);
        }
    }
    pushing->requests.clearOwned();
    pushing->requests.lock.unlock();
    movePushers(pushing);
    pushing->pushers.lock.unlock();

    Object00b46c90 *constraints = physics->held48.get();
    constraints->components.lock.lock();
    reorderConstraints(constraints);
    constraints->requests.lock.lock();
    for (const Entry0139b6b0 *request = constraints->requests.begin(),
                             *last = constraints->requests.end();
         request != last; ++request) {
        Object016b6dc8 *constraint = static_cast<Object016b6dc8 *>(request->object.get());
        if (request->value) {
            updateDepth(constraint);
            addConstraint(constraints, constraint);
        } else {
            for (unsigned i = 0; i < constraints->components.size(); ++i) {
                if (constraints->components.at(i) == constraint) {
                    constraints->components.removeAt(i);
                    break;
                }
            }
        }
    }
    constraints->requests.clearOwned();
    constraints->requests.lock.unlock();
    updateConstraints(constraints);
    constraints->components.lock.unlock();
}
