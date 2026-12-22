/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00cf7fb0.h"
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016be490.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_math.h"

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern const Type00503fb0 *D_5946c48; /* derived name: PhysicsShape's type */

/* derived names: a float's class from its bits (an all-ones exponent with a
 * mantissa is a NaN, without one an infinity), as leaf_00ea20b0.cpp's */
static inline u32 floatBits(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return bits.u;
}

static inline bool isNan(float value)
{
    const u32 bits = floatBits(value);
    return (bits & 0x7f800000) == 0x7f800000 && (bits & 0x7fffff) != 0;
}

static inline bool isInf(float value)
{
    return (floatBits(value) & 0x7fffffff) == 0x7f800000;
}

/* derived names: a shape cast request, 0x80 bytes (`shl rax, 7` at
 * 0xea1a13): the cast's two ends (their w not read), a rotation, tested
 * and not used by the cast, and what the query hands back with its result
 * (+0x30, not traced) */
struct ShapeRequest00ea17a0 { /* derived name */
    Float4 from;              /* +0x0 */
    Float4 to;                /* +0x10 */
    Float4 rotation;          /* +0x20 */
    u8 result[0x80 - 0x30];   /* +0x30 */
};

/* derived names: the requests a shape cast is queued for: the requests at
 * +0x10 and their count at +0x18, the name of what gives the shape (+0x20:
 * a rigid body when the word at +0x24 is set, else a physics shape), and the
 * filter info each query gets (+0x28) */
struct ShapeRequests00ea17a0 { /* derived name */
    u8 unknown0[0x10];
    const ShapeRequest00ea17a0 *requests; /* +0x10 */
    unsigned count;                       /* +0x18 */
    u8 unknown1c[0x20 - 0x1c];
    Name name;       /* +0x20 */
    int isRigidBody; /* +0x24 */
    u32 filterInfo;  /* +0x28 */
};

/* derived names: one shape cast asked for: the request at +0x10, the
 * filter info the query gets (+0x1c), and the shape's name and kind as
 * above */
struct ShapeArgument00ea2770 { /* derived name */
    u8 unknown0[0x10];
    const ShapeRequest00ea17a0 *request; /* +0x10 */
    u8 unknown18[0x1c - 0x18];
    u32 filterInfo;  /* +0x1c */
    Name name;       /* +0x20 */
    int isRigidBody; /* +0x24 */
};

/* derived names: the object's shape casts queued for a batch of requests,
 * where FUN_00ea1330 (leaf_00ea1330.cpp) queues rays. When its physics
 * record (+0x268) has its world (+0x38), the shape is found by its name:
 * that of a rigid body's body in the world, which the query then names, or a
 * physics shape's own. Room is made for all the queries at once, then for
 * each request with no NaN or infinite coordinate one is appended, a
 * reference taken on the shape, and given the body, the shape, the ray from
 * the first end to the second with a w of zero, the world's collision
 * filter, the filter info and the request's address as its user data. Class
 * and method unknown. */
void FUN_00ea17a0(Object016be490 *self, const ShapeRequests00ea17a0 *argument) /* derived name */
{
    if (self->unknown268 == 0) {
        return;
    }
    hknpWorld *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    const hknpBody *body = 0;
    const hknpShape *shape = 0;
    if (argument->isRigidBody != 0) {
        RigidBodyExt *rigidBody = findNamed<RigidBodyExt>(argument->name, D_5946a58);
        if (rigidBody == 0 || rigidBody->body == 0) {
            return;
        }
        const int bodyId = static_cast<const Object00eb2af0 *>(rigidBody->body)->bodyIds[0].value;
        if (bodyId == 0x7fffffff) {
            return;
        }
        body = &world->bodyManager.bodies.data[bodyId];
        shape = body->shape;
    } else {
        Object016b9ba0 *physicsShape = findNamed<Object016b9ba0>(argument->name, D_5946c48);
        if (physicsShape == 0 || physicsShape->link() == 0) {
            return;
        }
        shape = physicsShape->link()->shape28;
    }
    if (shape == 0) {
        return;
    }
    const unsigned count = argument->count;
    if (count == 0) {
        return;
    }
    const ShapeRequest00ea17a0 *requests = argument->requests;
    self->array430.reserve(self->array430.size() + count);
    for (unsigned i = 0; i < count; ++i) {
        const ShapeRequest00ea17a0 &request = requests[i];
        const Float4 &from = request.from;
        if (isNan(from.x) || isNan(from.y) || isNan(from.z) || isInf(from.x) || isInf(from.y) ||
            isInf(from.z)) {
            continue;
        }
        const Float4 &to = request.to;
        if (isNan(to.x) || isNan(to.y) || isNan(to.z) || isInf(to.x) || isInf(to.y) ||
            isInf(to.z)) {
            continue;
        }
        const Float4 &rotation = request.rotation;
        if (isNan(rotation.x) || isNan(rotation.y) || isNan(rotation.z) || isNan(rotation.w) ||
            isInf(rotation.x) || isInf(rotation.y) || isInf(rotation.z) || isInf(rotation.w)) {
            continue;
        }
        const int index = self->array430.add();
        hknpShapeCastQuery &query = self->array430.at(index);
        shape->addReference();
        query.body = body;
        query.shape = shape;
        query.ray.setEndPoints(loadXYZ_0(&from.x), loadXYZ_0(&to.x));
        query.filter = world->modifierManager->collisionFilter;
        query.filterData.collisionFilterInfo = argument->filterInfo;
        query.filterData.userData = reinterpret_cast<u64>(&request);
    }
}

/* derived names: one shape cast queued, as FUN_00ea17a0's each, the ends
 * tested before the shape is looked for and the request's rotation not
 * tested; its user data the address of the request's result. Class and
 * method unknown. */
void FUN_00ea2770(Object016be490 *self, const ShapeArgument00ea2770 *argument) /* derived name */
{
    if (self->unknown268 == 0) {
        return;
    }
    hknpWorld *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    /* the request read again after the append (0xea2a8a) and after the ray is
     * stored (0xea2b50) */
    if (isNan(argument->request->from.x) || isNan(argument->request->from.y) ||
        isNan(argument->request->from.z) || isInf(argument->request->from.x) ||
        isInf(argument->request->from.y) || isInf(argument->request->from.z)) {
        return;
    }
    if (isNan(argument->request->to.x) || isNan(argument->request->to.y) ||
        isNan(argument->request->to.z) || isInf(argument->request->to.x) ||
        isInf(argument->request->to.y) || isInf(argument->request->to.z)) {
        return;
    }
    const hknpBody *body = 0;
    const hknpShape *shape = 0;
    if (argument->isRigidBody != 0) {
        RigidBodyExt *rigidBody = findNamed<RigidBodyExt>(argument->name, D_5946a58);
        if (rigidBody == 0 || rigidBody->body == 0) {
            return;
        }
        const int bodyId = static_cast<const Object00eb2af0 *>(rigidBody->body)->bodyIds[0].value;
        if (bodyId == 0x7fffffff) {
            return;
        }
        body = &world->bodyManager.bodies.data[bodyId];
        shape = body->shape;
    } else {
        Object016b9ba0 *physicsShape = findNamed<Object016b9ba0>(argument->name, D_5946c48);
        if (physicsShape == 0 || physicsShape->link() == 0) {
            return;
        }
        shape = physicsShape->link()->shape28;
    }
    if (shape == 0) {
        return;
    }
    const int index = self->array478.add();
    hknpShapeCastQuery &query = self->array478.at(index);
    shape->addReference();
    query.body = body;
    query.shape = shape;
    query.ray.setEndPoints(loadXYZ_0(&argument->request->from.x),
                           loadXYZ_0(&argument->request->to.x));
    query.filter = world->modifierManager->collisionFilter;
    query.filterData.collisionFilterInfo = argument->filterInfo;
    query.filterData.userData = reinterpret_cast<u64>(argument->request->result);
}
