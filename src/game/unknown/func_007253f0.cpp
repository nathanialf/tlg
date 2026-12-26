/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_animassoctransitcontext.h"
#include "tlg_game_array.h"
#include "tlg_game_bodyparams00726d00.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_charactersensorext.h"
#include "tlg_game_clamp.h"
#include "tlg_game_commandtable0135f060.h"
#include "tlg_game_direction.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_ground003cc8f0.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_named008eba90.h"
#include "tlg_game_namedobject00726360.h"
#include "tlg_game_object007ac460.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object013544e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object014068b0.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016abe10.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016adec8.h"
#include "tlg_game_object016b9f78.h"
#include "tlg_game_object016b9fe8.h"
#include "tlg_game_object016ba0e8.h"
#include "tlg_game_object016c70f8.h"
#include "tlg_game_object016c7cb8.h"
#include "tlg_game_object016ce938.h"
#include "tlg_game_object016d21d8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_physicsshape.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_query01345900.h"
#include "tlg_game_rdnode.h"
#include "tlg_game_rig00ca30a0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_scopedlock059458a4.h"
#include "tlg_game_segment0135ead0.h"
#include "tlg_game_step007755e0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: whether a segment's query hit something that counts: a fraction within [0, 1] and
 * an object with its int at +0x30 set (0x72227c to 0x7222a6), as leaf_002e9a20.cpp asks it */
static inline bool isHit(const Member013455b0 &segment)
{
    const float fraction = segment.record20.unknown10;
    if (fraction < 0.0f || fraction > 1.0f)
        return false;
    const Holder0134af20 *holder =
        static_cast<const Holder0134af20 *>(segment.record20.unknown78.get());
    return holder && holder->unknown30 != 0;
}

/* derived names: a segment handed to the world's scene in a request of its own, under the scene's
 * reader count, and what the scene leaves in the request copied back into it: what FUN_0136abc0
 * does with each of its members (leaf_0136abc0.cpp), here with 1 as the request's second int. The
 * detector is handed over whole: what it looks for is read behind the request's making (0x72213f). A
 * body of its own: the request ends behind the copy (its reference is released at 0x7221b7, the
 * segment's at 0x7227d3) and its slot serves again (0x7226d0) */
static inline void queryScene(Member013455b0 *segment,
                              const Object016cb318 &detector) /* derived name */
{
    Object01345900 request;
    request.unknown4 = 1;
    request.unknown0 = detector.filter();
    request.member10.rotation0 = segment->rotation0;
    request.member10.rotation10 = segment->rotation10;
    request.member10.record20 = segment->record20;
    request.member10.unknowna0 = segment->unknowna0;
    CommandQueue05938c40 *scene = D_5938c40->queue;
    scene->lockRead();
    scene->query(&request);
    scene->unlockRead();
    segment->record20 = request.member10.record20;
}

/* derived names: FUN_007253f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
/* the names FUN_00719c40 gives the controller's two own writers: 7 and 5 characters (the
 * lengths handed to Name's making, 0x71a59c and 0x71a707) */
extern const char D_15b64a0[8];
extern const char D_15b9838[6];

Name D_5816dd0(D_15cb5dd, false);
Name D_5816dd4(D_15cb5e6, false);

extern Name D_5826494;                /* derived name: a message's kind (func_00a04340.cpp) */
extern const Type00503fb0 *D_581cb60; /* derived name: Volume's type (regs) */
extern const Type00503fb0 *D_5946a58; /* RigidBodyExt's registered type */
extern Type00503fb0 *D_5948b00;       /* SceneRoot's registered type */
extern const Type00503fb0 *D_5946cc8; /* PhysicsShapeCapsule's registered type */
extern const Type00503fb0 *D_5946d70; /* PhysicsShapeSphere's registered type */
extern const Type00503fb0 *D_58143e0; /* CharacterControllerExt's registered type */
/* derived name: the name of the marker that gives the proxy its state (func_007606f0.cpp) */
extern Name D_581736c;
/* derived name: the proxy states' names (set by FUN_00ad9d20, leaf_00ad9d20.cpp) */
extern Object016ce938 *D_582d990;
extern Type00503fb0
    *D_5947508; /* RdNodePropertyWriter's registered type, as leaf_00d15970.cpp has it */

/* derived name: a new writer, the making as its own inline function (the name's temporary ends inside
 * it, as makeSensor002dab30()'s): the three names of 0x71a358, 0x71a4d5 and 0x71a63c stand in stack slots
 * that other objects use as well */
static inline Object016d21d8 *makeNodePropertyWriter()
{
    return static_cast<Object016d21d8 *>(FUN_00cbc5a0(D_5945a38, D_5947508, Name(), 0));
}

extern Type00503fb0
    *D_5947510; /* RagdollController's registered type, as leaf_00d15970.cpp has it */

/* derived names: what the step does behind the dynamics, each handed the character and the step's record
 * (0x723ebe to 0x723eed, 0x724054 to 0x72416f). Not written; what they return was not read */
void FUN_00b07b90(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00b08b70(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00742080(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00728510(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00728ac0(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00759ff0(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00729f90(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_0072e720(Object016ac7c8 *self, Start00774760 *step); /* FUN_00719c40 hands it its own */
void FUN_00729190(Object016ac7c8 *self, Pose0077bac0 *step);

/* derived names: called by the step's first half (0x71f8c2; the address stored at 0x71fe84). Not
 * written; what the second takes was not read */
void FUN_00b073e0(Object016ac7c8 *self, Pose0077bac0 *step);
void FUN_00726050();

/* derived name: leaf_01368190.cpp */
void FUN_01368190(Float4 *out, const Float4A &rotation, const Float4 &centre, const Float4 &point,
                  float radius, float halfHeight, float margin);

/* derived name: the transit's context told which association is the target now and how long the
 * step took (leaf_01367c70.cpp; called by FUN_00719c40 at 0x71b7c5) */
void FUN_01367c70(AnimAssocTransitContext *context, Object016b9108 *target, float duration);

/* a sensor's shape set from an association's FrontSensor fields (leaf_0075f0b0.cpp; called by
 * FUN_00719c40 at 0x71b7fd) */
void FUN_0075ee90(const Source0075ee90 *source, PhysicsShape *self, float scale, float second,
                  float third);

/* derived names: what "IsResetRequest" and "IsReleaseRequestAllSensor" ask for (0x7249c5, 0x7249e0). Not written */
void FUN_007196a0(Object016ac7c8 *self);
void FUN_00733470(Object016ac7c8 *self);

/* what FUN_00719c40 hands the character and the step's record to behind slot 8 of the dynamics
 * (0x71c4f0 to 0x71c4fb). Not written; INFERRED from that one call: the two parameters, and that
 * nothing is returned (rax is written over at 0x71c500) */
void FUN_00b04920(Object016ac7c8 *self, Start00774760 *step); /* derived name */

/* what FUN_00719c40 hands the character and the step's record to behind the condor's places
 * (0x71e0db to 0x71e0ed). Not written; INFERRED from that one call, as the one above */
void FUN_0073ea20(Object016ac7c8 *self, Start00774760 *step); /* derived name */

Quaternion FUN_00725d60(const Quaternion &rotation, const Object0136b6f0 *limits);
void FUN_00725f00(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  void *owner);

extern const Type00503fb0
    *D_5946918;                 /* derived name: the snooper's type (tlg_game_object00cf14d0.h) */
extern Type00503fb0 *D_5947a50; /* derived name: RagdollDriver's registered type (regs.txt) */
extern Type00503fb0 *D_58188a0; /* derived name: RagdollConstraintController's type (regs.txt) */
extern Type00503fb0 *D_5818de0; /* derived name: RagdollRootPenetrationSolver's type (regs.txt) */
extern Type00503fb0
    *D_5947f10; /* derived name: RagdollPenetrationSolver's registered type (regs.txt) */
/* ProxyDebugMesh's registered type, as leaf_007609e0.cpp has it: FUN_00719c40 asks the node's
 * components for it (0x71b3e0) */
extern Type00503fb0 *D_5817460;

int FUN_0075d750(Object016b85e0 *node, const Array05943280<Name> *names,
                 int skipMarked); /* derived name (leaf_0075d750.cpp) */

/* derived names: not written yet; what each is handed is read at its call in FUN_00719c40: the
 * parameters gathered and their count (0x71e5c2 to 0x71e5e2), their table (0x71e5e7), the step
 * alone (0x71e600) */
void FUN_007275d0(Object016ac7c8 *self, Start00774760 *step, Object016cb958 **params,
                  unsigned count);
void FUN_0072d3d0(Object016ac7c8 *self, Start00774760 *step,
                  NameTable<BodyParams00726d00, 16> *byName);
void FUN_00b01310(Object016ac7c8 *self, Start00774760 *step);

/* derived name: not written yet; the two ints are flags (ecx and r8d, each 0 or 1: 0x71e768 to
 * 0x71e7b9) */
void FUN_00b06810(Object016ac7c8 *self, Start00774760 *step, const Quaternion *rotation, int first,
                  int second);

/* derived names: the segment from `from` to `to` set with each end pulled in by the shape's radius
 * along it. The step holds the body twice in line, for two drawers over the same ends (0x721c73 to
 * 0x721e4a and 0x721e4f to 0x721fa8: the length's test is made again, 0x721cec and 0x721e76).
 * FUN_00725f00 and FUN_01367e50 below hold the same body with their own owner and last int */
static inline void setPulledSegment(Object016cb318 *drawer, const Float4 &from, const Float4 &to,
                                    int kind, void *owner, int unknown2) /* derived name */
{
    const float dx = to.x - from.x;
    const float dy = to.y - from.y;
    const float dz = to.z - from.z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to.w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from.x + ox, from.y + oy, from.z + oz, from.w),
               Float4A(to.x - ox, to.y - oy, to.z - oz, to.w), kind, owner, unknown2);
}

void FUN_01367e50(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  int unknown2); /* derived name */

/* derived name: the character's step, under the lock at +0xad0. Without a time or an active node
 * only the queue at +0xb40 is emptied (0x720610 to 0x720647). READ and written to 0x721fc2: the
 * three flag properties the step changes by name, listed with the object (0x720651 to 0x720710);
 * the node's model and the first association of the clip its CharacterAnimationExt plays, each
 * tested (0x720714 to 0x72084b); a node made inactive leaves here (0x720859); the object at
 * +0x14d0 put back, then stepped; the step's record (0x720954 to 0x720aa3); the messages of the
 * queue at +0xb40, each listed, then sorted by whom its second name names: the rigid body, the
 * object at +0xb38, or a component of the node (0x720ed0 to 0x721315); those of the queue at
 * +0xb48, each listed too, which add a volume to the character's, take one off, or name an object
 * of its table (0x72131b to 0x7219f1); the place the fall detector has under the character looked
 * at once more, from above it to below it (0x721fc2 to 0x722230). */
// NONMATCHING: written whole, 0x7204d0 to 0x724a85. The arrays of messages are destroyed by calls here, in line
// in the base (0x7246c6 to 0x7249b1).
/* derived name: a rotation made unit, the unit rotation where its squared length is no more than the
 * epsilon's square (leaf_00764ff0.cpp has the same); two sites, 0x7242a0 to 0x724348 and 0x724437 to
 * 0x7244df, the unit rotation this file's VECTOR_W (0x72432c, 0x7244c3) */
static inline Float4A normalized(const Float4A &q) /* derived name */
{
    const float lengthSquared = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(q.x * scale, q.y * scale, q.z * scale, q.w * scale);
    }
    return Float4A(VECTOR_W);
}

/* a child put under a node with the world's write lock held, as leaf_00466420.cpp and
 * leaf_00b5bc90.cpp have it (the rowed FUN_00466420 and FUN_00b5bc90 call theirs): the child is
 * read before the lock is taken (`mov rsi, [r13+0xb38]`, 0x719f91, ahead of `call 0xd8f040`,
 * 0x719f9f) */
static inline void addLocked(Object016b85e0 *node, Object016b9108 *child) /* derived name */
{
    D_5938c40->world->lockWrite();
    node->addChild(child);
    D_5938c40->world->unlockWrite();
}

/* every entry of a debug geometry's table handed to FUN_002049f0 with one command, as close() and
 * the class's destructor hand theirs with the command 2 (tlg_game_object013d35e0.h,
 * leaf_00204320.cpp): four sites in FUN_00719c40, the commands 0 and 1 for each of two geometries
 * (0x71b5d0, 0x71b610, 0x71b670, 0x71b6b0) */
static inline void commandAll(Object016a76f8 *geometry, int kind) /* derived name */
{
    for (int i = 0; i < 0x80; ++i)
        for (Table01343090::Entry *entry = geometry->table.buckets[i]; entry; entry = entry->next)
            FUN_002049f0(kind, false, entry->key, entry->value);
}

/* derived name: the slot ahead of the step's first half (its word stands at 0x16ac850; no direct
 * call reaches it), under the lock at +0xad0. Without a time it does nothing (0x719d90). READ and
 * written to 0x719f74: the node's model and its child of the model's kind where the node is of the
 * model's type (0x719ded to 0x719e05), its animation (0x719e1a to 0x719ead; kept only where one is
 * found, as the step keeps it), the snooper's first request kept with what it was the time before
 * (0x719efa to 0x719f6d). The node is asked for its snooper whether or not there is a node
 * (0x719e7a joins at 0x719ee9, ahead of 0x719f01). To 0x71a0ef: the object at +0xb38 put under the
 * node where it is under another, a mass asked for given to the body, the four nodes of the
 * character's own put under its node. */
// NONMATCHING: written whole, 0x719c40 to 0x71f1f8.
// The two names' second argument is `false`: the zero in ecx where
// each name is made (0x71a5a1, 0x71a70c). The driver's elements are made with an aligned 16-byte
// store where the base's is unaligned (0x71abce).
void Object016ac7c8::FUN_00719c40(float elapsed)
{
    ScopedLock059458a4 guard(lockad0);
    if (fabsf(elapsed) < 0.00001f)
        return;
    Object016b85e0 *holder = node;
    Object016d2178 *child = 0; /* derived name: the node's ragdoll */
    CharacterAnimationExt *animation = 0;
    Object016b7e70 *pose = 0; /* derived name: the animation's pose */
    /* what the animation holds at +0x98, null where the node has none: kept beside the component
     * (the base's [rsp + 0x80]) and tested at 0x71b27b */
    const Transforms00beee10 *unknown98 = 0;
    Model0148a5e0 *model = 0;
    Object016b8c98 *character = 0; /* derived name: the node as its model's class */
    /* two answers tested together at 0x71b26a: that the node is of the model's type (the base's
     * [rsp + 0x90]: 1 at 0x719e08, 0 at 0x719de1 and 0x719e8a) and that there is a node (r12b: 1 at
     * 0x719eaa, 0 at 0x719e7c), joined by the 8-bit `and` at 0x71b272. The node is tested once
     * (0x719d9a), as in FUN_007204d0 */
    bool hasModel = false;
    bool hasNode = false;
    if (holder) {
        hasNode = true;
        if (holder->isKindOf(D_59453d8)) {
            character = static_cast<Object016b8c98 *>(holder);
            model = FUN_00ca2f80(holder);
            child = FUN_00ca30a0(holder);
            hasModel = true;
        }
        /* 0x719eb7 to 0x719ecd: the component kept, and the address of its pose (+0xa0) beside it */
        if (CharacterAnimationExt *found =
                static_cast<CharacterAnimationExt *>(holder->component(D_57db090))) {
            animation = found;
            unknown98 = found->unknown98;
            pose = &found->unknowna0;
        }
    }
    unknownb6c = unknownb68;
    const Object00cf14d0 *snooper = /* derived name */
        static_cast<Object00cf14d0 *>(holder->component(D_5946918));
    unknownb68 = snooper ? snooper->requests4c & 1 : 1;
    /* 0x719f74 to 0x71a02c: taken out of the node it is under (FUN_00c5a160), then added to this
     * one under the world's write lock */
    if (OverlapSensorExt->node != holder) {
        FUN_00c5a160(OverlapSensorExt);
        addLocked(holder, OverlapSensorExt);
    }
    /* 0x71a02c to 0x71a08f: none is asked where it is below zero (`ja` at 0x71a03d: whatever is
     * not below zero is given); read again behind the body's stores (0x71a070) */
    if (!(RequestColliderMass < 0.0f)) {
        bodyc00.get()->setMass(RequestColliderMass);
        unknownbf4 = RequestColliderMass;
        RequestColliderMass = -1.0f;
    }
    /* 0x71a08f to 0x71a0ef */
    if (!Entity.get()->parent)
        FUN_00c55dd0(Entity.get(), holder, 0);
    if (!entitye78.get()->parent)
        FUN_00c55dd0(entitye78.get(), holder, 0);
    if (!entity12b8.get()->parent)
        FUN_00c55dd0(entity12b8.get(), holder, 0);
    if (!entity1490.get()->parent)
        FUN_00c55dd0(entity1490.get(), holder, 0);
    /* derived name: the ragdoll the step is handed to: null (0x71a0ef), the node's where it has one
     * (0x71a106, 0x71a116); kept to the step's end (0x71b2b3) and read there alone (0x71e7cf) */
    Object016d2178 *driven = 0;
    /* 0x71a0f1 to 0x71a11c: the ragdoll, the animation's pose, then what the ragdoll holds at
     * +0x258 */
    if (child) {
        driven = child;
        if (pose && child->held258.get()) {
            /* 0x71a122 to 0x71a17e: the ragdoll's RagdollController, the walk in line under the readers' count */
            Object016b9f78 *controller = /* derived name */
                static_cast<Object016b9f78 *>(child->componentInLine(D_5947510));
            if (controller && !controller->unknown34) {
                /* 0x71a1aa to 0x71a314: one writer's place for each RdNode, the count read once (0x71a1aa) */
                const unsigned count = child->rdNodes().size();
                controller->writers().setSize(count);
                /* 0x71a316 on: the index signed (`movsxd r14, r12d`, 0x71a36f), the count read again (0x71a316) */
                for (int i = 0; i < child->rdNodes().size(); ++i) {
                    Object016d21d8 *writer = makeNodePropertyWriter(); /* derived name */
                    writer->boneName = child->rdNodes().at(i).get()->boneName;
                    controller->writers().slot(i).set(writer);
                }
                /* 0x71a4bd to 0x71a621: the controller's own writer made (the slot's address ahead of the
             * call, 0x71a4e0), read back out of its slot (0x71a58a) and named */
                controller->ragdollPropertyWriter.set(makeNodePropertyWriter());
                controller->ragdollPropertyWriter.get()->boneName = Name(D_15b64a0, false);
                /* 0x71a621 on: the debug writer, the same (0x71a647, 0x71a6f5) */
                controller->debugPropertyWriter.set(makeNodePropertyWriter());
                controller->debugPropertyWriter.get()->boneName = Name(D_15b9838, false);
                /* 0x71a78c to 0x71a94b: the controller marked (0x71a794); the node read again out of
             * the object (0x71a79c) and its snooper found by the walk in line (0x71a7a9 to
             * 0x71a801): the character's four bodies, its entities' and the ragdoll's entered */
                controller->unknown34 = 1;
                if (Object016b85e0 *owner = node) { /* derived name */
                    if (Object00cf14d0 *bodies =    /* derived name */
                        static_cast<Object00cf14d0 *>(owner->componentInLine(D_5946918))) {
                        FUN_00b01ae0(this, bodies);
                        FUN_007267f0(this, bodies);
                        FUN_00b00e00(this, bodies);
                        for (const Ref00503fb0<Object016b85e0> *entry = entitiesec0.begin(),
                                                               *last = entitiesec0.end();
                             entry != last; ++entry)
                            FUN_00cf0e60(bodies, entry->get(), 0);
                        if (owner->isKindOf(D_59453d8)) {
                            if (Object016d2178 *ragdoll = FUN_00ca30a0(owner)) {
                                FUN_00cf0e60(bodies, ragdoll, 1);
                                ragdoll->held4b0.set(bodies);
                            }
                        }
                    }
                }
            }
            /* 0x71a94b to 0x71aafb: the ragdoll's RagdollDriver by the walk in line. The animation is
         * kept (0x71a9ce); the first pose is made over the model's own placements where the ragdoll
         * holds a model (0x71a9d2 to 0x71aa08), the second over the ragdoll's, brought up to date
         * (0x71aa0d to 0x71aaf6: FUN_00c13b80 in line, its mode 2). Inferred: the object at +0x258
         * is the model (its +0x250 read as the transforms, 0x71a9de) */
            Object016b9fe8 *driver = /* derived name */
                static_cast<Object016b9fe8 *>(child->componentInLine(D_5947a50));
            if (driver && !driver->unknown34) {
                driver->animation = pose;
                const Entry00c14000 *placements = 0; /* derived name */
                if (Model0148a5e0 *owned = child->held258.get())
                    placements = owned->transforms->entries;
                FUN_00c13b80(&driver->unknown50, &child->values2e8, placements != 0, placements, 0);
                FUN_00c13b80(&driver->unknowna8, &child->values300, 2,
                             currentPlacements(&child->unknown410), 0);
                /* 0x71aafe to 0x71ad00: a record and a reset count for each RdNode, the count read
             * once (0x71aafe); each array sized through its owner (slots 5 and 4: 0x71ab66,
             * 0x71ab7e; 0x71ac90, 0x71aca8), every record then set again as it is made (0x71ac0f
             * to 0x71ac1e) and every count cleared (0x71aceb), the array's size read at each turn
             * (0x71ac24, 0x71acf2); then the driver's mark (0x71ad00) */
                const unsigned count = child->rdNodes().size();
                driver->unknown138.setSizeOwned(count);
                for (unsigned i = 0; i < driver->unknown138.size(); ++i)
                    driver->unknown138[i] = Entry016b9fe8();
                driver->rigidBodyResetCount.setSizeOwned(count);
                for (unsigned i = 0; i < driver->rigidBodyResetCount.size(); ++i)
                    driver->rigidBodyResetCount[i] = 0;
                driver->unknown34 = 1;
            }
            /* 0x71ad08 to 0x71af0f: the ragdoll's RagdollPenetrationSolver by the walk in line: a
         * word for each of the ragdoll's parentIndices, cleared (0x71ad90 to 0x71ae33, the count
         * read once, 0x71ad8a), a query of the scene made for each (new[], 0x71ae35 to 0x71ae7d),
         * room for one sample for each Constraint (0x71ae84 to 0x71af00), the mark (0x71af07) */
            Object016ba0e8 *solver = /* derived name */
                static_cast<Object016ba0e8 *>(child->componentInLine(D_5947f10));
            if (solver && !solver->unknown34) {
                const unsigned count = child->parentIndices.size();
                solver->array50.setSizeOwned(count);
                for (unsigned i = 0; i < solver->array50.size(); ++i)
                    solver->array50[i] = 0;
                solver->elements = new Member013455b0[count];
                solver->samples.clearOwned(child->Constraint.size());
                solver->unknown34 = 1;
            }
            /* 0x71af14 to 0x71af94: the ragdoll's RagdollConstraintController by the walk in line: the
         * node as its model's class (0x71af85), the animation (0x71af89), the mark (0x71af8d).
         * Looked for whether a penetration solver was found or not (`je 0x71af0f` at 0x71ad74 and
         * `jne 0x71af0f` at 0x71ad7f, the walk at 0x71af14) */
            Object007ac460 *constraints = /* derived name */
                static_cast<Object007ac460 *>(child->componentInLine(D_58188a0));
            if (constraints && !constraints->unknown34) {
                constraints->character = character;
                constraints->unknown48 = pose;
                constraints->unknown34 = 1;
            }
            /* 0x71af94 to 0x71b098: the ragdoll's RagdollRootPenetrationSolver by the walk in line:
         * the node as its model's class (0x71b00c), THE MARK FIRST (0x71b010), the RdNodes' count
         * (0x71b025), a query of the scene made for each (new[], 0x71b030 to 0x71b073), a word for
         * each (0x71b07a to 0x71b091: the count read again out of the solver, 0x71b068) */
            Object016adec8 *root = /* derived name */
                static_cast<Object016adec8 *>(child->componentInLine(D_5818de0));
            if (root && !root->unknown34) {
                root->character = character;
                root->unknown34 = 1;
                root->unknown328 = child->rdNodes().size();
                root->elements = new Member013455b0[root->unknown328];
                root->block320 = new int[root->unknown328];
            }
            /* 0x71b098 to 0x71b25b: the character's own pose (+0x1aa0) made again over the animation's
         * where their counts differ (0x71b0ac): emptied (reset() in line, 0x71b0b9 to 0x71b150);
         * the animation's first table brought up to date (0x71b15b to 0x71b1a1: each entry marked
         * 1 handed to FUN_00c140b0, the count read at each turn, 0x71b196); and where it has such
         * a table (0x71b1bf) its entries copied in as FUN_00c13b80 does in its mode 1 (in line,
         * 0x71b1c8 to 0x71b246) */
            if (pose->count != unknown1aa0.count) {
                unknown1aa0.reset();
                if (!pose->first) {
                    for (unsigned i = 0; i < pose->count; ++i) {
                        if (pose->marks[i] & 1) {
                            FUN_00c140b0(pose, i);
                            pose->marks[i] &= ~1;
                        }
                    }
                    pose->first = 1;
                }
                if (const Entry00c14000 *entries = pose->entries38)
                    FUN_00c13b80(&unknown1aa0, &pose->parents, 1, entries, 0);
            }
        }
    }
    /* 0x71b25b to 0x71b2a6: one condition, its other way 0x71e810: the model (0x71b25b), the two
     * answers kept as bytes, joined (0x71b26a to 0x71b275; the type's is loaded first), what the
     * animation holds at +0x98 (0x71b27b), bit 0 of the node's word at +0x24 (0x71b28a) and a mass
     * that is not at or under 0.00001 (`vucomiss` with the constant first, then `jae` out:
     * 0x71b295 to 0x71b2a6) */
    if (model && hasModel && hasNode && unknown98 && (holder->unknown24 & 1) &&
        !(mass <= 0.00001f)) {
        /* 0x71b2ac to 0x71b344: the commands' turn and move put back to this file's VECTOR_W, each
         * from both its 64-bit halves as four words (0x71b2db to 0x71b338), then the two vectors at
         * +0x1310 in one 32-byte store (0x71b344) */
        commandsRotation.xyzw = Float4A(VECTOR_W);
        commandsPosition = Float4A(VECTOR_W);
        unknown1310 = Float4A(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
        unknown1320 = Float4A(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f);
        /* 0x71b34d: the record at +0x1330 emptied; 0x71b352 to 0x71b3d6: the reference at +0xc10
         * exchanged with null and let go */
        record1330.reset();
        unknownc10.clear();
        /* 0x71b3db to 0x71b5a3: where the node has no component of the type D_5817460 (the walk in
         * line under the readers' count, 0x71b3e7 to 0x71b43d), the two objects at +0xadd0 and
         * +0xadd8 are put under it, each under the world's write lock (0x71b45b to 0x71b4f7,
         * 0x71b4fc to 0x71b59e), each read ahead of its lock's call (0x71b462, 0x71b503) */
        if (!holder->componentInLine(D_5817460)) {
            addLocked(holder, unknownadd0);
            addLocked(holder, unknownadd8);
        }
        /* 0x71b5a3 to 0x71b6e8: each one's layer set again (0x71b5aa to 0x71b5c2, 0x71b64b to
         * 0x71b663), then every entry of its table handed on with the command 0 and with the
         * command 1; the member is read anew for each of the three (0x71b5a3, 0x71b5c5, 0x71b605;
         * 0x71b648, 0x71b666, 0x71b6a5) */
        unknownadd0->resetLayer();
        commandAll(unknownadd0, 0);
        commandAll(unknownadd0, 1);
        unknownadd8->resetLayer();
        commandAll(unknownadd8, 0);
        commandAll(unknownadd8, 1);
        /* 0x71b6e8 to 0x71b7ca: the animation's clip (0x71b6f2) and, where it holds any, its
         * first association (0x71b710, 0x71b72c to 0x71b738: as FUN_0071f220 reads them); the
         * proxy's state is the association's (0x71b755) or, where the animation holds a marker
         * named D_581736c (0x71b759 to 0x71b785: the count read once; the index a 32-bit counter
         * sign-extended at its use, `movsxd rdi, edx` at 0x71b775, as at() takes an int, and
         * counted up in 32 bits under an unsigned compare, `inc edx; cmp edx, eax; jb`), what the
         * proxy states' names answer for that marker's argument (0x71b789 to 0x71b7ac); then the
         * transit's context is told the association (0x71b7b2 to 0x71b7c5: its address, the
         * association, and a float out of a 16-byte slot of the frame, [rsp + 0xc0]). INFERRED:
         * the element type of the animation's markers (the registered AnimationMarker, by its
         * names at +0x34 and +0x38); that the float is the step's time (its store into the slot
         * was not read). The state is declared ahead of the clip's test and is zero where
         * there is no association: the three ways round it (0x71b708, 0x71b726, 0x71b74a) join
         * at 0x71b808 with zero in eax, kept at [rsp + 0x30] (0x71b80b) for its reader at
         * 0x71bd28 */
        int state = 0;
        AnimationAssociationData *association = 0;
        bool associated = false; /* derived name */
        CustomAnimationClip *clip = animation->customAnimationClip.get();
        if (clip && clip->animationAssociationDatas.size()) {
            association = clip->animationAssociationDatas[0].get();
            if (association) {
                state = association->proxyState;
                const unsigned count = animation->markers.size();
                for (unsigned i = 0; i < count; i++) {
                    const Object016b7c98 *marker = animation->markers.at(i).get();
                    if (marker->marker == D_581736c) {
                        state = D_582d990->find(marker->eventArg.string());
                        break;
                    }
                }
                FUN_01367c70(&transitContext, association, elapsed);
                /* 0x71b7d2: `mov al, 1`, kept at [rsp + 0x48] for its reader at 0x71c0b4; zero on
                 * the three ways round the association (0x71b6fb, 0x71b71c, 0x71b73d) */
                associated = true;
                /* 0x71b7ca to 0x71b802: where the registered IsAllowShapeParameterUpdate is set,
                 * the sensor's shape (the OverlapSensorExt's, +0x68 read at 0x71b7f1) takes the
                 * association's FrontSensor fields, each factor 1.0 (the call at 0x71b7fd) */
                if (IsAllowShapeParameterUpdate)
                    FUN_0075ee90(&association->FrontSensor, OverlapSensorExt->PhysicsShape.get(),
                                 1.0f, 1.0f, 1.0f);
            }
        }
        /* 0x71b802 to 0x71b8bd: the markers' table by name emptied in line (the three ways round
         * the association join here, at 0x71b808: 0x71b708, 0x71b726, 0x71b74a): each entry's
         * array destroyed and freed where it has one (FUN_0134f620, then operator delete), its
         * name released, the entry put on the free list (+0x1fe0), each bucket zeroed after its
         * entries, then the count (+0x1ff0) */
        markersByName.clear();
        /* 0x71b8bd to 0x71bd10: each of the animation's markers (the count read again, 0x71b8c2;
         * the walk by address to the array's end, kept at [rsp + 0x80]) gathered under its name
         * (+0x34, 0x71b903): the table searched in line (0x71b90a to 0x71b934: the bucket by the
         * name's low bits, the hash then the name compared) and, where the name has its entry,
         * a reference to the marker made (0x71b93a to 0x71b95b) and pushed into the entry's
         * array (the array read first, 0x71b936; the call at 0x71b966). A name the table has
         * not (0x71b9e0 to 0x71bcfe) gets a new array (operator new at 0x71b9e5, its
         * constructor in line to 0x71ba18), the marker pushed into it (0x71ba5b) and the array
         * set under the name: the table's set() in line from 0x71bb10 (the second search's
         * compares at 0x71bb39 and 0x71bb3e, the value's store at 0x71bb4c, a free entry taken
         * at 0x71bb87 or a block added at 0x71bbcd). 0x71bc2c to 0x71bcfe was not read
         * instruction by instruction: it is taken as set()'s end by its anchors */
        for (const Ref00503fb0<Object016b7c98> *it = animation->markers.begin(),
                                               *last = animation->markers.end();
             it != last; ++it) {
            Object016b7c98 *marker = it->get();
            MarkerEntry00719c40 *entry = markersByName.find(marker->marker.index);
            if (entry) {
                entry->value->push(Ref00503fb0<Object016b7c98>(marker));
            } else {
                RefArray0134f620<Object016b7c98> *array = new RefArray0134f620<Object016b7c98>;
                array->push(Ref00503fb0<Object016b7c98>(marker));
                markersByName.set(marker->marker, marker->marker.index, array);
            }
        }
        /* 0x71bd10 to 0x71bd48: FUN_00b02470 with the step's time (0x71bd1c), then the proxy's
         * state taken over: the registered PreviousFrameState takes State (0x71bd2f),
         * PreviousState takes it too where the new state differs (0x71bd36 to 0x71bd3a), and
         * State takes the new one (0x71bd41: the reader of [rsp + 0x30] is 0x71bd28). INFERRED:
         * that this stands inside the animation's block, where the state is made */
        FUN_00b02470(elapsed);
        PreviousFrameState = State;
        if (State != state)
            PreviousState = State;
        State = state;
        /* 0x71bd48 to 0x71bd80: the dynamics' state follows the proxy's: the dynamics of the
         * state left and of the new one read out of one table (its data loaded once, 0x71bd48;
         * 0x71bd4f, 0x71bd55), whether they differ kept as an int (0x71bd5a to 0x71bd62), the
         * one left stored (0x71bd69) and, where they differ, stored as the registered
         * PreviousDynamicsState too (0x71bd70 to 0x71bd72), then the new one (0x71bd79) */
        const int previous = stateDynamics.at(PreviousFrameState);
        const int dynamics = stateDynamics.at(State);
        dynamicsChanged = previous != dynamics;
        PreviousFrameDynamicsState = previous;
        if (previous != dynamics)
            PreviousDynamicsState = previous;
        DynamicsState = dynamics;
        /* 0x71bd80 to 0x71bdcd: the int at +0x5bc0 zeroed (0x71bda2), the step's record made at
         * [rsp + 0x430] with the step's time (0x71bdad: FUN_007755e0 called alone, no array made
         * behind it, so the record is the first part only), the node's snooper suspended or
         * resumed by what the record has at +0x50 (0x71bdb2 to 0x71bdbd) and FUN_0072c040 with
         * the record (0x71bdc8). INFERRED: that this stands inside the animation's block (the
         * base indexes the dynamics at 0x71bd9e by the register the new state's dynamics is in) */
        Object00774560 *current = dynamicsList.at(dynamics).get();
        unknown5bc0 = 0;
        Start00774760 step(this, elapsed);
        FUN_0072bd40(this, step.unknown50);
        FUN_0072c040(&step);
        /* 0x71bdcd to 0x71be06: where the dynamics changed, the ones left are handed the record
         * by their slot 9 (0x71bdd7 to 0x71bdf7) and the ones in force by their slot 6 (0x71bdfa
         * to 0x71be03); the ones in force were read ahead of the record (0x71bd9e, above) */
        if (dynamicsChanged) {
            dynamicsList.at(PreviousFrameDynamicsState).get()->slot9(&step);
            current->slot6(&step);
        }
        /* 0x71be06 to 0x71beb3: what the dynamics in force do not mask (+0x60) of the registered
         * sensorAvailableFlags, stored to 23 ints in this order (0x5730 behind 0x57d0, 0x5350
         * behind 0x6220) */
        const int sensorFlags = ~current->unknown24.unknown3c & sensorAvailableFlags;
        stepFlags = sensorFlags;
        unknown3920 = sensorFlags;
        unknown3c90 = sensorFlags;
        unknown4120 = sensorFlags;
        unknown4630 = sensorFlags;
        unknown4f80 = sensorFlags;
        unknown5080 = sensorFlags;
        unknown5120 = sensorFlags;
        unknown53c0 = sensorFlags;
        unknown56a0 = sensorFlags;
        unknown57d0 = sensorFlags;
        unknown5730 = sensorFlags;
        unknown5a90 = sensorFlags;
        unknown5ad0 = sensorFlags;
        unknown5b60 = sensorFlags;
        chainSensor.unknown0 = sensorFlags;
        unknown5f50 = sensorFlags;
        unknown6090 = sensorFlags;
        unknown60f0 = sensorFlags;
        unknown6220 = sensorFlags;
        unknown5350 = sensorFlags;
        unknown626c = sensorFlags;
        unknown6310 = sensorFlags;
        /* 0x71beb3 to 0x71bec5: the collection at +0x14d0 put back unless the dynamics' int at
         * +0x28 is set */
        if (!current->unknown24.unknown4)
            FUN_00214e10(&unknown14d0);
        /* 0x71bec5 to 0x71bf8a: the transition's clock of the dynamics in force moved on by the
         * step's time (in line in the base), then its slot 7 with the record */
        current->advance(&step);
        current->slot7(&step);
        /* 0x71bf8a to 0x71c011: where bit 6 of +0xae0 is set, the node's CharacterControllerExt
         * (the walk in line under the readers' count, 0x71bfa2 to 0x71c009) has its
         * "ProxyCommands" emptied, their block kept (FUN_01344d90 with 0, 0x71c00c). The component
         * is not tested (`add r15, 0x50` at 0x71bff9, r15 zero where none is found). INFERRED,
         * not read: that the statement stands in this block (it follows slot 7's call directly) */
        if (unknownae0 & 0x40) {
            CharacterControllerExt *commanded = /* derived name */
                static_cast<CharacterControllerExt *>(holder->componentInLine(D_58143e0));
            commanded->proxyCommands.clear(0);
            /* 0x71c011 to 0x71c046: the animation's names put there one by one (FUN_01344a20,
             * 0x71c034), the count read again each turn */
            for (unsigned i = 0; i < animation->proxyCommands.size(); ++i)
                commanded->proxyCommands.add(animation->proxyCommands.at(i));
        }
        /* 0x71c046 to 0x71c0de: unless bit 3 of the registered CustomProxyFlags is set (0x71c046)
         * the controller is looked up again, in line, and where the transit was told an association
         * (the byte of 0x71b7d2, read at 0x71c0b4) and there is a controller, the two joined by an
         * `and` in their written sense (0x71c0bc), the level at +0x508 is eased by the step's record
         * (FUN_00b09040, 0x71c0d9) */
        if (!(CustomProxyFlags & 8)) {
            const CharacterControllerExt *controller =
                static_cast<CharacterControllerExt *>(holder->componentInLine(D_58143e0));
            if (associated && controller) {
                FUN_00b09040(&markerEase, &step);
                /* 0x71c0de to 0x71c3fa: the record filled member by member, the association the
                 * one of 0x71b738 or none (kept at [rsp + 0x28], zero on the three ways round,
                 * 0x71b80f); every command of the table is handed it by its slot 3 (0x71c160 to
                 * 0x71c190: the 0x80 buckets, each entry's command at +0x10, the next at +0x18),
                 * then each command the controller names by its slot 4 (0x71c222), where
                 * FUN_007204d0 calls slot 5; the turn and the move are kept as there (0x71c2bd to
                 * 0x71c3f6) */
                ProxyDelta0135f060 delta;
                delta.character = this;
                delta.association = association;
                delta.elapsed = elapsed;
                delta.rotDelta = rotDelta;
                delta.posDelta = posDelta;
                for (unsigned i = 0; i < 0x80; ++i)
                    for (CommandEntry0135f060 *entry = commands.buckets[i]; entry;
                         entry = entry->next)
                        entry->command->slot3(delta);
                for (unsigned i = 0; i < controller->proxyCommands.size(); ++i) {
                    Ref00503fb0<Command0135f060> command;
                    if (FUN_0135f060(&commands,
                                     D_17ac870[controller->proxyCommands.at(i).index].string0,
                                     &command))
                        command.get()->slot4(delta);
                }
                rotateBy(commandsRotation.xyzw,
                         product(Quaternion(-rotDelta.xyzw.x, -rotDelta.xyzw.y, -rotDelta.xyzw.z,
                                            rotDelta.xyzw.w),
                                 delta.rotDelta)
                             .xyzw);
                add(commandsPosition,
                    Float4A(delta.posDelta.x - posDelta.x, delta.posDelta.y - posDelta.y,
                            delta.posDelta.z - posDelta.z, 0.0f));
                rotDelta = delta.rotDelta;
                posDelta = delta.posDelta;
            }
        }
        /* 0x71c3fa to 0x71c47a: where the dynamics in force ask for it (+0x24), the step's turn put
         * between the limits, as FUN_007204d0 does behind the dynamics (FUN_00725d60, 0x71c448) */
        if (current->unknown24.unknown0) {
            const Quaternion limited =
                FUN_00725d60(product(step.rotationd0, rotDelta), &limits); /* derived name */
            rotateBy(rotDelta.xyzw, limited.xyzw);
        }
        current->slot8(&step);
        /* 0x71c48e to 0x71c4f0: the raise the step before left at +0x1b90 taken into the move, where
         * the dynamics have +0x3c and bit 7 of CustomProxyFlags is set */
        if (current->unknown24.unknown18 && CustomProxyFlags & 0x80)
            add(posDelta, unknown1b90);
        FUN_00b04920(this, &step);
        /* 0x71c500 to 0x71c542: the sensor's two filters, each marked in its flags where it changes
         * (0x71c519, 0x71c533), then marked whatever they were (0x71c53e) */
        OverlapSensorExt->setSelfFilter(sensorFilterSelf);
        OverlapSensorExt->setTargetFilter(sensorFilterTarget);
        OverlapSensorExt->flags |= 4;
        /* 0x71c542 to 0x71c599: the two filters of the collection at +0x14d0 (its +0x64 and +0x68), set
         * together: both are read (0x71c557, 0x71c566 to 0x71c57f) before either is stored (0x71c586);
         * the target is the ground's where "DivideRayFilterTargetToGroundAndWall" is set */
        unknown14d0.reset(rayFilterSelf,
                          CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget);
        /* 0x71c599 to 0x71c5ff: where the step leaves the character: its turn, and its place (the
         * start's lanes in registers, 0x71c59e to 0x71c5b0, the move's added out of memory, 0x71c5c9
         * to 0x71c5db) */
        const Quaternion stepTurn = product(step.rotationd0, rotDelta);
        const Float4A stepPlace(posDelta.x + step.pointe0.x, posDelta.y + step.pointe0.y,
                                posDelta.z + step.pointe0.z, step.pointe0.w);
        /* 0x71c606 to 0x71c70a: the ray's own start and end read ahead of the reference let go (kept
         * over the call, 0x71c67b), then what the last look for the ground left put back */
        const float ownStart = GeneralSensor_GroundDetectRayStartOffset;
        const float ownEnd = GeneralSensor_GroundDetectRayEndOffset;
        /* derived names: the ray's two ends off the place it is cast from: added to the step's place
         * (0x71cd31 to 0x71cda0) and to the hit's (0x71e410 to 0x71e501) */
        Float4A rayStart(0.0f, ownStart, 0.0f, 0.0f);
        Float4A rayEnd(0.0f, -ownEnd, 0.0f, 0.0f);
        groundRay.reset();
        /* 0x71c715 to 0x71c865: where the transit was told an association, the start of the ray is the
         * association's, or the character's own where that is below zero (0x71c743); unless bit 8 of
         * CustomProxyFlags is set (0x71c73b) it is eased to: begun anew where the association has
         * changed (0x71c74b), over the association's time or the default (0x71c78e) */
        if (associated) {
            rayStart.y = association->GroundDetectRayStartOffset < 0.0f
                             ? ownStart
                             : association->GroundDetectRayStartOffset;
            /* derived name: read beside the start (0x71c734), ahead of what the easing stores */
            const float associationEnd = association->GroundDetectRayEndOffset;
            if (!(CustomProxyFlags & 0x100)) {
                if (transitContext.m_Changed) {
                    groundRayStartFrom = groundRayStartCurrent;
                    groundRayStartTo = rayStart.y;
                    groundRayStartTime = 0.0f;
                }
                const float duration = association->ColliderRigidBodyShapeInterpolateTime < 0.0f
                                           ? ColliderRigidBodyShapeInterpolateDefaultTime
                                           : association->ColliderRigidBodyShapeInterpolateTime;
                const float ratio = duration > 0.0f ? groundRayStartTime / duration : 1.0f;
                groundRayStartCurrent =
                    groundRayStartFrom + (groundRayStartTo - groundRayStartFrom) * ratio;
                groundRayStartTime = clampTo(groundRayStartTime + elapsed, 0.0f, duration);
                rayStart.y = groundRayStartCurrent;
            }
            /* 0x71c865 to 0x71cb1d: the ray's end, below the character: the association's where it
             * gives one; else, unless bit 10 of CustomProxyFlags is set (0x71c891) or the box at
             * +0x1310 is empty (0x71c881), the box's lowest corner, turned as the step leaves the
             * character, is taken in where it is below him (0x71caf7), with his own length under it */
            if (associationEnd >= 0.0f) {
                rayEnd.y = -associationEnd;
            } else {
                float lowest = 1000000000.0f;
                if (!(unknown1310.x > unknown1320.x) && !(CustomProxyFlags & 0x400)) {
                    Float4A corners[8];
                    corners[0] = unknown1310;
                    corners[1] = Float4A(unknown1320.x, unknown1310.y, unknown1310.z, 1.0f);
                    corners[2] = Float4A(unknown1310.x, unknown1320.y, unknown1310.z, 1.0f);
                    corners[3] = Float4A(unknown1320.x, unknown1320.y, unknown1310.z, 1.0f);
                    corners[4] = Float4A(unknown1310.x, unknown1310.y, unknown1320.z, 1.0f);
                    corners[5] = Float4A(unknown1320.x, unknown1310.y, unknown1320.z, 1.0f);
                    corners[6] = Float4A(unknown1310.x, unknown1320.y, unknown1320.z, 1.0f);
                    corners[7] = unknown1320;
                    for (int i = 0; i < 8; i++) {
                        const Float4A corner = turnedPoint(corners[i], stepTurn.xyzw);
                        lowest = lowest < corner.y ? lowest : corner.y;
                    }
                }
                if (!(-lowest <= 0.0f))
                    rayEnd.y = lowest - ownEnd;
            }
            /* 0x71cb27 to 0x71cd21: what the association moves the ray by, eased as the start is
             * unless bit 8 is set (0x71cb27), and turned as the step leaves the character */
            if (CustomProxyFlags & 0x100) {
                const Float4A offset =
                    turnedPoint(association->GroundDetectRayOffsetMs, stepTurn.xyzw);
                rayStart = Float4A(offset.x, rayStart.y + offset.y, offset.z, 0.0f);
                rayEnd = Float4A(offset.x, rayEnd.y + offset.y, offset.z, 0.0f);
            } else {
                if (transitContext.m_Changed) {
                    groundRayOffsetFrom = GeneralSensor_GroundDetectRayOffsetMsCurrent;
                    groundRayOffsetTo = association->GroundDetectRayOffsetMs;
                    GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount = 0.0f;
                }
                const float duration = association->ColliderRigidBodyShapeInterpolateTime < 0.0f
                                           ? ColliderRigidBodyShapeInterpolateDefaultTime
                                           : association->ColliderRigidBodyShapeInterpolateTime;
                const float ratio =
                    duration > 0.0f
                        ? GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount / duration
                        : 1.0f;
                GeneralSensor_GroundDetectRayOffsetMsCurrent = Float4A(
                    groundRayOffsetFrom.x + (groundRayOffsetTo.x - groundRayOffsetFrom.x) * ratio,
                    groundRayOffsetFrom.y + (groundRayOffsetTo.y - groundRayOffsetFrom.y) * ratio,
                    groundRayOffsetFrom.z + (groundRayOffsetTo.z - groundRayOffsetFrom.z) * ratio,
                    groundRayOffsetFrom.w);
                GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount =
                    clampTo(GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount + elapsed,
                            0.0f, duration);
                const Float4A offset =
                    turnedPoint(GeneralSensor_GroundDetectRayOffsetMsCurrent, stepTurn.xyzw);
                rayStart = Float4A(offset.x, rayStart.y + offset.y, offset.z, 0.0f);
                rayEnd = Float4A(offset.x, rayEnd.y + offset.y, offset.z, 0.0f);
            }
        }
        /* 0x71cd25 to 0x71cda0: the two ends, from the place the step leaves the character at */
        groundRay.rotation0 = Float4A(stepPlace.x + rayStart.x, stepPlace.y + rayStart.y,
                                      stepPlace.z + rayStart.z, stepPlace.w);
        groundRay.rotation10 = Float4A(stepPlace.x + rayEnd.x, stepPlace.y + rayEnd.y,
                                       stepPlace.z + rayEnd.z, stepPlace.w);
        /* 0x71cda7 to 0x71ce66: the ray of a jump to the front, as the step's record has the character
         * turned, brought down by the ground's pitch where that is below zero (0x71ce0c) */
        if (stepFlags & 0x100000) {
            Quaternion turn = step.rotationd0;
            if (sensors.recordC0.groundAngles.PitchAngle < 0.0f) {
                Quaternion pitch;
                FUN_013503a0(&pitch, sensors.recordC0.groundAngles.PitchAngle);
                rotateBy(turn.xyzw, pitch.xyzw);
            }
            FUN_00774fd0(&GroundFrontJumpRay, turn, step.pointe0, this);
        }
        /* 0x71ce96 to 0x71d0ed: the ray of a jump the stick asks for: turned to the stick's side where
         * the character has a sensor (0x71cf00), from the turn set upright along the short way */
        if (stepFlags & 0x200000) {
            const CharacterSensorExt *sensor =
                static_cast<CharacterSensorExt *>(holder->componentInLine(D_5814678));
            const Quaternion yaw =
                sensor ? Quaternion(rotationY(sensor->AnalogStickLeft_degree2YawAngularRS).xyzw)
                       : Quaternion(Float4A(VECTOR_W));
            const Float4A up = turnedPoint(
                Float4A(VECTOR_Y), Float4A(-step.rotationd0.xyzw.x, -step.rotationd0.xyzw.y,
                                           -step.rotationd0.xyzw.z, step.rotationd0.xyzw.w));
            const Quaternion upright(Object0020d4b0(VECTOR_Y.floats(), up).rotation);
            FUN_00774fd0(&GroundStickJumpRay, product(product(step.rotationd0, upright), yaw),
                         step.pointe0, this);
        }
        /* 0x71d0f2 to 0x71d163: both fall detectors given the ray, unless bit 5 of CustomProxyFlags is
         * set; what they look for is the ground's where bit 9 is */
        if (!(CustomProxyFlags & 0x20)) {
            FUN_00725f00(&fallDetector, &groundRay.rotation0.unaligned(),
                         &groundRay.rotation10.unaligned(),
                         CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget,
                         limits.ref100.get());
            FUN_00725f00(&secondFallDetector, &groundRay.rotation0.unaligned(),
                         &groundRay.rotation10.unaligned(),
                         CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget,
                         limits.ref100.get());
        }
        /* 0x71d168 to 0x71d32b: what a landing's result is made from: the objects within 40 of the
         * step's place and, where there are any, the ground's ray, handed to the view, as
         * FUN_0071f220 does with the segment the step has moved */
        if (stepFlags & 0x20) {
            FUN_013544e0(landingHits);
            landingHits->unknown50 = FUN_00726050;
            FUN_0075de10(&landingHits->objects, &step.pointe0, 40.0f);
            if (landingHits->objects.size()) {
                Segment013cdc40 segment;
                segment.start = groundRay.rotation0;
                segment.dx = groundRay.rotation10.x - groundRay.rotation0.x;
                segment.dy = groundRay.rotation10.y - groundRay.rotation0.y;
                segment.dz = groundRay.rotation10.z - groundRay.rotation0.z;
                segment.w = groundRay.rotation10.w;
                *landingHits->rays.append() = segment;
                FUN_00c20a30(&D_57c9390->currentView()->holder31e30, landingHits);
            }
        }
        /* 0x71d330 to 0x71d533: the ray straight down at the step's place, from the ground ray's
         * height to 25 under the place, asked of the world by a command of its queue; what it looks
         * for is the ground's where bit 9 is set, as the fall detectors do */
        if (unknown5f50 & 0x4000) {
            placeRay.reset();
            placeRay.rotation0 = step.pointe0;
            placeRay.rotation10 = step.pointe0;
            placeRay.rotation0.y = groundRay.rotation0.y;
            placeRay.rotation10.y -= 25.0f;
            Object016c70f8 command;
            command.entries = &placeRay;
            command.count = 1;
            command.unknown24 = CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget;
            D_5938c40->queue->push(&command, 1);
        }
        /* 0x71d538 to 0x71e0d6: the places a condor may land on, looked for where there are objects
         * within 40 of the step's place: along the way the character moves, or his front where he
         * hardly does (0x71d624), and where the stick points */
        if (stepFlags & 0x8000) {
            FUN_013544e0(condorLandingHits);
            FUN_0075de10(&condorLandingHits->objects, &step.pointe0, 40.0f);
            if (condorLandingHits->objects.size()) {
                const Float4A front = turnedPoint(Float4A(VECTOR_Z), step.rotationd0.xyzw);
                const float speed = sqrtf(preProcessPosDelta.x * preProcessPosDelta.x +
                                          preProcessPosDelta.z * preProcessPosDelta.z);
                Float4A way;
                if (speed < VECTOR_EPSILON_VALUE)
                    way = front;
                else
                    way = normalizedOr(
                        Float4A(preProcessPosDelta.x, 0.0f, preProcessPosDelta.z, 1.0f),
                        turnedPoint(Float4A(VECTOR_Z), step.rotationd0.xyzw));
                /* 0x71d797 to 0x71daa3: a place looked for along that way from the step's place: from
                 * over the point that far ahead to under it, along the character's own up; the
                 * segment is handed to the view beside the objects near him, and to the detector */
                const float distance = General_CondorLandingPlaceSensorFrontDistance;
                const float aheadX = way.x * distance;
                const float aheadY = way.y * distance;
                const float aheadZ = way.z * distance;
                const Float4A up = turnedPoint(Float4A(VECTOR_Y), step.rotationd0.xyzw);
                const Float4A ahead(aheadX + step.pointe0.x, aheadY + step.pointe0.y,
                                    aheadZ + step.pointe0.z, step.pointe0.w);
                const float height = General_CondorLandingPlaceSensorHeight;
                const Float4A top(ahead.x + up.x * height, ahead.y + up.y * height,
                                  ahead.z + up.z * height, ahead.w);
                const float under = General_CondorLandingPlaceSensorUnderDistance;
                const Float4A bottom(ahead.x - up.x * under, ahead.y - up.y * under,
                                     ahead.z - up.z * under, ahead.w);
                Segment013cdc40 segment;
                segment.start = top;
                segment.dx = bottom.x - top.x;
                segment.dy = bottom.y - top.y;
                segment.dz = bottom.z - top.z;
                segment.w = bottom.w;
                *condorLandingHits->rays.append() = segment;
                FUN_00c20a30(&D_57c9390->currentView()->holder31e30, condorLandingHits);
                if (condorLandingDetector.radius() != General_CondorLandingPlaceSensorSphereRadius)
                    condorLandingDetector.setRadius(General_CondorLandingPlaceSensorSphereRadius);
                FUN_01367e50(&condorLandingDetector, &top.unaligned(), &bottom.unaligned(),
                             0x402080, 0);
                /* 0x71daa8 to 0x71db64: how far that way is turned from his front, 0 to 360 */
                const Quaternion turn(Object0020d4b0(front, way).rotation);
                const float angle = anglesOf(turn.xyzw).y;
                sensors.recordC0.condorLandingPlaceSensorAngle =
                    clampBetween(angle >= 0.0f ? angle : angle + 360.0f, 0.0f, 360.0f);
                /* 0x71db6d to 0x71ddca: the way the camera looks, level, turned to the stick's side;
                 * his front where the stick is let go (0x71dc5b). The stick is read ahead of the
                 * test for a sensor (0x71dbe9, 0x71dd2f) */
                const CharacterSensorExt *sensor =
                    static_cast<CharacterSensorExt *>(holder->componentInLine(D_5814678));
                const float magnitude = sensor->AnalogStickLeft_NormMagnitude;
                const Float4A view =
                    turnedPoint(Float4A(oppositeZ()), D_57c9390->cameras()->rotation.xyzw);
                const Float4A look = magnitude < VECTOR_EPSILON_VALUE
                                         ? front
                                         : groundDirection(Float4A(view.x, 0.0f, view.z, 1.0f));
                const Quaternion yaw =
                    sensor
                        ? Quaternion(rotationY(sensor->AnalogStickLeft_degree2RollAngularVS).xyzw)
                        : Quaternion(Float4A(VECTOR_W));
                const Float4A stickWay = turnedPoint(look, yaw.xyzw);
                /* 0x71ddcf to 0x71e0d6: a place looked for along the stick's way, as along his own */
                const float stickDistance = General_CondorLandingPlaceSensorFrontDistance;
                const float stickAheadX = stickWay.x * stickDistance;
                const float stickAheadY = stickWay.y * stickDistance;
                const float stickAheadZ = stickWay.z * stickDistance;
                const Float4A stickUp = turnedPoint(Float4A(VECTOR_Y), step.rotationd0.xyzw);
                const Float4A stickAhead(stickAheadX + step.pointe0.x, stickAheadY + step.pointe0.y,
                                         stickAheadZ + step.pointe0.z, step.pointe0.w);
                const float stickHeight = General_CondorLandingPlaceSensorHeight;
                const Float4A stickTop(stickAhead.x + stickUp.x * stickHeight,
                                       stickAhead.y + stickUp.y * stickHeight,
                                       stickAhead.z + stickUp.z * stickHeight, stickAhead.w);
                const float stickUnder = General_CondorLandingPlaceSensorUnderDistance;
                const Float4A stickBottom(stickAhead.x - stickUp.x * stickUnder,
                                          stickAhead.y - stickUp.y * stickUnder,
                                          stickAhead.z - stickUp.z * stickUnder, stickAhead.w);
                Segment013cdc40 stickSegment;
                stickSegment.start = stickTop;
                stickSegment.dx = stickBottom.x - stickTop.x;
                stickSegment.dy = stickBottom.y - stickTop.y;
                stickSegment.dz = stickBottom.z - stickTop.z;
                stickSegment.w = stickBottom.w;
                *condorLandingHits->rays.append() = stickSegment;
                FUN_00c20a30(&D_57c9390->currentView()->holder31e30, condorLandingHits);
                if (stickCondorLandingDetector.radius() !=
                    General_CondorLandingPlaceSensorSphereRadius)
                    stickCondorLandingDetector.setRadius(
                        General_CondorLandingPlaceSensorSphereRadius);
                FUN_01367e50(&stickCondorLandingDetector, &stickTop.unaligned(),
                             &stickBottom.unaligned(), 0x402080, 0);
            }
        }
        FUN_0073ea20(this, &step);
        /* 0x71e0f2 to 0x71e15a: whether what the character is on is followed: as the dynamics say,
         * or while he stands on land */
        if (!current->unknown24.unknown4)
            limits.unknownc = 0;
        else if (current->unknown24.unknown8)
            limits.unknownc = 1;
        else
            limits.unknownc = onLand;
        const AnimationExt *followedBefore = followed1a50.get(); /* derived name */
        if (limits.unknownc) {
            Object016b9108 *hit = limits.hit.object;
            const RigidBodyExt *body = /* derived name */
                hit && hit->isKindOf(D_5946a58) ? static_cast<const RigidBodyExt *>(hit) : 0;
            if (body && body->unknownac == 2 && !(CustomProxyFlags & 0x8000)) {
                /* 0x71e252 to 0x71e295, 0x71ec85 to 0x71f1ed: a body moved by the animation of what its
                 * node hangs under */
                const Object016b85e0 *bodyNode = body->node;
                Object016b85e0 *root = bodyNode->parent;  /* derived name */
                CharacterAnimationExt *rootAnimation = 0; /* derived name */
                if (root && root->isKindOf(D_5948b00))
                    rootAnimation =
                        static_cast<CharacterAnimationExt *>(root->componentInLine(D_57db090));
                if (rootAnimation) {
                    if (const Transforms00beee10 *transforms = rootAnimation->unknown98) {
                        /* 0x71ed02 to 0x71ee19: where the animation has the body's node */
                        const unsigned joint = bodyNode->index;
                        const Float4Data &jointLanes =
                            transforms->entries[joint].transform.rotation.xyzw;
                        const Quaternion jointTurn(jointLanes);
                        const Float4Data &placeLanes =
                            transforms->entries[joint].transform.position;
                        const Float4A jointPlace(placeLanes);
                        const Float4Data &rootLanes = root->unknown140.xyzw;
                        const Quaternion rootTurn(rootLanes);
                        const Float4 rootPlace(root->unknown120);
                        const Quaternion bodyTurn = product(rootTurn, jointTurn);
                        const Float4A offset = turnedPoint(jointPlace, rootTurn.xyzw);
                        const Float4 bodyPlace(rootPlace.x + offset.x, rootPlace.y + offset.y,
                                               rootPlace.z + offset.z, 1.0f);
                        /* 0x71eda8 to 0x71ef2c: the step's turn and place as the body's node has them */
                        const Quaternion inverse(
                            -bodyNode->unknown140.xyzw.x, -bodyNode->unknown140.xyzw.y,
                            -bodyNode->unknown140.xyzw.z, bodyNode->unknown140.xyzw.w);
                        const Quaternion localTurn = product(inverse, stepTurn);
                        const Matrix01343890 &matrix = bodyNode->worldMatrix;
                        const Float4A localPlace(
                            stepPlace.x * matrix.rows[0].x + stepPlace.y * matrix.rows[1].x +
                                stepPlace.z * matrix.rows[2].x + matrix.rows[3].x,
                            stepPlace.x * matrix.rows[0].y + stepPlace.y * matrix.rows[1].y +
                                stepPlace.z * matrix.rows[2].y + matrix.rows[3].y,
                            stepPlace.x * matrix.rows[0].z + stepPlace.y * matrix.rows[1].z +
                                stepPlace.z * matrix.rows[2].z + matrix.rows[3].z,
                            1.0f);
                        /* 0x71ef37 to 0x71f0aa: the same two on the body moved, and what the step gains */
                        const Quaternion movedTurn = product(bodyTurn, localTurn);
                        const Float4A carried = turnedPoint(localPlace, bodyTurn.xyzw);
                        const Float4 movedPlace(bodyPlace.x + carried.x, bodyPlace.y + carried.y,
                                                bodyPlace.z + carried.z, 1.0f);
                        const Quaternion undone(-stepTurn.xyzw.x, -stepTurn.xyzw.y,
                                                -stepTurn.xyzw.z, stepTurn.xyzw.w);
                        const Quaternion gainedTurn = product(undone, movedTurn);
                        const float gainedX = movedPlace.x - stepPlace.x;
                        const float gainedY = movedPlace.y - stepPlace.y;
                        const float gainedZ = movedPlace.z - stepPlace.z;
                        rotateBy(rotDelta.xyzw, gainedTurn.xyzw);
                        posDelta.x += gainedX;
                        posDelta.y += gainedY;
                        posDelta.z += gainedZ;
                    }
                    followed1a50.set(rootAnimation);
                } else {
                    followed1a50.clear();
                }
                FUN_00214e10(&unknown14d0);
            } else {
                /* 0x71e29a to 0x71e2da: at the turn and the place the limits hold, or the step's own */
                if (unknown14d0.FUN_002155f0(limits.hit)) {
                    if (limits.unknown80)
                        unknown14d0.FUN_00215b90(limits.unknown90, limits.unknowna0);
                    else
                        unknown14d0.FUN_00215b90(stepTurn.xyzw, stepPlace);
                }
                followed1a50.clear();
            }
        } else {
            FUN_00214e10(&unknown14d0);
            followed1a50.clear();
        }
        /* 0x71e378 to 0x71e3bb */
        if (followed1a50.get() != followedBefore && unknownad4 & 1) {
            if (followed1a50.get()) {
                kept1a58 = animation->unknown54;
                animation->unknown54 = followed1a50->unknown54 + 1;
            } else {
                animation->unknown54 = kept1a58;
            }
        }
        if (unknown14d0.unknown8 &&
            FUN_0075d750(unknown14d0.node38.get()->parent, &parentsNotFollowed, 0))
            FUN_00214e10(&unknown14d0);
        if (unknownae0 & 4)
            FUN_00214e10(&unknown14d0);
        /* 0x71e410 to 0x71e501: the ray that looks for the ground, set out from where the collection's
         * hit was */
        if (unknown14d0.unknown8 == 2) {
            const Vector013685a0 &point = unknown14d0.records130[0].point;
            const float x = step.pointe0.x - point.x;
            const float y = step.pointe0.y - point.y;
            const float z = step.pointe0.z - point.z;
            const Float4A from(x + posDelta.x + rayStart.x, y + posDelta.y + rayStart.y,
                               z + posDelta.z + rayStart.z, step.pointe0.w);
            const Float4A to(x + posDelta.x + rayEnd.x, y + posDelta.y + rayEnd.y,
                             z + posDelta.z + rayEnd.z, step.pointe0.w);
            FUN_00215f30(&unknown14d0, landingHits->objects);
            unknown14d0.FUN_002160f0(from, to);
        }
        /* 0x71e506 to 0x71e600: the impact parameters of the bodies that the clip's name picks
         * gathered, those of no name of their own in the array, the others in the table; both are
         * destroyed behind the third call (0x71e605 to 0x71e712) */
        {
            Array01343a80<Object016cb958 *> impactParams;
            NameTable<BodyParams00726d00, 16> impactParamsByName;
            if (clip)
                FUN_00726d00(this, clip, &impactParams, &impactParamsByName);
            FUN_007275d0(this, &step, impactParams.begin(), impactParams.size());
            FUN_0072d3d0(this, &step, &impactParamsByName);
            FUN_00b01310(this, &step);
        }
        /* 0x71e712 to 0x71e7b9: the turn the limits hold, or none; the two flags are the dynamics'
         * own or the collider's, each with a bit that keeps it down */
        const Float4Data &limitLanes = limits.unknownf0;
        const Quaternion limitTurn = /* derived name */
            !(ColliderFlags & 0x40) ? Quaternion(limitLanes) : Quaternion(VECTOR_W);
        FUN_00b06810(
            this, &step, &limitTurn,
            ColliderFlags & 0x10 ? 0 : ((ColliderFlags & 8) | current->unknown24.unknown30) != 0,
            ColliderFlags & 0x100 ? 0
                                  : ((ColliderFlags & 0x80) | current->unknown24.unknown34) != 0);
        /* 0x71e7be to 0x71e80b: the ragdoll is given the step's turn and place */
        if (child) {
            driven->stepRotation = stepTurn;
            driven->stepPosition = stepPlace;
            if (!(leftOut & 0x81) && leftOut & 0x100)
                FUN_0072e720(this, &step);
        }
    }
    /* 0x71e810 to 0x71eb7b: what the step has turned and moved, kept as it is before the physics, and
     * made the velocities, as the step itself makes them (0x7242a0 to 0x724558) */
    preProcessRotDelta = rotDelta;
    preProcessPosDelta = posDelta;
    const float rate = 1.0f / elapsed;
    velocity = Float4A(rate * posDelta.x, rate * posDelta.y, rate * posDelta.z, posDelta.w);
    if (hasNode) {
        const Float4Data &nodeLanes = holder->unknown140.xyzw;
        const Quaternion before(nodeLanes);
        const Float4Data &nodePlace = holder->unknown120;
        const Float4A place(nodePlace);
        const Quaternion turned(normalized(product(before, rotDelta).xyzw));
        const Quaternion inverse(-before.xyzw.x, -before.xyzw.y, -before.xyzw.z, before.xyzw.w);
        const Quaternion turn(normalized(product(turned, inverse).xyzw));
        /* the turn's angles, degrees to radians (0x71eb1b) */
        const Float4A angles = anglesOf(turn.xyzw);
        const float radians = rate * 0.017453292f;
        angularVelocity =
            Float4A(radians * angles.x, radians * angles.y, radians * angles.z, angles.w);
        preProcessRotation = before;
        preProcessPosition = place;
    }
    /* 0x71eb84 to 0x71ec46: the animation's pose copied into the character's own, which stands over
     * as many joints: the first table brought up to date, then taken as FUN_00c13b80 takes one in its
     * mode 1 */
    if (pose && pose->count == unknown1aa0.count) {
        if (!pose->first) {
            for (unsigned i = 0; i < pose->count; ++i) {
                if (pose->marks[i] & 1) {
                    FUN_00c140b0(pose, i);
                    pose->marks[i] &= ~1;
                }
            }
            pose->first = 1;
        }
        if (const Entry00c14000 *entries = pose->entries38) {
            memcpy(unknown1aa0.entries38, entries, unknown1aa0.count * sizeof(Entry00c14000));
            unknown1aa0.first = 1;
            for (unsigned i = 0; i < unknown1aa0.count; ++i)
                unknown1aa0.marks[i] = 2;
            unknown1aa0.second = 0;
            FUN_00c14000(&unknown1aa0);
        }
    }
}

/* derived name: the step's first half, ahead of the physics, under the lock at +0xad0: the messages
 * of the queue at +0xb50, each listed, those of one kind kept for the body and for the object at
 * +0x12c0 (0x71f6ec to 0x71f8ab); the segment the fall detectors are given, moved with the body and
 * with a joint, held inside the character's own shape (0x71f8ce to 0x71fd94); the dynamics changed
 * and asked (0x71fd9b to 0x71fde0); what is hit along the segment asked of the view (0x71fde3 on). */
// NONMATCHING: written whole from the bytes; not yet compared past its first divergence.
void Object016ac7c8::FUN_0071f220(float elapsed)
{
    ScopedLock059458a4 guard(lockad0);
    if (fabsf(elapsed) < 0.00001f || !node || !(node->unknown24 & 1)) {
        FUN_01367fa0(unknownb50);
        return;
    }
    Object016b85e0 *holder = node;
    /* the answer of the type's test, kept and tested again beside the model it gave (r12b: 1 at
     * 0x71f3f3, 0 at 0x71f3d8; joined with the model's test at 0x71f488) */
    const bool hasModel = holder->isKindOf(D_59453d8);
    Model0148a5e0 *model = hasModel ? FUN_00ca2f80(holder) : 0;
    const AnimationAssociationData *association = 0;
    /* kept only where one is found: a constant null where none is (0x71f448; 0x71f462, 0x71f473 and
     * 0x71f482 where one is), as the second half has it */
    CharacterAnimationExt *animation = 0;
    if (CharacterAnimationExt *found =
            static_cast<CharacterAnimationExt *>(holder->component(D_57db090))) {
        animation = found;
        CustomAnimationClip *clip = animation->customAnimationClip.get();
        if (clip && clip->animationAssociationDatas.size())
            association = clip->animationAssociationDatas[0].get();
    }
    if (!(hasModel && model))
        return;
    /* the field and the association in one condition, the field written first: the base tests the
     * association first (0x71f49b) and loads the field apart from its own test behind it (0x71f4a4,
     * 0x71f4ab), as FUN_008d3550 does for `impulse->rigidBodyA && impulse->rigidBodyB` (0x8d3685 to
     * 0x8d3696; leaf_008d3550.cpp). Inferred: the order of the two in the text */
    if (!animation->unknown98 || !association || !(holder->unknown24 & 1))
        return;
    /* the turn before the step, one unaligned load of the aligned member (0x71f4bf), and the place,
     * of which the w alone is used (0x71f4d0, 0x72007f) */
    const Float4Data &turnLanes = holder->unknown140.xyzw; /* derived name */
    const Quaternion before(turnLanes);
    const Float4 position(holder->unknown120);
    const Skeleton0148a5e0 skeleton = {model};
    const s16 joint = skeleton.jointIndex(fallJoint);
    /* the dynamics in force, read ahead of the record's making (0x71f55f to 0x71f57f) */
    Object00774560 *current = dynamicsList.at(DynamicsState).get();
    Pose0077bac0 step(this, elapsed);
    Array01343a80<Ref00503fb0<Object016a7620>> messages;
    Ref00503fb0<Object016a7620> message;
    while (FUN_0134d990(unknownb50, &message)) {
        messages.push(message);
        if (message.get()->second() == bodyc00.get()->name) {
            if (message.get()->first() == D_5826494)
                record1330.bodyMessages.push(message);
            record1330.state = 1;
        } else if (message.get()->second() == body12c0.get()->name) {
            if (message.get()->first() == D_5826494)
                record1330.objectMessages.push(message);
        }
    }
    FUN_00b073e0(this, &step);
    /* each point made whole in either arm from its four lanes (0x71f8de to 0x71f92f moved; 0x71f939
     * to 0x71f96f as they stand, six float loads; each w one load behind both arms, 0x71f984 and
     * 0x71f98b), as FUN_007b3160 hands a vector's four lanes on (func_007b3160.cpp) */
    Float4 from;
    Float4 to;
    if (current->unknown24.unknown28 && record1330.state) {
        from = Float4(groundRay.rotation0.x + record1330.unknowna0.x,
                      groundRay.rotation0.y + record1330.unknowna0.y,
                      groundRay.rotation0.z + record1330.unknowna0.z, groundRay.rotation0.w);
        to = Float4(groundRay.rotation10.x + record1330.unknowna0.x,
                    groundRay.rotation10.y + record1330.unknowna0.y,
                    groundRay.rotation10.z + record1330.unknowna0.z, groundRay.rotation10.w);
    } else {
        from = Float4(groundRay.rotation0.x, groundRay.rotation0.y, groundRay.rotation0.z,
                      groundRay.rotation0.w);
        to = Float4(groundRay.rotation10.x, groundRay.rotation10.y, groundRay.rotation10.z,
                    groundRay.rotation10.w);
    }
    if (joint != -1 && current->unknown24.unknown38) {
        /* the joint's place turned with the character: the record's transforms are read ahead of the
         * product's call (0x71f9dd, 0x71f9f6) */
        Float4A offset;
        FUN_01343bb0(&offset, step.transforms[joint].transform.position,
                     product(before, rotDelta).xyzw);
        from.x += offset.x;
        from.y += offset.y;
        from.z += offset.z;
        to.x += offset.x;
        to.y += offset.y;
        to.z += offset.z;
    }
    if (CustomProxyFlags & 0x4000) {
        /* the way's direction as setPulledSegment() makes it (0x71fadb to 0x71fb45) */
        const float dx = to.x - from.x;
        const float dy = to.y - from.y;
        const float dz = to.z - from.z;
        const float lengthSquared = dx * dx + dy * dy + dz * dz;
        const float scale =
            lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        const Float4 direction(scale * dx, scale * dy, scale * dz, to.w);
        const float radius = fallDetector.radius();
        const float ox = direction.x * radius;
        const float oy = direction.y * radius;
        const float oz = direction.z * radius;
        const Float4A rotation(record1330.shapeRotation);
        const Float4 centre(record1330.shapePosition);
        const Object016b9108 *shape = PhysicsShape.get();
        if (shape->isKindOf(D_5946cc8)) {
            const PhysicsShapeCapsule *capsule = static_cast<const PhysicsShapeCapsule *>(shape);
            Float4 inside;
            FUN_01368190(&inside, rotation, centre,
                         Float4(from.x + ox, from.y + oy, from.z + oz, from.w),
                         shapeRadiusScale * capsule->radius, capsule->halfHeight, radius);
            from = Float4(inside.x - ox, inside.y - oy, inside.z - oz, inside.w);
            to = Float4(from.x, to.y, from.z, 1.0f);
        } else if (shape->isKindOf(D_5946d70)) {
            const PhysicsShapeSphere *sphere = static_cast<const PhysicsShapeSphere *>(shape);
            Float4 inside;
            FUN_01368190(&inside, rotation, centre,
                         Float4(from.x + ox, from.y + oy, from.z + oz, from.w),
                         shapeRadiusScale * sphere->radius, 0.0f, radius);
            from = Float4(inside.x - ox, inside.y - oy, inside.z - oz, inside.w);
            to = Float4(from.x, to.y, from.z, 1.0f);
        }
    }
    /* each point handed on by its four lanes, a temporary of four floats copied whole (the lanes
     * floats from the join on, 0x71f992 to 0x71fad3; one aligned copy through a slot, 0x71feab), as
     * FUN_0021d210 hands a vector's lanes on (leaf_0021d210.cpp, `hit->unknown40`) */
    record1330.fallFrom = Float4A(from.x, from.y, from.z, from.w);
    record1330.fallTo = Float4A(to.x, to.y, to.z, to.w);
    if (dynamicsChanged) {
        dynamicsList.at(PreviousFrameDynamicsState).get()->slot12(&step);
        current->slot10(&step);
    }
    current->slot11(&step);
    if (!(D_57c9390->viewOwner()->flags & 1) && stepFlags & 0x20 && CustomProxyFlags & 0x20) {
        if (record1330.state && unknown14d0.unknown60 && unknown14d0.unknown8 == 2) {
            if (unknown14d0.held120.get()->records30.size())
                unknown14d0.held120.get()->records30.at(0).unknown30.unknownc = 0;
            unknown14d0.unknown60 = 0;
        }
        FUN_013544e0(landingHits);
        landingHits->unknown50 = FUN_00726050;
        FUN_0075de10(&landingHits->objects, &record1330.unknown70, 40.0f);
        if (landingHits->objects.size()) {
            Segment013cdc40 segment;
            segment.start = record1330.fallFrom;
            segment.dx = record1330.fallTo.x - record1330.fallFrom.x;
            segment.dy = record1330.fallTo.y - record1330.fallFrom.y;
            segment.dz = record1330.fallTo.z - record1330.fallFrom.z;
            segment.w = record1330.fallTo.w;
            *landingHits->rays.append() = segment;
            FUN_00c20a30(&D_57c9390->currentView()->holder31e30, landingHits);
        }
        /* both ends about the place the collection's first record has, their w the node's place's
         * (0x720049 to 0x720103) */
        if (unknown14d0.unknown60 && unknown14d0.unknown8 == 2) {
            const Float4A &point = unknown14d0.records130[0].point;
            unknown14d0.FUN_002160f0(
                Float4A(record1330.fallFrom.x - point.x, record1330.fallFrom.y - point.y,
                        record1330.fallFrom.z - point.z, position.w),
                Float4A(record1330.fallTo.x - point.x, record1330.fallTo.y - point.y,
                        record1330.fallTo.z - point.z, position.w));
        }
    }
}

void Object016ac7c8::FUN_007204d0(float elapsed)
{
    ScopedLock059458a4 guard(lockad0);
    /* both answers are ints: each is made in 32 bits where it is asked, the time's ahead of the
     * node's test (0x720624, in eax), the node's on either way (0x72062c, 0x720636, in r14d), and
     * they are joined before the one test (0x72063b) */
    const int noTime = fabsf(elapsed) < 0.00001f;
    const int inactive = node ? !(node->unknown24 & 1) : 1;
    if (noTime | inactive) {
        FUN_01367fa0(unknownb40);
        return;
    }
    const NamedObject00726360 proxyFlags = {"CustomProxyFlags", this};
    const NamedObject00726360 deltaFlags = {"RotPosDeltaFlags", this};
    const NamedObject00726360 physicsFlags = {"PhysicsFlags", this};
    Array01343a80<NamedObject00726360> flagProperties; /* its lock's zero at 0x72066e */
    flagProperties.push(proxyFlags);
    flagProperties.push(deltaFlags);
    flagProperties.push(physicsFlags);

    /* the node is tested once for all that is asked of it (0x720718). Three answers are bytes set by
     * hand on each way: a node (al: 1 at 0x7207ef and 0x72080f, 0 at 0x7207ce), one of the model's
     * type (r14b: 1 at 0x720769, 0 at 0x720748 and 0x7207d3), an animation (cl: 1 at 0x72080b, 0 at
     * 0x720814). INFERRED: that they are u8 and not bool, from their tests standing in one row with
     * the pointers' (0x720816 to 0x72083b). The six are declared in the order those tests give: node,
     * type, model, animation, association, each left where the source has it, which asks the reverse
     * order here */
    Object016b85e0 *holder = node;
    const AnimationAssociationData *association = 0;
    u8 hasAnimation = 0;
    CharacterAnimationExt *animation = 0;
    Model0148a5e0 *model = 0;
    u8 hasModel = 0;
    u8 hasNode = 0;
    if (holder) {
        hasNode = 1;
        if (holder->isKindOf(D_59453d8)) {
            model = FUN_00ca2f80(holder);
            hasModel = 1;
        }
        /* kept only where one is found: where none is, the pointer kept is a constant null, though the
         * one handed back has just been tested (0x7207e1; 0x720811, where the way without a node joins) */
        if (CharacterAnimationExt *found =
                static_cast<CharacterAnimationExt *>(holder->component(D_57db090))) {
            animation = found;
            hasAnimation = 1;
            CustomAnimationClip *clip = animation->customAnimationClip.get();
            if (clip && clip->animationAssociationDatas.size())
                association = clip->animationAssociationDatas[0].get();
        }
    }
    if (hasNode && hasModel && model && hasAnimation && association && animation->unknown98) {
        if (!(holder->unknown24 & 1))
            return;
        /* the turn and the place before the step, read ahead of the dynamics (0x720863 to
         * 0x7208e4), the turn as four plain floats: one unaligned load of the aligned member
         * (0x720863), as FUN_005a6110 and FUN_004b63e0 read a node's */
        const Float4Data &turnLanes = holder->unknown140.xyzw; /* derived name */
        const Quaternion before(turnLanes);
        /* where the character stands: the unit rotation's four words, loaded between the turn and the place
         * (0x72086b, 0x720877) and kept over the queues (0x72088f, 0x720894), until a place is found
         * under it; first read at 0x721bdd */
        Float4 standing(VECTOR_W); /* derived name */
        const Float4 position(holder->unknown120);
        /* the dynamics in force, read once and kept over the whole step (0x7208aa to 0x7208e0) */
        Object00774560 *current = dynamicsList.at(DynamicsState).get();
        if (unknownae0 & 4)
            FUN_00214e10(&unknown14d0);
        if (unknown14d0.unknown8)
            unknown14d0.FUN_00216780();
        /* read here, ahead of the record's making, and used behind both queues (0x720913 to
         * 0x720945; 0x721b7f to 0x721b8b): the value of then, not of now */
        const Float4A place = unknown14d0.unknown290;
        Pose0077bac0 step(this, elapsed);
        /* every message of the first queue, in its order (0x720ed0) */
        Array01343a80<Ref00503fb0<Object016a7620>> messages;
        /* one message for both queues: emptied at 0x720ad6, handed to the second at 0x721329,
         * released with the locals (0x724647) */
        Ref00503fb0<Object016a7620> message;
        step.unknown158 = unknownb40->unknown44;
        while (FUN_0134d990(unknownb40, &message)) {
            messages.push(message);
            if (message.get()->second() == bodye80.get()->name) {
                if (message.get()->first() == D_5826494)
                    step.messages140.push(message);
            } else if (message.get()->second() == OverlapSensorExt->name) {
                step.messages128.push(message);
            } else if (message.get()->first() == flagKind) {
                flagged = 1;
            } else {
                /* the node's component of the message's second name: the components are walked by
                 * address, their number read once (0x721143 to 0x721185: eight on, eight less) */
                holder->lockRead();
                const Object016b9108 *component = 0;
                for (const Ref00503fb0<Object016b9108> *i = holder->components.begin(),
                                                       *end = i + holder->components.size();
                     i != end; ++i) {
                    if (i->get()->name == message.get()->second()) {
                        component = i->get();
                        break;
                    }
                }
                holder->unlockRead();
                if (component) {
                    const Name &kind = message.get()->first();
                    if (kind == addKind) {
                        FUN_007261e0(&kept, Ref00503fb0<Counted007261e0>(
                                                static_cast<Counted007261e0 *>(message.get())));
                    } else if (kind == removeKind) {
                        for (unsigned i = 0; i < kept.size();) {
                            if (kept.at(i).get()->second() == message.get()->second())
                                kept.removeAt(i);
                            else
                                ++i;
                        }
                    } else if (kind == setKind) {
                        kept.clear();
                        FUN_007261e0(&kept, Ref00503fb0<Counted007261e0>(
                                                static_cast<Counted007261e0 *>(message.get())));
                    }
                }
            }
        }
        /* every message of the second (0x7216f0): the volume its third name names is held while the
         * character's arrays and its flags take it (0x7213b5) or let it go (0x721498); or its second
         * name is kept, when an object of the character's table has it (0x721950 to 0x7219d2) */
        while (FUN_0134d990(unknownb48, &message)) {
            messages.push(message);
            if (message.get()->second() == holder->name &&
                message.get()->first() == General_EventIdVolumeEnter) {
                Ref00503fb0<Counted007262a0> volume(
                    findNamed<Counted007262a0>(message.get()->third(), D_581cb60));
                if (volume.get()) {
                    volumes.push(volume);
                    volumeNames.add(volume.get()->slot16());
                    FUN_00726360(flagProperties.begin(), flagProperties.size(),
                                 volume.get()->slot16(), 1);
                }
            } else if (message.get()->second() == holder->name &&
                       message.get()->first() == General_EventIdVolumeLeave) {
                Ref00503fb0<Object016b9108> volume(
                    findNamed<Counted007262a0>(message.get()->third(), D_581cb60));
                if (volume.get()) {
                    /* -1 and the count are both tested (0x7214e0, 0x7214ea) */
                    const int index = volumes.indexOf(volume);
                    if (index != -1 && index < volumes.size()) {
                        volumes.removeAt(index);
                        volumeNames.removeAt(index);
                        FUN_00726360(flagProperties.begin(), flagProperties.size(),
                                     static_cast<Counted007262a0 *>(volume.get())->slot16(), 0);
                    }
                }
            } else if (message.get()->first() == namedObjectKind &&
                       FUN_0072cf70(message.get()->second())) {
                namedObject = message.get()->second();
            }
        }
        /* what the step finds is emptied, what it starts from kept (0x7219f7 to 0x721b37) */
        onLand = 0;
        isPreventedPenetration = 0;
        preventedPenetrationPhase = 0;
        result1b20.reset();
        previous1b90 = unknown1b90;
        unknown1b90 = Float4(VECTOR_W);
        kept13d0 = record1330.unknowna0;
        kept13a0 = record1330.unknown70;
        kept13b0 = record1330.unknown80;
        kept1330 = record1330.state;
        unknown1bf0 = Float4(VECTOR_W);
        unknown1c00 = Float4(VECTOR_W);
        Float4 from(record1330.fallFrom);
        Float4 to(record1330.fallTo);
        if (!record1330.state) {
            from.x += place.x;
            from.y += place.y;
            from.z += place.z;
            to.x += place.x;
            to.y += place.y;
            to.z += place.z;
        }
        /* "FallDetectorAfterPhysics": without it the detectors pick from what they found already */
        if (!(CustomProxyFlags & 0x20)) {
            fallDetector.pick();
            secondFallDetector.pick();
        } else {
            /* "DivideRayFilterTargetToGroundAndWall": asked again for the second (0x721e4f) */
            setPulledSegment(&fallDetector, from, to,
                             CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget,
                             limits.ref100.get(), 1);
            setPulledSegment(&secondFallDetector, from, to,
                             CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget,
                             limits.ref100.get(), 1);
        }
        /* a dynamics that lands and a place found under the character: that place looked at once
         * more, from 0.1 above it to 0.2 back along this file's VECTOR_Y; the far end is made from
         * the near one's own row (its x and z are the integers just stored, 0x7220b1, 0x7220c0) */
        RigidBodyExt *ground = 0; /* derived name: the body stood on */
        if (current->unknown24.unknownc && fallDetector.hasPoint()) {
            const Float4A landing = fallDetector.FUN_01368450();
            Member013455b0 way;
            Float4A start(landing.x, landing.y, landing.z, 1.0f);
            start.y += 0.1f;
            way.rotation0 = start;
            const Vector4 &up = VECTOR_Y;
            way.rotation10 = Float4A(way.rotation0.x - 0.2f * lane(up.v, 0),
                                     way.rotation0.y - 0.2f * lane(up.v, 1),
                                     way.rotation0.z - 0.2f * lane(up.v, 2), 1.0f);
            queryScene(&way, fallDetector);
            /* "DetailDetectedGroundNormal" clear: a detector that began in the ground has no normal
             * of its own and takes the segment's */
            if (!(CustomProxyFlags & 0x1000) && fallDetector.result().fraction == 0.0f &&
                isHit(way))
                fallDetector.result().unknown10 = way.record20.unknown0;
            const Float4 normal = fallDetector.normal();
            /* "UnavailableSurfaceSlopeTest" */
            if (!current->unknown24.unknown14 || CustomProxyFlags & 0x800 ||
                normal.x * lane(up.v, 0) + normal.y * lane(up.v, 1) + normal.z * lane(up.v, 2) >
                    0.00001f) {
                standing = fallDetector.FUN_01368450();
                Object016b9108 *hit = fallDetector.result().held.get();
                if (hit && hit->isKindOf(D_5946a58))
                    ground = static_cast<RigidBodyExt *>(hit);
                groundVelocity = ground ? ground->velocityAt(standing) : Float4(VECTOR_W);
                if (groundVelocity.y > 0.0f || !current->unknown24.LandUpperVelocityTest) {
                    onLand = 1;
                    landNormal = normal;
                    result1b20.reset();
                    if (fallDetector.hasPoint()) {
                        result1b20.found = 1;
                        result1b20.object = fallDetector.result().held.get();
                        result1b20.range18 = fallDetector.result().hit;
                        result1b20.pair60.unknown0 = fallDetector.result().unknown24;
                        result1b20.point = fallDetector.FUN_01368450();
                        result1b20.unknown40 = fallDetector.normal();
                        result1b20.setKind();
                    }
                }
            }
        }
        /* landed, and bit 4 of the flags clear: the place and the body are the second detector's when
         * it has a point (0x72285f to 0x7229ed), its slope tested as the first's */
        if (onLand && !(CustomProxyFlags & 0x10) && secondFallDetector.hasPoint()) {
            const Float4A &slope = secondFallDetector.result().unknown10;
            const Vector4 &up = VECTOR_Y;
            if (!current->unknown24.unknown14 ||
                slope.x * lane(up.v, 0) + slope.y * lane(up.v, 1) + slope.z * lane(up.v, 2) >
                    0.00001f) {
                standing = secondFallDetector.FUN_01368450();
                Object016b9108 *hit = secondFallDetector.result().held.get();
                ground = hit && hit->isKindOf(D_5946a58) ? static_cast<RigidBodyExt *>(hit) : 0;
            }
        }
        /* the fall detected after the physics, and a dynamics that lands without its upper velocity
         * tested: what the step itself hit is landed on when nothing else was, or when it is higher.
         * Its result is the collection's third, else the first of the hits. INFERRED: `landed`, each
         * arm's own answer (behind the hits' the result's `found` is not looked at, 0x722b0a) */
        if (stepFlags & 0x20 && current->unknown24.unknownc &&
            !current->unknown24.LandUpperVelocityTest) {
            Result013685a0 result;
            bool landed = false;
            if (unknown14d0.unknown60 && unknown14d0.unknown8 == 2) {
                if (unknown14d0.records130[2].found) {
                    result = unknown14d0.records130[2];
                    landed = true;
                }
            } else if (landingHits->entries.size()) {
                result = Result013685a0(*landingHits, 0);
                landed = true;
            }
            if (landed && (!onLand || result.point.y > standing.y)) {
                onLand = 1;
                standing = result.point;
                /* read by its four lanes, as the place is (0x722bad to 0x722be2) */
                landNormal = Float4(result.unknown40);
                result1b20 = result;
                ground = 0;
            }
        }
        /* what was landed on stands in one of the areas not landed on: no landing (0x722c8d) */
        if (result1b20.found && FUN_0075d750(result1b20.node, &areasNotLandedOn, 0)) {
            onLand = 0;
            standing = VECTOR_W;
            result1b20.reset();
            ground = 0;
        }
        /* "UnavailableProxyCommand" clear: each command the character's controller names changes the
         * step's turn and move; what they changed is kept beside them too (0x722d4e to 0x7230cf) */
        if (!(CustomProxyFlags & 8)) {
            const CharacterControllerExt *controller =
                static_cast<CharacterControllerExt *>(holder->component(D_58143e0));
            if (controller) {
                /* filled member by member: each vector goes over whole (0x722e1c to 0x722e55) */
                ProxyDelta0135f060 delta;
                delta.character = this;
                delta.association = association;
                delta.elapsed = elapsed;
                delta.rotDelta = rotDelta;
                delta.posDelta = posDelta;
                for (unsigned i = 0; i < controller->proxyCommands.size(); ++i) {
                    Ref00503fb0<Command0135f060> command;
                    if (FUN_0135f060(&commands,
                                     D_17ac870[controller->proxyCommands.at(i).index].string0,
                                     &command))
                        command.get()->change(delta);
                }
                const Quaternion inverse(-rotDelta.xyzw.x, -rotDelta.xyzw.y, -rotDelta.xyzw.z,
                                         rotDelta.xyzw.w);
                Quaternion turn;
                FUN_013439c0(&turn.xyzw, &inverse.xyzw, &delta.rotDelta.xyzw);
                Quaternion product;
                FUN_013439c0(&product.xyzw, &commandsRotation.xyzw, &turn.xyzw);
                commandsRotation = product;
                /* the three sums stand ahead of the first store (0x723088 to 0x7230a3) */
                add(commandsPosition,
                    Float4A(delta.posDelta.x - posDelta.x, delta.posDelta.y - posDelta.y,
                            delta.posDelta.z - posDelta.z, 0.0f));
                rotDelta = delta.rotDelta;
                posDelta = delta.posDelta;
            }
        }
        /* read once, ahead of the dynamics, and tested behind them (0x7230e8, 0x724174) */
        const Transforms00beee10 *const moved = animation->unknown98; /* derived name */
        step.standing = standing;
        step.ground = ground;
        if (onLand) {
            const unsigned index = nextLanding;
            landings[index].point = standing;
            landings[index].normal = landNormal;
            nextLanding = (index + 1) % 60;
        }
        /* the record is handed to the dynamics: to the one left and the one entered when they have
         * changed, then to the one in force (0x723188 to 0x7231d2) */
        if (dynamicsChanged) {
            dynamicsList.at(PreviousFrameDynamicsState).get()->slot15(&step);
            current->slot13(&step);
        }
        current->slot14(&step);
        /* a dynamics that follows its landing's height, landed on something found: the place the
         * step would reach is raised to the landing's, by the ratio when it stands too high or
         * within the limits, else at once (0x7231d5 to 0x7232f7) */
        if (current->unknown24.unknown18 && onLand && result1b20.found) {
            const Float4A point(position.x + posDelta.x, position.y + posDelta.y,
                                position.z + posDelta.z, position.w);
            const Quaternion turned = product(before, rotDelta);
            const float difference = result1b20.point.y - point.y;
            const float size = difference > 0.0f ? difference : -difference;
            /* the answers are made ahead of the one test and joined there, as the two at the head are
             * (0x7232b6 to 0x7232d9), the two limits' first: the lower one is negated behind both of
             * their compares (0x7232c6) */
            const int within = (size <= limits.unknown4[1]) & (size >= limits.unknown4[0]);
            const int below = difference <= -limits.unknown4[0];
            const float raise = difference * (below | within ? limits.unknown0 : 1.0f);
            const Float4A raised(point.x, point.y + raise, point.z, point.w);
            /* whether the way up is free: the character's shape is sent up from the point with a
             * detector of its own over the shape held at +0xc28, a capsule's (0x72336e to 0x723c6b)
             * or a sphere's (0x7233a6 to 0x723df1); the shape is read once in each
             * arm (0x72336e, 0x7233a6) */
            int obstructed = 0;
            if (PhysicsShape.get()->isKindOf(D_5946cc8)) {
                Object016b9108 *const shape = unknownc28;
                PhysicsShapeCapsule *capsule = shape && shape->isKindOf(D_5946cc8)
                                                   ? static_cast<PhysicsShapeCapsule *>(shape)
                                                   : 0;
                Object016cb718 detector(capsule);
                detector.detect(point, raised, turned.xyzw,
                                CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget,
                                0, 0, 1);
                obstructed = detector.hasPoint();
            } else if (PhysicsShape.get()->isKindOf(D_5946d70)) {
                Object016b9108 *const shape = unknownc28;
                PhysicsShapeSphere *sphere = shape && shape->isKindOf(D_5946d70)
                                                 ? static_cast<PhysicsShapeSphere *>(shape)
                                                 : 0;
                Object016cb358 detector(sphere);
                FUN_0135ead0(&detector, point, raised, turned.xyzw,
                             CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget, 0,
                             0, 1);
                obstructed = detector.hasPoint();
            }
            /* the raise is kept beside the step's move, and left out of it when the flags' bit 7
             * says so (0x723e0c to 0x723e44) */
            if (obstructed || !current->unknown24.unknown1c) {
                unknown1b90 = Float4(0.0f, raise, 0.0f, 1.0f);
                if (!(CustomProxyFlags & 0x80))
                    posDelta.y += raise;
            } else {
                posDelta.y += raise;
            }
        }
        /* a dynamics that keeps its character upright: what the turn would leave leaning is turned back
         * (0x723e4d to 0x723eb2) */
        if (current->unknown24.unknown0) {
            const Quaternion turned = product(before, rotDelta);
            rotDelta = product(rotDelta, FUN_00725d60(turned, &limits));
        }
        /* the penetrations are kept or forgotten (0x723eb8 to 0x723ed2) */
        if (current->unknown24.unknown2c)
            FUN_00b07b90(this, &step);
        else
            penetrationHistory.FUN_01368950();
        FUN_00b08b70(this, &step);
        FUN_00742080(this, &step);
        /* the record is handed round again: to the one left and the one entered, then twice to the one in
         * force (0x723ef2 to 0x723f51) */
        if (dynamicsChanged) {
            dynamicsList.at(PreviousFrameDynamicsState).get()->slot18(&step);
            current->slot16(&step);
        }
        current->slot17(&step);
        current->slot19(&step);
        if (sensors.recordC0.isDetectLanding || !sensors.recordC0.isDetect)
            sensors.recordC0.unknown1ec = sensors.recordC0.unknown1e8;
        if (current->unknown24.unknown24)
            current->slot21(&step, limits.unknownd0, limits.unknownc8);
        /* a body that struck the character and is of the kind 1: a request of the turn the character has
         * made, for it, at the impactor's point (0x723fa1 to 0x724042). The point is written ahead of
         * the turn (0x72401f, 0x724028): each of the request's makers has an order of its own */
        if (!(leftOut & 0x41)) {
            RigidBodyExt *striker = static_cast<RigidBodyExt *>(sensors.impactor.held58.get());
            if (striker) {
                const Quaternion turned = product(step.rotationd0, rotDelta);
                if (striker->unknownac == 1) {
                    Record0136a480 request;
                    request.unknown0 = striker;
                    request.unknown20 = sensors.impactor.point40;
                    request.unknown10 = turned.xyzw;
                    request.unknown30 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
                    request.unknown40 = 0;
                    request.unknown44 = 2;
                    limits.arrayb0.add(request);
                }
            }
        }
        if (!(leftOut & 0x2001))
            FUN_00728510(this, &step);
        if (!(leftOut & 0x4001))
            FUN_00728ac0(this, &step);
        if (!(leftOut & 0x201))
            FUN_00759ff0(this, &step);
        /* the requests are dropped but where the dynamics has made one that is still to be served
         * (0x72409e to 0x724123) */
        if (!current->unknown24.requested || leftOut & 1)
            limits.arrayb0.clear();
        FUN_00729f90(this, &step);
        if (!(leftOut & 0x181))
            FUN_0072e720(this, &step);
        if (!(leftOut & 0x8001))
            FUN_00729190(this, &step);
        /* what the step has turned and moved: made the velocities, handed to the animation and kept
         * (0x724174 to 0x72462e) */
        if (moved) {
            normalizeRotation(rotDelta.xyzw);
            const Quaternion turned(normalized(product(before, rotDelta).xyzw));
            const float rate = 1.0f / elapsed; /* kept over the calls (0x7243a6, 0x724510) */
            velocity = Float4A(rate * posDelta.x, rate * posDelta.y, rate * posDelta.z, posDelta.w);
            const Quaternion inverse(-before.xyzw.x, -before.xyzw.y, -before.xyzw.z, before.xyzw.w);
            const Quaternion turn(normalized(product(turned, inverse).xyzw));
            /* the turn's angles, degrees to radians (0x72452d) */
            const Float4A angles = anglesOf(turn.xyzw);
            const float radians = rate * 0.017453292f;
            angularVelocity =
                Float4A(radians * angles.x, radians * angles.y, radians * angles.z, angles.w);
            animation->rotDelta = rotDelta;
            animation->posDelta = posDelta;
            lastRotDelta = rotDelta;
            lastPosDelta = posDelta;
            /* looked up again, its answer not tested (0x7245b1 to 0x72460c) */
            const CharacterAnimationExt *source =
                static_cast<CharacterAnimationExt *>(holder->component(D_57db090));
            rotDeltaOs = source->rotDeltaOs;
            posDeltaOs = source->posDeltaOs;
        }
        lastElapsed = elapsed;
    }
    /* what was asked for by name is served behind the step, without one too (0x720818 to 0x72084b go
     * to 0x7249b1) */
    if (IsResetRequest) {
        FUN_007196a0(this);
        IsResetRequest = 0;
    }
    if (IsReleaseRequestAllSensor) {
        FUN_00733470(this);
        IsReleaseRequestAllSensor = 0;
    }
    if (IsReleaseRequestChainSensor) {
        chainSensor.reset();
        IsReleaseRequestChainSensor = 0;
    }
}

/* derived names: the turn that brings this file's VECTOR_Y, seen from the
 * rotation (turned by its inverse), back to within the lean of up: none
 * (VECTOR_W) when it is already up, else the arc from up to it less the
 * lean, kept to [0, 180] degrees (called by FUN_00719c40 and FUN_007204d0) */
// NONMATCHING: 414 bytes for 411: every instruction of the base's and one more, `mov rax, rbx`, the
// result's address handed back. The base's is local (inferred) to the file of its two callers, FUN_00719c40
// (0x71c448) and FUN_007204d0 (0x723e8b), which hand the result on as an operand of a product; the link drops
// that copy there. It waits for one of them to be written (round 2486F).
Quaternion FUN_00725d60(const Quaternion &rotation, const Object0136b6f0 *limits) /* derived name */
{
    Quaternion out;
    out.xyzw = Float4A(VECTOR_W);
    Float4A local;
    FUN_01343bb0(&local, Float4A(VECTOR_Y),
                 Float4A(-rotation.xyzw.x, -rotation.xyzw.y, -rotation.xyzw.z, rotation.xyzw.w));
    const Vector4 &y = VECTOR_Y;
    const float dot = lane(y.v, 0) * local.x + lane(y.v, 1) * local.y + lane(y.v, 2) * local.z;
    if (dot >= 1.0f)
        return out;
    const Float4A turn(Object0020d4b0(y.floats(), local).rotation.xyzw);
    Float4A axis;
    float angle = FUN_0134bb20(turn, axis) - limits->unknowne0;
    angle = angle < 0.0f ? 0.0f : (angle < 180.0f ? angle : 180.0f);
    Object00206a90 back;
    FUN_00206950(&back, axis.x, axis.y, axis.z, angle);
    out.xyzw = Float4A(back.rotation);
    return out;
}

/* derived names: the segment from `from` to `to` set with each end pulled in
 * by the shape's radius along it, with its owner (called twice by
 * FUN_00719c40) */
void FUN_00725f00(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  void *owner) /* derived name */
{
    const float x = from->x;
    const float y = from->y;
    const float z = from->z;
    const float dx = to->x - x;
    const float dy = to->y - y;
    const float dz = to->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to->w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4A(to->x - ox, to->y - oy, to->z - oz, to->w), kind, owner, 0);
}

/* derived names: the same without an owner, the last int the caller's
 * (called twice by FUN_00719c40, once by FUN_00742080). It reads this
 * file's VECTOR_W, 0x5816ca0 */
void FUN_01367e50(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  int unknown2) /* derived name */
{
    const float x = from->x;
    const float y = from->y;
    const float z = from->z;
    const float dx = to->x - x;
    const float dy = to->y - y;
    const float dz = to->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to->w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4A(to->x - ox, to->y - oy, to->z - oz, to->w), kind, 0, unknown2);
}
