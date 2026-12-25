/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_namedobject00726360.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016c7cb8.h"
#include "tlg_game_query01345900.h"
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

Name D_5816dd0(D_15cb5dd, false);
Name D_5816dd4(D_15cb5e6, false);

extern Name D_5826494;                /* derived name: a message's kind (func_00a04340.cpp) */
extern const Type00503fb0 *D_581cb60; /* derived name: Volume's type (regs) */
extern const Type00503fb0 *D_5946a58; /* RigidBodyExt's registered type */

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
// NONMATCHING: written to 0x722230 of 0x7204d0 to 0x724a85, but for the end of its last `if`, which
// goes on to 0x72285f. Not written: that, and what follows to 0x7249b1; the three members told at
// the end by the ints at +0x6334, +0x6338 and +0x633c (0x7249b1 to 0x724a04, reached from the
// failed tests too); and the values read ahead of the record's call for the later parts: the node's
// rotation and position (0x720863, 0x72089c to 0x7208aa) and VECTOR_W (0x72086b).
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
     * the pointers' (0x720816 to 0x72083b) */
    Object016b85e0 *holder = node;
    u8 hasNode = 0;
    u8 hasModel = 0;
    u8 hasAnimation = 0;
    Model0148a5e0 *model = 0;
    CharacterAnimationExt *animation = 0;
    const AnimationAssociationData *association = 0;
    if (holder) {
        hasNode = 1;
        if (holder->isKindOf(D_59453d8)) {
            model = FUN_00ca2f80(holder);
            hasModel = 1;
        }
        animation = static_cast<CharacterAnimationExt *>(holder->component(D_57db090));
        if (animation) {
            hasAnimation = 1;
            CustomAnimationClip *clip = animation->customAnimationClip.get();
            if (clip && clip->animationAssociationDatas.size())
                association = clip->animationAssociationDatas[0].get();
        }
    }
    if (hasNode && hasModel && model && hasAnimation && association && animation->unknown98) {
        if (!(holder->unknown24 & 1))
            return;
        /* the dynamics in force, read once and kept over the whole step (0x7208aa to 0x7208e0) */
        const Object00774560 *current = dynamicsList.at(currentDynamics).get();
        if (unknownae0 & 4)
            FUN_00214e10(&unknown14d0);
        if (unknown14d0.unknown8)
            unknown14d0.FUN_00216780();
        /* read here, ahead of the record's making, and used behind both queues (0x720913 to
         * 0x720945; 0x721b7f to 0x721b8b): the value of then, not of now */
        const Float4A place = unknown14d0.unknown290;
        /* the association is read again by the part not written, at 0x722e0e: with that read the
         * first five tests above stand as the base's do (measured by a diagnostic, round 2494F) */
        StepRecord007204d0 step(this, elapsed);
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
            } else if (message.get()->second() == unknownb38->name) {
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
        kept13d0 = unknown13d0;
        kept13a0 = unknown13a0;
        kept13b0 = unknown13b0;
        kept1330 = unknown1330;
        unknown1bf0 = Float4(VECTOR_W);
        unknown1c00 = Float4(VECTOR_W);
        Float4 from(fallFrom);
        Float4 to(fallTo);
        if (!unknown1330) {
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
                             held660.get(), 1);
            setPulledSegment(&secondFallDetector, from, to,
                             CustomProxyFlags & 0x200 ? groundRayFilterTarget : rayFilterTarget,
                             held660.get(), 1);
        }
        /* a dynamics that lands and a place found under the character: that place looked at once
         * more, from 0.1 above it to 0.2 back along this file's VECTOR_Y; the far end is made from
         * the near one's own row (its x and z are the integers just stored, 0x7220b1, 0x7220c0) */
        RigidBodyExt *ground = 0; /* derived name: the body stood on */
        Float4 standing;          /* derived name: where */
        if (current->unknown24.unknownc && fallDetector.hasPoint()) {
            const Float4 landing = fallDetector.FUN_01368450();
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
        if (CustomProxyFlags & 0x20 && current->unknown24.unknownc &&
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
                landNormal = result.unknown40;
                result1b20 = result;
                ground = 0;
            }
        }
    }
}

/* derived names: what FUN_00725d60 is handed third: the angle up may lean
 * by before it is turned back, at +0xe0 */
struct Limits00725d60 { /* derived name */
    u8 unknown0[0xe0];
    float lean; /* +0xe0 */
};

/* derived names: the turn that brings this file's VECTOR_Y, seen from the
 * rotation (turned by its inverse), back to within the lean of up: none
 * (VECTOR_W) when it is already up, else the arc from up to it less the
 * lean, kept to [0, 180] degrees (called by FUN_00719c40 and FUN_007204d0) */
// NONMATCHING: 414 bytes for 411: every instruction of the base's and one more, `mov rax, rbx`, the
// result's address handed back. The base's is local (inferred) to the file of its two callers, FUN_00719c40
// (0x71c448) and FUN_007204d0 (0x723e8b), which hand the result on as an operand of a product; the link drops
// that copy there. It waits for one of them to be written (round 2486F).
Float4 FUN_00725d60(const Float4 *rotation, const Limits00725d60 *limits) /* derived name */
{
    Float4 out;
    out = Float4(VECTOR_W);
    Float4A local;
    FUN_01343bb0(&local, Float4A(VECTOR_Y),
                 Float4A(-rotation->x, -rotation->y, -rotation->z, rotation->w));
    const Vector4 &y = VECTOR_Y;
    const float dot = lane(y.v, 0) * local.x + lane(y.v, 1) * local.y + lane(y.v, 2) * local.z;
    if (dot >= 1.0f)
        return out;
    const Float4A turn(Object0020d4b0(y.floats(), local).rotation.xyzw);
    Float4A axis;
    float angle = FUN_0134bb20(turn, axis) - limits->lean;
    angle = angle < 0.0f ? 0.0f : (angle < 180.0f ? angle : 180.0f);
    Object00206a90 back;
    FUN_00206950(&back, axis.x, axis.y, axis.z, angle);
    out = Float4(back.rotation);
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
