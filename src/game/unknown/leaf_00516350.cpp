/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ab1d8.h"

extern Type00503fb0 *D_57c9b08; /* derived name: the "DebugGeometry" type */

/* FUN_00515850: the members made (the arrays, the list's ends, the
 * references), the fields set, the reference at +0x400 emptied, a
 * "DebugGeometry" made under the empty name for +0x290 with its bit 4 of
 * +0x38 set, then FUN_00515cd0. The fields in the base's store order. */
// NONMATCHING: equal in a mini (this unit, leaf_00cbc5a0.cpp, leaf_0139e0d0.cpp, func_00503fb0.cpp) but
// for SLP's 16-store chunks (SLPVectorizer.cpp:4028): +0x2c8 is the block's 7th simple store here, the
// base's 10th (it vectorizes +0x2c8..+0x2d4 only, then +0x310 as 8 and +0x330 as 4), so here +0x2c8..+0x2e4
// go as one ymm and +0x314 starts the next run. Three more simple stores before +0x2c8 in the base: the
// likeliest, +0x280, +0x288 and +0x290 kept out of a memset (the DAG gives the same xmm and qword). Next:
// what keeps those three stores apart for MemCpyOpt.
// Round 1557D, against the registered RenderExt/DebugGeometry: single-unit 16/209, 1049 bytes; unchanged.
Object016ab1d8::Object016ab1d8(const Name &name) : Object016b85e0(name), head280(0), tail288(0)
{
    pointsMode = 0;
    BehaviorFlag = 0;
    DebugDraw = 0;
    BasePos = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    BaseDir = Float4(0.0f, 0.0f, 1.0f, 0.0f);
    FrontGoal = Float4A(1.0f, 0.0f, 0.0f, 0.0f);
    BackGoal = Float4A(-1.0f, -0.0f, -0.0f, 0.0f);
    FrontGoalTransitOffset = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    BackGoalTransitOffset = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    PathQuerySExtents = Float4A(5.0f, 5.0f, 5.0f, 1.0f);
    PathQueryGExtents = Float4A(5.0f, 5.0f, 5.0f, 1.0f);
    FrontLen = 6.0f;
    BackLen = 2.0f;
    Interval = 0.2f;
    TurnRadius = 1.5f;
    HeadLength = 0.2f;
    BodySize = 0.5f;
    ClimbHeight = -1.0f;
    RestLineDistanceToFrontGoal = 0.0f;
    RestLineDistanceToBackGoal = 0.0f;
    unknown3b4 = 0;
    vector3c0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown3d0 = 0;
    NextTarget = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknown258 = 0;
    unknown260 = 0;
    WallSensorRadiusMul = 1.5f;
    WallSensorOffsetMul = 1.0f;
    WallSensorDivision = 6;
    WallSeparationForce = 1.0f;
    WallBreakThreshold = 1.0f;
    YParam = Float4A(6.0f, 0.1f, 0.8f, 0.0f);
    unknown3f0 = 1;
    FlatMode = 0;
    TestMoveSpeed = 0.05f;
    TestReset = 0;
    unknown298 = 1;
    Navmesh.clear();
    PointsSerializeBaseIndex = -1;
    child290.set(static_cast<Object016ba190 *>(D_5945a38->object(Name(), D_57c9b08)));
    child290.get()->renderableFlags |= 0x10;
    FUN_00515cd0(this);
}

/* derived name: the part reset: its values cleared, FUN_005154c0 run over
 * it and its child taken out under the world's write lock, held by a
 * WorldWriteLock05938c40 (the unlock at the end is a call the function
 * returns from, 0x516427) */
void FUN_00516350(Object016ab1d8 *part) /* derived name */
{
    part->unknown270 = 0;
    part->unknown278 = 0;
    part->FrontRest = 0.0f;
    part->BackRest = 0.0f;
    part->unknown2a0 = 0;
    FUN_005154c0(part);
    Object016b9108 *child = part->child290.get();
    WorldWriteLock05938c40 lock;
    part->removeChild(child);
}

/* FUN_00515fc0, the complete destructor (tlg_game_object016ab1d8.h): the
 * reset, then the members, last first, and the base */
// NONMATCHING: 211/218 in a mini module (this unit, leaf_00ebf3f0.cpp, func_00d8f040.cpp): only the
// base's destructor is a call where the base jumps to it (`jmp 0xc55550`). Here the reset is inlined
// at the unit stage, its lock's address escapes and TailCallElim marks no later call; with the
// destructor in a unit of its own (round 844C) the tail call is marked but the link does not inline
// the reset (the base does). Next: what lets the link inline the reset into a destructor of another unit.
// Round 1557D, against the registered RenderExt/DebugGeometry: single-unit 5/217, 606 bytes; unchanged.
Object016ab1d8::~Object016ab1d8()
{
    FUN_00516350(this);
}

/* derived name; its note stands at the declaration */
void Object016ab1d8::copySettings(const Object016ab1d8 *source)
{
    FrontGoal = source->FrontGoal;
    BackGoal = source->BackGoal;
    FrontGoalTransitOffset = source->FrontGoalTransitOffset;
    BackGoalTransitOffset = source->BackGoalTransitOffset;
    FrontLen = source->FrontLen;
    BackLen = source->BackLen;
    TurnRadius = source->TurnRadius;
    Interval = source->Interval;
    WallSensorDivision = source->WallSensorDivision;
    WallSensorOffsetMul = source->WallSensorOffsetMul;
    WallSensorRadiusMul = source->WallSensorRadiusMul;
    WallSeparationForce = source->WallSeparationForce;
    WallBreakThreshold = source->WallBreakThreshold;
    unknown3b4 = source->unknown3b4;
    vector3c0 = source->vector3c0;
}
