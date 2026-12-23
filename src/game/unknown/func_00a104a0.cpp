/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array058339c0.h"
#include "tlg_game_event00a104a0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b1bf0.h"
#include "tlg_game_object016b6c20.h"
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

/* derived name: a point given in a node's space taken through the node's
 * matrix */
static inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4 &point)
{
    const Float4A *m = matrix.rows;
    return Float4(point.x * m[0][0] + point.y * m[1][0] + point.z * m[2][0] + m[3][0],
                  point.x * m[0][1] + point.y * m[1][1] + point.z * m[2][1] + m[3][1],
                  point.x * m[0][2] + point.y * m[1][2] + point.z * m[2][2] + m[3][2], 1.0f);
}

/* derived name: the command of kind 7 queued for a body a force was given to
 * (0xa0cc52 to 0xa0cd53 after the wind's, once more after a force field's) */
static inline void wakeBody(CommandQueue05938c40 *queue, const RigidBodyExt *body)
{
    Name name;
    name = body->name;
    queue->lock.lock();
    queue->push<Object016cb870>(name);
    queue->lock.unlock();
}

/* derived name: v made of unit length, or `fallback` where it is shorter
 * than 0.00001, its w kept: twice in FUN_00a092d0 (0xa0bc9e, 0xa0bd7b) and
 * once in FUN_0051de70 over a zero vector */
template <class V> static inline Float4 directionOr(const V &direction, const Vector4 &fallback)
{
    const Vector4 v(direction);
    const float length = lengthOf(v.floats());
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 quotient = _mm_div_ps(v.v, length < 0.00001f ? _mm_set1_ps(1.0f) : lengths);
    const Vec4 &unit = length < 0.00001f ? fallback.v : quotient;
    return Float4(lane(unit, 0), lane(unit, 1), lane(unit, 2), lane(v.v, 3));
}

/* derived name: from one value to another along a cubic that starts and ends
 * flat, `t` from 0 to 1 (0xa0bf7a to 0xa0bfb2, twice) */
static inline float ease(float from, float to, float t)
{
    return from + (2.0f * t * (from - to) + 3.0f * (to - from)) * (t * t);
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
        const float low = std::min(range[0], range[1]);
        const float high = std::max(low, range[1]);
        if (high + low > 0.00001f && high - low > 0.0001f) {
            const float angle = high + (low - high) * (rand() / (float)RAND_MAX);
            const Float4A around = component->twistAxis();
            axis = FUN_01343bb0(axis, Object00206a90(around.x, around.y, around.z, angle).rotation);
        }
        component->stabilizeAxisLocalNormalized =
            directionOr(axis, Vector4(0.0f, 1.0f, 0.0f, 0.0f));
        component->unknown1a0 =
            directionOr(component->alignAxisLocal, Vector4(0.0f, 1.0f, 0.0f, 0.0f));
        component->Object016b9108::flags = 0;
    }
    component->saved = 1;
    component->savedAngularDamping = body->angularDamping;
    component->savedGravityFactor = body->gravityFactor;
    if (inside) {
        const float depth = component->depth - component->radius;
        const float line = -component->waterLineYOffset;
        const float reach = component->size * 0.5f - component->waterLineYOffset;
        float ratio = 0.0f;
        if (depth >= -reach)
            ratio = depth > reach ? 1.0f : (reach + depth) / (reach + reach);
        component->state.size = component->size;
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

/* derived name: the physics' extensions brought up to date before the step
 * (FUN_01334f20 hands the game's on): the messages to the physics first,
 * each to the handler of its name, then list by list under the list's lock:
 * the requests to add or remove a component, then the components. */
// NONMATCHING: written to 0xa0ce12 (the messages, the lists at +0x50 and
// +0x10, the floating bodies at +0x20, the array at 0x58339c0, the wind
// probes at +0x28), 15,103 bytes of 29,129: 3,072 of that part's 3,116
// instructions aligned. Left in it: registers and spills under the unwritten
// parts' pressure (the vector of ones kept in a register, 0xa0bd05); the
// force command's name kept over the append's call (0xa0cd53), read again
// here. Left to write: the timed force fields (+0x30), the components pushed
// after the step (+0x38) and those at +0x48.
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
        if (!own)
            continue;
        RigidBodyExt *previous = bodies->attached.at(i).body.get();
        if (!previous)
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
            floats->components.push(Ref00503fb0<Object016b6d10>(component));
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
                WindPush00a092d0 push;
                push.body = body;
                push.force =
                    Float4(component->direction.x * result, component->direction.y * result,
                           component->direction.z * result, component->direction.w);
                push.point = transformPoint(localTransform(node), component->offset);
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
            wakeBody(queue, push.body);
        }
    }
    probes->components.lock.unlock();
}
