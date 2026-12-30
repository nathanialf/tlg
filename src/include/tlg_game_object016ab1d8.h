/* src/include/tlg_game_object016ab1d8.h: the class whose vtable is at 0x16ab1d8
 * (game region; docs/TARGETS.md), the scene node FUN_00516350 resets: the
 * executable's registered type "DetailPath" (FUN_005114e0 registers it at
 * 0x51530c: the global D_57dad78, 0x430 bytes, parent "Entity"). The
 * members named in quotes below are that registration's field names, facts;
 * every other name here is derived. */
#ifndef TLG_GAME_OBJECT016AB1D8_H
#define TLG_GAME_OBJECT016AB1D8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_triple00d0da20.h"
#include "tlg_libc.h"

/* derived names: an element of the array at +0x238, 0x50 bytes: a block at
 * +0x30 released when the element is destroyed (0x516290's loop, `mov rax,
 * [rcx+rax+0x30]` over a stride of 0x50); the rest not traced */
struct Entry00515fc0 { /* derived name */
    u8 unknown0[0x30];
    OwnedBlock05943280 block30; /* +0x30 */
    u8 unknown38[0x18];
};

/* derived names: "DetailPath" (above), the class whose vtable is at 0x16ab1d8
 * (config/vtables.derived.base.txt, stored by FUN_00515850 FUN_00515fc0), 0x430 bytes
 * (`mov edi, 0x430` before operator new in its creator FUN_00511380), a
 * scene node: its constructor FUN_00515850 first calls Object016b85e0's
 * (0xc55320), makes the arrays (each one's heap index read from the thread)
 * and stores -1 at +0x420; it is written beside the destructor
 * (leaf_00516350.cpp). FUN_00516350 resets it: values
 * at +0x270, +0x278, +0x2a0, +0x348 and +0x34c cleared and the child at
 * +0x290, read before the lock is taken (`mov r14, [rbx+0x290]` before `call
 * 0xd8f040`), taken out through slot 6 (`call [rax+0x30]`). Its complete
 * destructor FUN_00515fc0 is the reset, then the members' destructors, last
 * first, and the base's as a tail call; FUN_00516440, slot 1, is the
 * deleting one. The destructor is the class's key function, so its file
 * (leaf_00516350.cpp, with the reset) emits the vtable. The condor
 * ("CondorAi2Ext", Object016a8430, 0x1a90 bytes) holds paths of this class
 * in its registered "DetailPath" references (+0x560 to +0x650) and its
 * parent "Ai2Ext"'s at +0x120 (Object016b2930::held120); it is not this
 * class. The fields of the parent "Entity" (Object016b85e0's view) are that
 * header's. */
/* derived names: a point's position, an aligned vector with an assignment of
 * its own: a point assigned over another copies its fields up to +0x18 as
 * one run (16 bytes and 8, `mov rax, [rbp-0xa0]`), the position by itself
 * and the direction, never the padding at +0x18 (FUN_003787b0, 0x37891f):
 * the compiler's assignment of the point groups its trivially copied fields
 * around a member whose own assignment it calls (cookbook 85). Copied into
 * a new point it goes lane by lane, as Float4A's constructor copies
 * (FUN_0051e210's copy of the end point, 0x51e4b7 to 0x51e4cc) */
struct PathVector0051e210 : Float4A { /* derived name */

    PathVector0051e210() {}

    PathVector0051e210(const Float4 &o) : Float4A(o) {}

    PathVector0051e210 &operator=(const PathVector0051e210 &other)
    {
        Float4A::operator=(other);
        return *this;
    }
};

/* derived names: a node of a doubly linked list, the next at +0x0 and the
 * previous at +0x8, made unlinked. A class of its own: a node assigned over
 * another copies these 16 bytes by themselves, before the fields after them
 * (FUN_003787b0: `vmovaps` of 16 bytes, then the quadword at +0x10,
 * 0x37891f to 0x378940), as a base class's assignment is made apart from
 * the members'. The links are the node's own type: it knows nothing of its
 * holder, and who walks the list converts (FUN_0051e500's walk tests the
 * point and its link in one condition, 0x51e67e: the point is known there,
 * the test stays) */
struct ListNode0051b980 { /* derived name */

    /* made unlinked, singly or as one block (FUN_00516460) */
    ListNode0051b980()
    {
        next0 = 0;
        previous8 = 0;
    }

    ListNode0051b980 *next0;     /* +0x0 */
    ListNode0051b980 *previous8; /* +0x8 */
};

/* derived names: a point of the path's list (its head at +0x280, its tail
 * at +0x288): the neighbours on each side at +0x0 and +0x8 (the walk from
 * the tail goes by +0x8, FUN_0051f880), the length at +0x10, the point at
 * +0x20 (FUN_0051b980, FUN_003b0f80 and FUN_0051f6a0 read it there). It is
 * also what FUN_0051e210 returns by value: the constructor's zeroed links
 * in one unaligned 16-byte store (0x51e44e, 0x51e479), the point stored
 * aligned (`vmovaps [rdi+0x20]`, 0x51e484), and a whole point copied into
 * it as its fields up to +0x18 (`vmovups` of 16 bytes and a quadword at
 * 0x51e4a7 to 0x51e4b3) and its two vectors lane by lane: +0x18 is the
 * padding before the aligned point */
struct PathPoint0051b980 : public ListNode0051b980 { /* derived name */

    PathPoint0051b980() {}

    /* an unlinked point of a length, where it is and the direction to the
     * next, its step made with it: the length is read ahead of the links'
     * zeroing and multiplies as the float it was read as (FUN_00522170:
     * 0x5222da before 0x522305, 0x522368; FUN_00522400: 0x52282e before
     * 0x52284e). The direction's z is read first, then
     * x, the order the base has them in: x is the sum's left operand at both
     * sites (0x52233d, 0x52289c), its square made first (0x52232c), the other
     * way round from the sums over the tail in the same functions (0x5222a1,
     * 0x5227f2) */
    PathPoint0051b980(float length, const Float4A &at, const Float4A &direction) : length10(length)
    {
        static_cast<Float4A &>(point) = at;
        direction30 = direction;
        const float z = direction30.z;
        const float x = direction30.x;
        step14 = sqrtf(x * x + z * z) * length;
    }

    float length10; /* +0x10 */
    /* +0x14: the step to the next point, added up along the list by
     * FUN_00ab8500 (vaddss [rbx+0x14]) */
    float step14;
    PathVector0051e210 point; /* +0x20 */
    /* +0x30: the unit direction to the point at +0x0 (its w the
     * difference's), stored with the length by FUN_0051de70; read aligned
     * by FUN_00378ab0 (`vmovaps xmm0, [rax]` after the phi) and its address
     * handed to FUN_00c8aa70 (const Float4A *) by FUN_00ab8a10 (0xab8bba) */
    Float4A direction30;

    /* the point as the engine's plain vector, read where it is copied
     * (FUN_003d8440: its address made at 0x3d8763, `vmovaps xmm0, [r13]` at
     * 0x3d8800, behind the growth of the array the point is appended to).
     * The one cast between the two layouts: four floats in order, both
     * aligned to 16. No second user was found among the functions looked at
     * for one (FUN_0051b500, FUN_0051de70, FUN_00335e80, FUN_003787b0: their
     * calls, addresses and aligned moves); FUN_003787b0 copies a pose's
     * position whole through its address too (0x378958), into the path's own
     * vector, with no cast */
    const FieldVector &position() const /* derived name */
    {
        return *reinterpret_cast<const FieldVector *>(&point);
    }
};

static_assert(__builtin_offsetof(PathPoint0051b980, step14) == 0x14 &&
                  __builtin_offsetof(PathPoint0051b980, point) == 0x20 &&
                  __builtin_offsetof(PathPoint0051b980, direction30) == 0x30 &&
                  sizeof(PathPoint0051b980) == 0x40,
              "PathPoint0051b980::step14");

/* derived name: the radius of the circle through the point and its two
 * neighbours (written to `radius`, FLT_MAX when they are in a line), in the
 * horizontal plane when `flat` is set; 0 when a neighbour is missing */
int FUN_0051f6a0(float *radius, const PathPoint0051b980 *point, int flat);

/* derived names: a point as the path saves it, 0x1c bytes (FUN_01354b10:
 * `imul rax, rax, 0x1c`): where it is, the direction to the next and the
 * length; the two triples are copied one float at a time (as integers,
 * 0x1354b90 to 0x1354ba6), the length read as a float */
struct SavedPoint01354b10 {   /* derived name */
    Triple00d0da20 position;  /* +0x0 */
    Triple00d0da20 direction; /* +0xc */
    float length;             /* +0x18 */
};

/* derived names: how far a path goes ahead of its current point and behind
 * it */
struct PathLengths { /* derived name */
    float front;
    float back;
};

class Object016ab1d8 : public Object016b85e0 /* derived name */
{
  public:
    Object016ab1d8(const Name &name); /* FUN_00515850 */
    virtual ~Object016ab1d8();

    /* the fields below are typed from the constructor's stores
     * (FUN_00515850): the arrays' lock words cleared (+0x24c, +0x364,
     * +0x37c, +0x41c), 16-byte aligned stores at +0x390, +0x3c0 and +0x3e0 */
    Array01343a80<Entry00515fc0> entries238; /* +0x238 */
    float ClimbHeight;                       /* +0x250: registered "ClimbHeight"; -1 */
    u8 padding254[0x4];
    void *unknown258; /* +0x258: read as a quadword (FUN_0051b980, 0x51c5b6) */
    void *unknown260; /* +0x260: and this (0x51c5ca) */
    /* +0x268: 1 while the points are one block made by new[], 0 while each
     * is its own (FUN_00516460, FUN_005154c0) */
    int pointsMode; /* derived name */
    u8 padding26c[0x4];
    PathPoint0051b980
        *unknown270;  /* +0x270: the current point (FUN_0051b380 walks from it each way) */
    float unknown278; /* +0x278: taken off the length ahead (FUN_0051f880, vsubss) */
    u8 padding27c[0x4];
    PathPoint0051b980 *head280; /* +0x280 */
    PathPoint0051b980 *tail288; /* +0x288 */
    /* +0x290: the path's "DebugGeometry" (the type at 0x57c9b08), made by
     * the constructor, its bit 4 of +0x38 set */
    Ref00503fb0<Object016ba190> child290;
    int unknown298; /* +0x298: 1 */
    u8 padding29c[0x4];
    void *unknown2a0; /* +0x2a0 */
    u32 BehaviorFlag; /* +0x2a8: registered; bit 0 tested (FUN_0051b980, 0x51bccb) */
    u32 DebugDraw;    /* +0x2ac: registered; bit 1 tested (0x51c688) */
    /* +0x2b0: registered (a vector); 0. A point is copied to it with an
     * aligned vector move (FUN_00516950, `vmovaps` at 0x516f5f) */
    Float4A BasePos;
    Float4A BaseDir; /* +0x2c0: registered (a vector); (0, 0, 1, 0) */
    /* +0x2d0 to +0x30f: copied from one path to another with aligned vector
     * moves (FUN_00ab7f20, `vmovaps` at 0xab81cc); FUN_003b0f80 and
     * FUN_00521d20 read the point as four plain floats, an unaligned move
     * (0x3b102a, 0x521deb; Float4A's conversion, tlg_math.h). +0x2d0,
     * registered "FrontGoal": where the walk from the tail starts
     * (FUN_003b0f80, FUN_00521d20) */
    Float4A FrontGoal;
    Float4A BackGoal;               /* +0x2e0: registered; (-1, -0, -0, 0) */
    Float4A FrontGoalTransitOffset; /* +0x2f0: registered; 0 */
    Float4A BackGoalTransitOffset;  /* +0x300: registered; 0 */
    Float4A PathQuerySExtents;      /* +0x310: registered; (5, 5, 5, 1), read aligned (0x51bdc3) */
    Float4A PathQueryGExtents;      /* +0x320: registered; (5, 5, 5, 1), read aligned (0x51c586) */
    /* +0x330 to +0x33c: four floats, 6, 2, 0.2 and 1.5 from the constructor
     * (one 16-byte store of a float constant, 0x515a3b), each raised to at
     * least 0.01 by FUN_00521d20 (vmaxss) and added by FUN_0051b380 (vaddss) */
    float FrontLen;   /* +0x330: registered; raised by a step while it is walked (FUN_003b0f80) */
    float BackLen;    /* +0x334: registered; FUN_0031de50 sets it with +0x330 from a holder */
    float Interval;   /* +0x338: registered; FUN_0031de50 copies it from the condor's part */
    float TurnRadius; /* +0x33c: registered; FUN_0031de50 copies it from the holder's record */
    float HeadLength; /* +0x340: registered; 0.2 */
    float BodySize;   /* +0x344: registered; 0.5 */
    /* +0x348: registered "FrontRest": the length the path is kept to ahead
     * (FUN_0051b380) */
    float FrontRest;
    float BackRest; /* +0x34c: registered: and behind */
    /* +0x350, +0x368: registered "LastFrontPath" and "LastBackPath", arrays
     * of vectors; their elements not read yet */
    Array01343a80<Float4A> LastFrontPath;
    Array01343a80<Float4A> LastBackPath;
    /* +0x380: registered "RestLineDistanceToFrontGoal": FUN_00517010 adds
     * to it (vmovss) */
    float RestLineDistanceToFrontGoal;
    float RestLineDistanceToBackGoal; /* +0x384: registered: and to this */
    u8 padding388[0x8];
    Float4A NextTarget; /* +0x390: registered; 0 */
    /* +0x3a0: registered "WallSensorRadiusMul"; 1.5; FUN_0031de50 copies it
     * from the condor's part */
    float WallSensorRadiusMul;
    float WallSensorOffsetMul; /* +0x3a4: registered; 1 */
    int WallSensorDivision;    /* +0x3a8: registered; 6 */
    float WallSeparationForce; /* +0x3ac: registered; 1 */
    float WallBreakThreshold;  /* +0x3b0: registered; 1 */
    int unknown3b4;            /* +0x3b4 */
    u8 padding3b8[0x8];
    Float4A vector3c0; /* +0x3c0: 0 */
    int unknown3d0;    /* +0x3d0 */
    u8 padding3d4[0xc];
    Float4A YParam;      /* +0x3e0: registered; (6, 0.1, 0.8, 0) */
    int unknown3f0;      /* +0x3f0: 1 */
    int FlatMode;        /* +0x3f4: registered */
    float TestMoveSpeed; /* +0x3f8: registered; 0.05 */
    int TestReset;       /* +0x3fc: registered */
    /* +0x400: registered; emptied by the constructor; another takes its place
     * by an exchange whose words are compared as integers (FUN_003c8010,
     * 0x3c8134 to 0x3c8162; tlg_game_node.h) */
    AtomicRef0045c470<Object016b9108> Navmesh;
    /* +0x408: registered "PointsSerialize" (kind 14): the points as they
     * are saved, made into the list again by FUN_01354b10 */
    Array01343a80<SavedPoint01354b10> PointsSerialize;
    int PointsSerializeBaseIndex; /* +0x420: registered; -1 */
    u8 padding424[0xc];

    /* the pair at +0x258, pointed at a mover's record and cleared again
     * around FUN_0051afa0 (FUN_00ab6db0, "Ai2MovePath") */
    void setTarget(void *first, void *second) /* derived name */
    {
        unknown258 = first;
        unknown260 = second;
    }

    /* derived name: TurnRadius and Interval held at 0.01 or more, FrontLen
     * and BackLen at Interval or more (FUN_0051afa0, FUN_00521d20) */
    void holdLengths()
    {
        TurnRadius = 0.01f > TurnRadius ? 0.01f : TurnRadius;
        Interval = 0.01f > Interval ? 0.01f : Interval;
        FrontLen = Interval > FrontLen ? Interval : FrontLen;
        BackLen = Interval > BackLen ? Interval : BackLen;
    }

    /* derived name: a point taken out of the list */
    void removePoint(PathPoint0051b980 *point)
    {
        if (point->previous8)
            point->previous8->next0 = point->next0;
        else
            head280 = static_cast<PathPoint0051b980 *>(point->next0);
        if (point->next0)
            point->next0->previous8 = point->previous8;
        else
            tail288 = static_cast<PathPoint0051b980 *>(point->previous8);
    }

    /* derived name: the point `distance` from the current one (+0x270, at
     * +0x278 along it) by the points' lengths, `offset` where on its
     * length; past the tail 0 with `offset` measured from the tail's start,
     * before the head 0 with `offset` what is left (FUN_0051b500,
     * FUN_003787b0) */
    PathPoint0051b980 *pointAtLength(float distance, float &offset);

    /* derived name: the place at a length from the current point, ahead when the length is not
     * negative (FUN_0051e210 on the point pointAtLength() finds: FUN_003787b0, 0x3788b2 and
     * 0x37891a; FUN_00378ab0, 0x378bb2 and 0x378c1a; FUN_003c8210, 0x3c8bbe, 0x3c8c4a, 0x3c8d49) */
    inline PathPoint0051b980 placeAtLength(float length);

    /* derived name: how far the path goes ahead and behind when its current
     * point moves by `shift` along it, each kept at one or more (in line in FUN_00517c40, twice, 0x517da1
     * and 0x517e5f, and in FUN_00519b10, 0x519b7f) */
    PathLengths shiftedLengths(float shift) const;

    /* derived name: the goals, the lengths and the wall sensor of another path taken over (three times in line in
     * FUN_003bcdc0, 0x3bcfc6, 0x3bd0f0 and 0x3bd20f; the same fields in FUN_003c8010, 0x3c8060 on) */
    void copySettings(const Object016ab1d8 *source);

    /* derived name: a point put at the end of the list */
    void appendPoint(PathPoint0051b980 *point)
    {
        if (head280) {
            tail288->next0 = point;
            point->previous8 = tail288;
            point->next0 = 0;
            tail288 = point;
        } else {
            head280 = point;
            tail288 = point;
            point->next0 = 0;
            point->previous8 = 0;
        }
    }
};

static_assert(__builtin_offsetof(Object016ab1d8, ClimbHeight) == 0x250 &&
                  __builtin_offsetof(Object016ab1d8, BehaviorFlag) == 0x2a8 &&
                  __builtin_offsetof(Object016ab1d8, BasePos) == 0x2b0 &&
                  __builtin_offsetof(Object016ab1d8, FrontGoal) == 0x2d0 &&
                  __builtin_offsetof(Object016ab1d8, PathQueryGExtents) == 0x320 &&
                  __builtin_offsetof(Object016ab1d8, FrontLen) == 0x330 &&
                  __builtin_offsetof(Object016ab1d8, FrontRest) == 0x348 &&
                  __builtin_offsetof(Object016ab1d8, LastFrontPath) == 0x350 &&
                  __builtin_offsetof(Object016ab1d8, LastBackPath) == 0x368 &&
                  __builtin_offsetof(Object016ab1d8, RestLineDistanceToFrontGoal) == 0x380 &&
                  __builtin_offsetof(Object016ab1d8, NextTarget) == 0x390 &&
                  __builtin_offsetof(Object016ab1d8, WallSensorRadiusMul) == 0x3a0 &&
                  __builtin_offsetof(Object016ab1d8, WallBreakThreshold) == 0x3b0 &&
                  __builtin_offsetof(Object016ab1d8, YParam) == 0x3e0 &&
                  __builtin_offsetof(Object016ab1d8, FlatMode) == 0x3f4 &&
                  __builtin_offsetof(Object016ab1d8, Navmesh) == 0x400 &&
                  __builtin_offsetof(Object016ab1d8, PointsSerialize) == 0x408 &&
                  __builtin_offsetof(Object016ab1d8, PointsSerializeBaseIndex) == 0x420 &&
                  sizeof(Object016ab1d8) == 0x430,
              "DetailPath's registered offsets and size");

/* derived name: the point `offset` along `point` (0x2e6 bytes; `ahead`
 * when the distance it stands for is not negative), returned by value:
 * the position and direction there, length and step 0; without a point
 * the path's end ahead or behind, length and step -1 */
PathPoint0051b980 FUN_0051e210(Object016ab1d8 *path, PathPoint0051b980 *point, float offset,
                               int ahead);

inline PathPoint0051b980 Object016ab1d8::placeAtLength(float length)
{
    float offset;
    PathPoint0051b980 *point = pointAtLength(length, offset);
    return FUN_0051e210(this, point, offset, length >= 0.0f);
}

/* derived name: the same with the direction smoothed: on the cubic through
 * `point`, its neighbours' mean directions its tangents (0x4cf bytes) */
PathPoint0051b980 FUN_0051e920(Object016ab1d8 *path, PathPoint0051b980 *point, float offset,
                               int ahead);

/* derived names: the path's walk along its points from the current one
 * (FUN_0051b980: the point moved along, 1 from the tail, the point's index
 * and the direction, returns the length walked, 0 at the end), the turn
 * (FUN_00517010) and the step towards another path (FUN_00521d20, as below
 * with the walk from that path's +0x270) */
float FUN_0051b980(Object016ab1d8 *path, Float4 *point, int fromTail, int *index, Float4 *direction,
                   int flag);
int FUN_00517010(Object016ab1d8 *path, float distance, int flag);
int FUN_00521d20(Object016ab1d8 *path, Object016ab1d8 *other, int *index, float distance);

/* derived name: the path walked along its points from the tail by
 * `distance` (as FUN_00521d20 walks it); 0 when the points end first */
inline int walkFromTail(Object016ab1d8 *path, float distance)
{
    int index = 0;
    Float4 direction(0.0f, 0.0f, 0.0f, 0.0f);
    Float4 at(path->FrontGoal);
    while (distance > 0.0f) {
        const float walked = FUN_0051b980(path, &at, 1, &index, &direction, 0);
        distance -= walked;
        if (walked == 0.0f)
            return 0;
    }
    return 1;
}

void FUN_00516350(Object016ab1d8 *part); /* derived name: the reset */
/* derived name: the path made again from its goals ("Ai2MakePath",
 * FUN_0031d9a0; "Ai2MovePath", FUN_00ab6db0); returns an int, 0 or 1 (`and
 * ebx, 1` before 0x51b36e); two base callers read it (0x3ad0eb, 0x3ad496) */
int FUN_0051afa0(Object016ab1d8 *path, float distance, int bySteps, int flag);
void FUN_0051b380(Object016ab1d8 *path); /* derived name: the cut to its lengths */
void FUN_005154c0(Object016ab1d8 *path); /* derived name: the points emptied */
/* derived name: `count` points made and put on the list, as one block when
 * `mode` is 1 */
void FUN_00516460(Object016ab1d8 *path, unsigned count, const int &mode);
/* derived name: the path made a copy of another: its points (made as
 * FUN_00516460 makes them in `mode`), the current one and its base, the
 * lengths, and the other's navigation mesh, or none with `withoutNavmesh`;
 * nothing is done when both are the same path */
void FUN_005155c0(Object016ab1d8 *path, const Object016ab1d8 *source, const int &mode,
                  int withoutNavmesh);
/* derived name: the list made again from `count` points (leaf_00516950.cpp) */
int FUN_00516950(Object016ab1d8 *path, const Float4A *points, unsigned count, unsigned current,
                 const Float4A &offset, int onNavmesh, const int &mode);
/* derived name: `backCount` points over `backLength` behind the current one
 * moved by `shift`, then `frontCount` over `frontLength` ahead; returns the
 * current one's index, backCount - 1 */
int FUN_00517520(Float4A *points, Object016ab1d8 *path, unsigned frontCount, unsigned backCount,
                 float shift, float frontLength, float backLength);
/* derived name: the path made of two others (leaf_00517c40.cpp; called by
 * FUN_00ab7f20, FUN_003d9300, FUN_0054de60 and FUN_010910c0, the two ints by
 * reference: a caller's temporaries each in its own slot, 0xab8187) */
void FUN_00517c40(Object016ab1d8 *path, Object016ab1d8 *from, Object016ab1d8 *to, float fromOffset,
                  float toOffset, float step, float blend, float extra, float frontLength,
                  float backLength, int count, const int &mode, const int &turnKind);

/* derived name: the current point and the lengths cleared and the points
 * emptied (0x517caf, 0x517d0a, 0x519432, 0x5155e3) */
inline void emptyPath(Object016ab1d8 *path)
{
    path->unknown270 = 0;
    path->unknown278 = 0.0f;
    path->FrontRest = 0.0f;
    path->BackRest = 0.0f;
    path->unknown2a0 = 0;
    FUN_005154c0(path);
}

void FUN_00516610(Object016ab1d8 *path); /* derived name */
int FUN_00515cd0(Object016ab1d8 *path);  /* derived name: the path made again */
void FUN_0051b500(Object016ab1d8 *path, u32 colour, u32 flags); /* derived name: drawn */
/* derived name: the relaxation of the points from the tail over a distance
 * (the script's "Ai2RelaxPath", FUN_00ab7dc0); the point it ended at */
PathPoint0051b980 *FUN_0051de70(Object016ab1d8 *path, float distance, float strength);

/* derived name: the path turned by a rotation and moved by an offset (the
 * script's "Ai2TransformPath", leaf_00ab82c0.cpp; FUN_003a7c40 moves it up
 * or down to the navigation mesh with the identity) */
void FUN_00519da0(Object016ab1d8 *path, const Float4A &rotation, float x, float y, float z);

extern Type00503fb0 *D_57dad78; /* derived name: the path's type */

/* derived name: a path made under a name (FUN_00cbc5a0, mode 1): the type is
 * read after the name is made (`mov rsi, [rip]` at 0x109dd40 and 0x31dce3,
 * behind the interning) */
inline Object016ab1d8 *makePath(Object05945a38 *objects, const Name &name)
{
    return static_cast<Object016ab1d8 *>(FUN_00cbc5a0(objects, D_57dad78, name, 1));
}

/* derived name: the path's curvature from its current point along `first`
 * to `second` (forward when `second` is not negative, back along the points
 * otherwise): the least and the mean radius of the points FUN_0051f6a0
 * answers for, 1 when there was one (leaf_00ab2e00.cpp; "Ai2EvalPathCurv",
 * leaf_00ab87b0.cpp) */
int FUN_00ab2e00(Object016ab1d8 *path, float first, float second, float *minRadius,
                 float *averageRadius);

/* derived name: `count` points shared out over the lengths behind and ahead of
 * a path's current point, one more than fits on each side (in line in
 * FUN_00517c40, 0x517fa0 on, and in FUN_00519b10, 0x519bfd on: the same sum,
 * products and order in both; leaf_0051b500.cpp) */
void pointCounts(float back, float front, int count, int &backCount, int &frontCount);

/* derived name: the point `along` lies on, walked by the points' lengths
 * from `point` ahead (along above 0) or behind it (below 0), `offset` set
 * to where on that point's length it lies. 0 when the points end first. */
inline PathPoint0051b980 *pointAlong(PathPoint0051b980 *point, float along, float &offset)
{
    if (!point)
        return 0;
    if (along == 0.0f) {
        offset = 0.0f;
        return point;
    }
    if (along > 0.0f) {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
    } else {
        along = -along;
        for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
             point = static_cast<PathPoint0051b980 *>(point->previous8)) {
            if (!(along > point->length10)) {
                offset = point->length10 - along;
                return point;
            }
            along -= point->length10;
        }
    }
    return 0;
}

#endif
