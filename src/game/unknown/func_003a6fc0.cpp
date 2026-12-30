/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a8e30.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_003a6fc0 is this file's static initializer, func_012b3e30.cpp's
 * twin up to its last object. It builds the vector constants of tlg_game_vector.h
 * into the file's own copies (config/header_statics.base.txt), then 3 names from
 * strings, in this order, each registered with Name's destructor (0x1331800), then
 * the file's own float: the sine of 55 degrees, through _FSin at start-up.
 * FUN_0039de50 reads it. */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d1580(D_15ca420, false);
Name D_57d1584(D_15cb5dd, false);
Name D_57d1588(D_15cb5e6, false);
static const float D_57d1480 = sin(0.9599311f);

/* the fields in the order they are registered, then room made in the arrays
 * and the wall scan's 24 queries allocated. A function of its own, whose one
 * call the link inlines (0x397c54 to the constructor's end): the addresses of
 * +0x638 and +0x640, emptied by the constructor, are made with the
 * construction's (0x397a9a, 0x397b0e), those of the eight references emptied
 * here are made where they are emptied (0x397ed4, 0x397f94 ..) */
inline void Object016a8e30::resetFields()
{
    isDiscretePathMode = 0;
    reqDiscretePathMode = 0;
    unknown88 = 0;
    totalFrontLen = 2.0f;
    totalBackLen = 2.0f;
    cutFrontLen = 4.0f;
    frontFullLen = 5.5f;
    minBackLen = 2.0f;
    apDetourReconizeLen = 5.0f;
    pathCurvatures.removeAll();
    dpBehaviorFlags = 1;
    dpHeadLength = 0.2f;
    dpBodySize = 0.5f;
    suspendTick = 0;
    suspendReqMakePath = 0;
    readyAp = 0;
    readyBuild = 0;
    readyExtend = 0;
    readyUpdate = 0;
    readyBhvPathRefresh = 0;
    moveFront = 1;
    canViewGoal = 0;
    canViewDestination = 0;
    unknown108 = 0;
    onRefresh = 0;
    unknown110 = 0;
    unknown114 = 0;
    unknown11c = 0;
    unknown120 = 0;
    unknown130.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown118 = 1;
    onSuddenBrake = 0;
    unknown144 = 0;
    unknown148 = 0;
    unknown14c = 0;
    unknown150 = 0;
    unknown160 = 0;
    unknown164 = 0;
    unknown168 = 0;
    unknown16c = 0;
    isInjuredMode = 0;
    wbEscFromNarrow = 0;
    unknown178 = 0;
    unknown17c = 0;
    reqSkipPathUpdate = 0;
    isOutOfNavmesh = 0;
    isSafeFollowPath = 1;
    isRecoverFollowPath = 0;
    followFailPos.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown1a0 = 0;
    safeTurnPath = 1;
    helpTurnPath = 0;
    existsWalkTurn = 0;
    existsLightWalkTurn = 0;
    unknown210 = 0;
    walkTurnDir = 0;
    unknown218 = 0;
    unknown21c = 0;
    unsafePointOnPath = 0;
    values268.clearOwned(32);
    turnCheckRayL = 0.0f;
    hasKnot = 0;
    isCharaInPillarArea = 0;
    foundDetourPillarRoute = 0;
    values250.clearOwned(64);
    unknown7cc = 0;
    unknown310.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown320.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown330.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown340 = 0.0f;
    unknown344 = 0.0f;
    unknown348 = 0.0f;
    unknown34c = 0.0f;
    unknown350.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown360 = 0;
    unknown370.set(0.0f, 0.0f, 0.0f, 0.0f);
    reference3b0.clear();
    reference3b8.clear();
    unknown3c0.set(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                   lane(VECTOR_W.v, 3));
    reference3d0.clear();
    reference3d8.clear();
    unknown3e0.set(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                   lane(VECTOR_W.v, 3));
    reference3f0.clear();
    reference3f8.clear();
    unknown400.set(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                   lane(VECTOR_W.v, 3));
    reference410.clear();
    reference418.clear();
    unknown420.set(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                   lane(VECTOR_W.v, 3));
    unknown430 = 3.0f;
    unknown434 = 45.0f;
    unknown470 = 0.0f;
    unknown454 = 0.0f;
    unknown490 = 0;
    unknown4b0 = 0;
    unknown450 = 0;
    unknown474 = 0;
    unknown4d4 = 0;
    unknown4d0 = 0;
    unknown4d8 = 0;
    unknown5a0 = 0;
    reqResetPath = 0;
    reqBuildStraight = 0;
    unknown5ac = 0;
    flipDiscretePath = 0;
    flipFreeMoveGoalPath = 0;
    unknownec = 0;
    flipTurnPath = 0;
    flipNearSlidePath = 0;
    unknownf8 = 0;
    dynamicFitPath = 0;
    wallRadiusMulMin = 0.1f;
    wallSepForceMin = 0.5f;
    paramSetsMaxDistnace = 12.0f;
    pillarAreaWallRadiusMulMin = 0.5f;
    pillarAreaWallSepForceMin = 1.0f;
    biasWallSensorRadius = 2.0f;
    biasWallSepForce = 1.0f;
    biasTurnMargin = 4.0f;
    isCrossAprVol = 0;
    toCrossAprVolDist = 0.0f;
    unknown5ec = 0;
    dbgWallSensorRadius = 0.0f;
    dbgWallSensorRadiusMul = 0.0f;
    buildRevPathStart = 0;
    buildRevPathIsFinish = 0;
    buildRevPathStraightAngle = 0.0f;
    buildRevPathOnTurnEdge = 0;
    unknown600 = 0;
    buildWbPathStart = 0;
    buildWbPathIsFinish = 0;
    useWalkbackPath = 0;
    readyBuildActionPath = 0;
    unknown3760 = 0;
    passVerify = 1;
    pathLen = 0.0f;
    toGoalPathLen = 0.0f;
    relaxLevel = 0;
    useDestDP = 0;
    reqUseGoalDP = 0;
    reqDisableGoalControl = 0;
    unknown654 = 0;
    isActionArea = 0;
    isSpApproach = 0;
    isSpAprArea = 0;
    isSpCounterApr = 0;
    unknown668 = 0;
    isOnAwkeFromEscape = 0;
    isOnTurnEdge = 0;
    frontTransitionOffset.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown690.set(0.0f, 0.0f, 0.0f, 0.0f);
    enabledControlFrontGoal = 1;
    selectPrioBehaviorPath = 0;
    disableKeepBodyLengthUntilXZAnim = 0;
    poseLimitScale = 1.0f;
    unknown6b0 = 0;
    lastPoseLimitScale = -1.0f;
    interpolateRotDir = 0;
    freemoveFrontMove = 1;
    freemoveAlongBhvPath = 0;
    freemoveAlongLinePath = 0;
    lastFreemoveAlongLinePath = 0;
    freemoveWanderingBack = 0;
    reqFreemoveWanderingBack = 0;
    freemoveLimitScaleRatio = 1.0f;
    freemoveCurvFixCutLen = 3.4f;
    freemoveCurvMaxTurnRadius = 2.4f;
    freemoveCurvProgressRate = 0.0f;
    freemoveCurvFixRotSclThr = 0.1f;
    freemoveBackRotFrontSmplRate = 0.0f;
    freemoveSclAmp = 0.5f;
    curAnimZProgress = 0.0f;
    tmpZProgress = -1.0f;
    freemoveFlags = 0;
    useJunctionRelay = 0;
    foundTurnRelayPoint = 0;
    reqWalkTurnProcessPathLock = 0;
    reqCancelWalkTurnProcessPathLock = 0;
    walkTurnProcessPathLock = 0;
    processState = 0;
    unknown7a4 = 0;
    unknown7a8 = 0;
    unknown7ac = 0;
    junctionRelayPos.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown3590 = -1;
    unknown35b8 = 0;
    unknown35bc = 0;
    unknown35c0 = 0;
    scanWallRayLength = 10.0f;
    scanWallStep = 0.6f;
    unknown35e0 = 0;
    wallInflActionGazeCancel = 0;
    wallInflActionGazeCancelExec = 0;
    wallInflTurnGazeControlExec = 0;
    wallInflTurnGazeControlWallDist = 0.0f;
    wallInflTurnGazeControlForward = 0.0f;
    unknown3624 = 0;
    unknown3680 = 0;
    wallInflGazeSuspendFlags = 0;
    dbgFlags = 0x325;
    dispFlags = 0;
    dispBreadCrumbFlags = 0;
    freemovePredictAnims.clear(8);
    names6f8.clear(16);
    values380.clearOwned(256);
    Element016a8e30_380 unset; /* its point is copied as it stands (0x398844 to 0x398868) */
    for (unsigned i = 0; i < values380.size(); ++i)
        values380[i] = unset;
    values398.clearOwned(16);
    values34c0.clearOwned(64);
    values34d8.clearOwned(64);
    values3560.clearOwned(36);
    values3578.clearOwned(36);
    unknown3534 = 12;
    wallInflSmplIntv = 0.6f;
    wallInflSrchArea = 2.0f;
    records3558 = new Member013455b0[24];
    wallInflExecSpace = 1.1f;
    wallInflReconizeArea = 6.0f;
    unknown3530 = 0;
    unknown353c = 0;
    wallInflGazeDstPointDist = 7.7f;
    wallInflGazePointNrmlDist = 7.7f;
    values588.clearOwned(64);
}

/* the constructor of the condor's path generator (tlg_game_object016a8e30.h,
 * registered "CondorPathGen"): its members made, the two detail paths
 * emptied, then every field given its first value (resetFields) */
// NONMATCHING: 10,562 bytes of 10,562, 1,788 of 1,796 instructions, in a mini with every callee's unit
// (round 2224C). Left, eight instructions with two registers exchanged: the loop over the 0x40-byte
// elements at +0x3a10 holds the array in rcx and the name's index in edx where the base has rdx and
// ecx (0x3975e0 to 0x39760b), the one difference FUN_00398d90 has too: the compiler hoists the locked
// decrement's -1 out of the loop. Equal, relocations included, with that constant's slot in the loop.
Object016a8e30::Object016a8e30(const Name &name)
    : Object016b9108(name), unknown28(0), unknown2c(-1), unknown30(0), gaze3640(VECTOR_W.floats()),
      unknown36d0(0), unknown36e0(0), unknown3750(0), unknown3754(0), unknown3758(0),
      unknown3a50(0), unknown3a80(0), unknown3a90(-1), unknown3aa0(0), unknown3aa4(0),
      unknown3aa8(0), unknown3c00(0)
{
    flags16 |= 1;
    reference638.clear();
    reference640.clear();
    resetFields();
}
