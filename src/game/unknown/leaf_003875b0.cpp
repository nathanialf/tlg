/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00387450.cpp, leaf_003875a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00387450(void *, const Name &name);
void FUN_003875a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorPathGen */
extern Type00503fb0 *D_57d0e68; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cc6e8 (guard 0x57cc6e0), 0x57cc728 (guard 0x57cc720)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &detailPathName() /* derived name */
{
    static Name D_57cc6e8("DetailPath", false);
    return D_57cc6e8;
}

inline const Name &condorPathGenName() /* derived name */
{
    static Name D_57cc728("CondorPathGen", false);
    return D_57cc728;
}

/* derived names: the named bits of "wallInflGazeSuspendFlags", "dbgFlags", "dispFlags", "freemoveFlags", "dispBreadCrumbFlags": guarded static slot tables (0x57d0e78, guard 0x57d0e70; 0x57d0fa0, guard 0x57d0f98; 0x57d10c8, guard 0x57d10c0; 0x57d11f0, guard 0x57d11e8; 0x57d1318, guard 0x57d1310; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &wallInflGazeSuspendFlagsNames057d0e78() /* derived name */
{
    static Object016c7020 D_57d0e78;
    return D_57d0e78;
}

inline Object016c7020 &dbgFlagsNames057d0fa0() /* derived name */
{
    static Object016c7020 D_57d0fa0;
    return D_57d0fa0;
}

inline Object016c7020 &dispFlagsNames057d10c8() /* derived name */
{
    static Object016c7020 D_57d10c8;
    return D_57d10c8;
}

inline Object016c7020 &freemoveFlagsNames057d11f0() /* derived name */
{
    static Object016c7020 D_57d11f0;
    return D_57d11f0;
}

inline Object016c7020 &dispBreadCrumbFlagsNames057d1318() /* derived name */
{
    static Object016c7020 D_57d1318;
    return D_57d1318;
}

/* derived names: the registration of the class "CondorPathGen" under "Object" (0x3c50 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "isDiscretePathMode" at +0x80 (kind 0x0, flags 0x1); "reqDiscretePathMode" at +0x84 (kind 0x0);
 * "totalFrontLen" at +0x8c (kind 0x4); "totalBackLen" at +0x90 (kind 0x4); "cutFrontLen" at +0x94
 * (kind 0x4); "frontFullLen" at +0x98 (kind 0x4); "minBackLen" at +0x9c (kind 0x4);
 * "apDetourReconizeLen" at +0xa0 (kind 0x4); "pathCurvatures" at +0xb0 (kind 0x4, flags 0x10000);
 * "dpBehaviorFlags" at +0xa4 (kind 0x1); "dpHeadLength" at +0xa8 (kind 0x4); "dpBodySize" at +0xac
 * (kind 0x4); "suspendTick" at +0xc8 (kind 0x0); "suspendReqMakePath" at +0xcc (kind 0x0);
 * "readyAp" at +0xd0 (kind 0x0); "readyBuild" at +0xd4 (kind 0x0); "readyExtend" at +0xd8 (kind
 * 0x0); "readyUpdate" at +0xdc (kind 0x0); "readyBhvPathRefresh" at +0xe0 (kind 0x0); "onRefresh"
 * at +0x10c (kind 0x0); "reqBuildStraight" at +0x5a8 (kind 0x0); "reqResetPath" at +0x5a4 (kind
 * 0x0); "flipDiscretePath" at +0xe4 (kind 0x0); "flipFreeMoveGoalPath" at +0xe8 (kind 0x0);
 * "flipTurnPath" at +0xf0 (kind 0x0); "flipNearSlidePath" at +0xf4 (kind 0x0); "reqSkipPathUpdate"
 * at +0x180 (kind 0x0); "moveFront" at +0xfc (kind 0x0); "canViewGoal" at +0x100 (kind 0x0);
 * "canViewDestination" at +0x104 (kind 0x0); "onSuddenBrake" at +0x140 (kind 0x0); "pathLen" at
 * +0x628 (kind 0x4); "toGoalPathLen" at +0x62c (kind 0x4); "relaxLevel" at +0x630 (kind 0x4);
 * "dynamicFitPath" at +0x5b0 (kind 0x0); "wallRadiusMulMin" at +0x5b4 (kind 0x4); "wallSepForceMin"
 * at +0x5b8 (kind 0x4); "paramSetsMaxDistnace" at +0x764 (kind 0x4); "pillarAreaWallRadiusMulMin"
 * at +0x5bc (kind 0x4); "pillarAreaWallSepForceMin" at +0x5c0 (kind 0x4); "biasWallSensorRadius" at
 * +0x5c4 (kind 0x4); "biasWallSepForce" at +0x5c8 (kind 0x4); "biasTurnMargin" at +0x5e0 (kind
 * 0x4); "isCrossAprVol" at +0x5e4 (kind 0x0); "toCrossAprVolDist" at +0x5e8 (kind 0x4);
 * "dbgWallSensorRadius" at +0x798 (kind 0x4); "dbgWallSensorRadiusMul" at +0x79c (kind 0x4);
 * "buildRevPathStart" at +0x5f0 (kind 0x0); "buildRevPathIsFinish" at +0x5f4 (kind 0x0);
 * "buildRevPathStraightAngle" at +0x5f8 (kind 0x0); "buildRevPathOnTurnEdge" at +0x5fc (kind 0x0);
 * "buildWbPathStart" at +0x604 (kind 0x0); "buildWbPathIsFinish" at +0x608 (kind 0x0);
 * "walkbackGoal" at +0x610 (kind 0x7); "useWalkbackPath" at +0x620 (kind 0x0);
 * "readyBuildActionPath" at +0x624 (kind 0x0); "isSpApproach" at +0x65c (kind 0x0); "isSpAprArea"
 * at +0x660 (kind 0x0); "isSpCounterApr" at +0x664 (kind 0x0); "isActionArea" at +0x658 (kind 0x0);
 * "isOnAwkeFromEscape" at +0x66c (kind 0x0); "isOnTurnEdge" at +0x670 (kind 0x0); "isInjuredMode"
 * at +0x170 (kind 0x0); "wbEscFromNarrow" at +0x174 (kind 0x0); "frontTransitionOffset" at +0x680
 * (kind 0x7); "enabledControlFrontGoal" at +0x6a0 (kind 0x0); "selectPrioBehaviorPath" at +0x6a4
 * (kind 0x0); "disableKeepBodyLengthUntilXZAnim" at +0x6a8 (kind 0x0); "isOutOfNavmesh" at +0x184
 * (kind 0x0); "isSafeFollowPath" at +0x188 (kind 0x0); "isRecoverFollowPath" at +0x18c (kind 0x0);
 * "followFailPos" at +0x190 (kind 0x7); "safeTurnPath" at +0x200 (kind 0x0); "helpTurnPath" at
 * +0x204 (kind 0x0); "existsWalkTurn" at +0x208 (kind 0x0); "existsLightWalkTurn" at +0x20c (kind
 * 0x0); "walkTurnDir" at +0x214 (kind 0x0); "unsafePointOnPath" at +0x220 (kind 0x4);
 * "turnCheckRayL" at +0x240 (kind 0x4); "hasKnot" at +0x244 (kind 0x0); "isCharaInPillarArea" at
 * +0x248 (kind 0x0); "foundDetourPillarRoute" at +0x24c (kind 0x0); "bhvPathFrontPos" at +0x280
 * (kind 0x7); "bhvPathFrontDir" at +0x290 (kind 0x7); "bhvPathBackPos" at +0x2a0 (kind 0x7);
 * "frontBodyPos" at +0x2b0 (kind 0x7); "frontBodyDir" at +0x2c0 (kind 0x7); "backBodyPos" at +0x2d0
 * (kind 0x7); "backBodyDir" at +0x2e0 (kind 0x7); "frontCutPos" at +0x2f0 (kind 0x7); "frontCutDir"
 * at +0x300 (kind 0x7); "reqWalkTurnProcessPathLock" at +0x7c0 (kind 0x0);
 * "reqCancelWalkTurnProcessPathLock" at +0x7c4 (kind 0x0); "walkTurnProcessPathLock" at +0x7c8
 * (kind 0x0, flags 0x1); "poseLimitScale" at +0x6ac (kind 0x4); "lastPoseLimitScale" at +0x6b8
 * (kind 0x4); "interpolateRotDir" at +0x6d8 (kind 0x1); "freemoveAlongBhvPath" at +0x72c (kind
 * 0x0); "freemoveAlongLinePath" at +0x730 (kind 0x0); "lastFreemoveAlongLinePath" at +0x734 (kind
 * 0x0); "freemoveWanderingBack" at +0x738 (kind 0x0); "reqFreemoveWanderingBack" at +0x73c (kind
 * 0x0); "freemovePredictAnims" at +0x6e0 (kind 0xa, flags 0x10000); "freemovePredictCmds" at +0x710
 * (kind 0x1, flags 0x10000); "freemoveFrontMove" at +0x728 (kind 0x0); "freemoveLimitScaleRatio" at
 * +0x744 (kind 0x4); "freemoveCurvFixCutLen" at +0x748 (kind 0x4); "freemoveCurvMaxTurnRadius" at
 * +0x74c (kind 0x4); "freemoveCurvProgressRate" at +0x750 (kind 0x4); "freemoveCurvFixRotSclThr" at
 * +0x754 (kind 0x4); "freemoveBackRotFrontSmplRate" at +0x740 (kind 0x4); "freemoveSclAmp" at
 * +0x758 (kind 0x4); "tmpZProgress" at +0x760 (kind 0x4); "curAnimZProgress" at +0x75c (kind 0x4);
 * "useJunctionRelay" at +0x820 (kind 0x0); "foundTurnRelayPoint" at +0x824 (kind 0x0);
 * "junctionRelayPos" at +0x840 (kind 0x7); "toRelayRouteDir" at +0x830 (kind 0x7); "goalDP" at
 * +0x638 (kind 0xc); "destDP" at +0x640 (kind 0xc); "useDestDP" at +0x648 (kind 0x0);
 * "reqUseGoalDP" at +0x64c (kind 0x0); "reqDisableGoalControl" at +0x650 (kind 0x0); "passVerify"
 * at +0x3764 (kind 0x0); "scanWallRayLength" at +0x34f0 (kind 0x4); "scanWallStep" at +0x34f4 (kind
 * 0x4); "wallInflSmplIntv" at +0x3538 (kind 0x4); "wallInflSrchArea" at +0x3550 (kind 0x4);
 * "wallInflReconizeArea" at +0x35b4 (kind 0x4); "wallInflExecSpace" at +0x35b0 (kind 0x4);
 * "wallInflGazeDstPointDist" at +0x35c4 (kind 0x4); "wallInflGazePointNrmlDist" at +0x35c8 (kind
 * 0x4); "wallInflActionGazeCancel" at +0x3610 (kind 0x0); "wallInflActionGazeCancelExec" at +0x3614
 * (kind 0x0); "wallInflTurnGazeControlExec" at +0x3618 (kind 0x0);
 * "wallInflTurnGazeControlWallDist" at +0x361c (kind 0x4); "wallInflTurnGazeControlForward" at
 * +0x3620 (kind 0x0); "wallInflGazeSuspendFlags" at +0x36c0 (kind 0x1, on the table
 * wallInflGazeSuspendFlagsNames); "processState" at +0x7a0 (kind 0x0); "dbgFlags" at +0x3a28 (kind
 * 0x1, on the table dbgFlagsNames); "dispFlags" at +0x3a2c (kind 0x1, on the table dispFlagsNames);
 * "freemoveFlags" at +0x3b2c (kind 0x1, on the table freemoveFlagsNames); "dispBreadCrumbFlags" at
 * +0x3b28 (kind 0x1, on the table dispBreadCrumbFlagsNames); "wallSensorRadiusParamSets" at +0x768
 * (kind 0x5, flags 0x10000); then the registry's entry (0x396297) */
// NONMATCHING: module only: 12548/12551 in the wide mini with leaf_00d0c810.cpp, 61058 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_003875b0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57d0e68) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x1, Name("isDiscretePathMode", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqDiscretePathMode", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("totalFrontLen", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("totalBackLen", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("cutFrontLen", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("frontFullLen", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("minBackLen", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("apDetourReconizeLen", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x10000, Name("pathCurvatures", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x1, 0x0, Name("dpBehaviorFlags", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("dpHeadLength", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("dpBodySize", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x0, 0x0, Name("suspendTick", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x0, 0x0, Name("suspendReqMakePath", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x0, 0x0, Name("readyAp", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x0, 0x0, Name("readyBuild", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x0, 0x0, Name("readyExtend", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x0, 0x0, Name("readyUpdate", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x0, 0x0, Name("readyBhvPathRefresh", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x0, 0x0, Name("onRefresh", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqBuildStraight", false), noTypeName(), 0x5a8);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqResetPath", false), noTypeName(), 0x5a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("flipDiscretePath", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x0, 0x0, Name("flipFreeMoveGoalPath", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x0, 0x0, Name("flipTurnPath", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x0, 0x0, Name("flipNearSlidePath", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqSkipPathUpdate", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x0, 0x0, Name("moveFront", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x0, 0x0, Name("canViewGoal", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x0, 0x0, Name("canViewDestination", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x0, 0x0, Name("onSuddenBrake", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathLen", false), noTypeName(), 0x628);
        fields.push(field);
        field.set(0x4, 0x0, Name("toGoalPathLen", false), noTypeName(), 0x62c);
        fields.push(field);
        field.set(0x4, 0x0, Name("relaxLevel", false), noTypeName(), 0x630);
        fields.push(field);
        field.set(0x0, 0x0, Name("dynamicFitPath", false), noTypeName(), 0x5b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallRadiusMulMin", false), noTypeName(), 0x5b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallSepForceMin", false), noTypeName(), 0x5b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("paramSetsMaxDistnace", false), noTypeName(), 0x764);
        fields.push(field);
        field.set(0x4, 0x0, Name("pillarAreaWallRadiusMulMin", false), noTypeName(), 0x5bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("pillarAreaWallSepForceMin", false), noTypeName(), 0x5c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("biasWallSensorRadius", false), noTypeName(), 0x5c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("biasWallSepForce", false), noTypeName(), 0x5c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("biasTurnMargin", false), noTypeName(), 0x5e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isCrossAprVol", false), noTypeName(), 0x5e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("toCrossAprVolDist", false), noTypeName(), 0x5e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("dbgWallSensorRadius", false), noTypeName(), 0x798);
        fields.push(field);
        field.set(0x4, 0x0, Name("dbgWallSensorRadiusMul", false), noTypeName(), 0x79c);
        fields.push(field);
        field.set(0x0, 0x0, Name("buildRevPathStart", false), noTypeName(), 0x5f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("buildRevPathIsFinish", false), noTypeName(), 0x5f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("buildRevPathStraightAngle", false), noTypeName(), 0x5f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("buildRevPathOnTurnEdge", false), noTypeName(), 0x5fc);
        fields.push(field);
        field.set(0x0, 0x0, Name("buildWbPathStart", false), noTypeName(), 0x604);
        fields.push(field);
        field.set(0x0, 0x0, Name("buildWbPathIsFinish", false), noTypeName(), 0x608);
        fields.push(field);
        field.set(0x7, 0x0, Name("walkbackGoal", false), noTypeName(), 0x610);
        fields.push(field);
        field.set(0x0, 0x0, Name("useWalkbackPath", false), noTypeName(), 0x620);
        fields.push(field);
        field.set(0x0, 0x0, Name("readyBuildActionPath", false), noTypeName(), 0x624);
        fields.push(field);
        field.set(0x0, 0x0, Name("isSpApproach", false), noTypeName(), 0x65c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isSpAprArea", false), noTypeName(), 0x660);
        fields.push(field);
        field.set(0x0, 0x0, Name("isSpCounterApr", false), noTypeName(), 0x664);
        fields.push(field);
        field.set(0x0, 0x0, Name("isActionArea", false), noTypeName(), 0x658);
        fields.push(field);
        field.set(0x0, 0x0, Name("isOnAwkeFromEscape", false), noTypeName(), 0x66c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isOnTurnEdge", false), noTypeName(), 0x670);
        fields.push(field);
        field.set(0x0, 0x0, Name("isInjuredMode", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x0, 0x0, Name("wbEscFromNarrow", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x7, 0x0, Name("frontTransitionOffset", false), noTypeName(), 0x680);
        fields.push(field);
        field.set(0x0, 0x0, Name("enabledControlFrontGoal", false), noTypeName(), 0x6a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("selectPrioBehaviorPath", false), noTypeName(), 0x6a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("disableKeepBodyLengthUntilXZAnim", false), noTypeName(), 0x6a8);
        fields.push(field);
        field.set(0x0, 0x0, Name("isOutOfNavmesh", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x0, 0x0, Name("isSafeFollowPath", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x0, 0x0, Name("isRecoverFollowPath", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x7, 0x0, Name("followFailPos", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x0, 0x0, Name("safeTurnPath", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x0, 0x0, Name("helpTurnPath", false), noTypeName(), 0x204);
        fields.push(field);
        field.set(0x0, 0x0, Name("existsWalkTurn", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x0, 0x0, Name("existsLightWalkTurn", false), noTypeName(), 0x20c);
        fields.push(field);
        field.set(0x0, 0x0, Name("walkTurnDir", false), noTypeName(), 0x214);
        fields.push(field);
        field.set(0x4, 0x0, Name("unsafePointOnPath", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x4, 0x0, Name("turnCheckRayL", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x0, 0x0, Name("hasKnot", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x0, 0x0, Name("isCharaInPillarArea", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x0, 0x0, Name("foundDetourPillarRoute", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x7, 0x0, Name("bhvPathFrontPos", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("bhvPathFrontDir", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x7, 0x0, Name("bhvPathBackPos", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("frontBodyPos", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("frontBodyDir", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("backBodyPos", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("backBodyDir", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("frontCutPos", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("frontCutDir", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqWalkTurnProcessPathLock", false), noTypeName(), 0x7c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqCancelWalkTurnProcessPathLock", false), noTypeName(), 0x7c4);
        fields.push(field);
        field.set(0x0, 0x1, Name("walkTurnProcessPathLock", false), noTypeName(), 0x7c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("poseLimitScale", false), noTypeName(), 0x6ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("lastPoseLimitScale", false), noTypeName(), 0x6b8);
        fields.push(field);
        field.set(0x1, 0x0, Name("interpolateRotDir", false), noTypeName(), 0x6d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("freemoveAlongBhvPath", false), noTypeName(), 0x72c);
        fields.push(field);
        field.set(0x0, 0x0, Name("freemoveAlongLinePath", false), noTypeName(), 0x730);
        fields.push(field);
        field.set(0x0, 0x0, Name("lastFreemoveAlongLinePath", false), noTypeName(), 0x734);
        fields.push(field);
        field.set(0x0, 0x0, Name("freemoveWanderingBack", false), noTypeName(), 0x738);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqFreemoveWanderingBack", false), noTypeName(), 0x73c);
        fields.push(field);
        field.set(0xa, 0x10000, Name("freemovePredictAnims", false), noTypeName(), 0x6e0);
        fields.push(field);
        field.set(0x1, 0x10000, Name("freemovePredictCmds", false), noTypeName(), 0x710);
        fields.push(field);
        field.set(0x0, 0x0, Name("freemoveFrontMove", false), noTypeName(), 0x728);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveLimitScaleRatio", false), noTypeName(), 0x744);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveCurvFixCutLen", false), noTypeName(), 0x748);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveCurvMaxTurnRadius", false), noTypeName(), 0x74c);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveCurvProgressRate", false), noTypeName(), 0x750);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveCurvFixRotSclThr", false), noTypeName(), 0x754);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveBackRotFrontSmplRate", false), noTypeName(), 0x740);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemoveSclAmp", false), noTypeName(), 0x758);
        fields.push(field);
        field.set(0x4, 0x0, Name("tmpZProgress", false), noTypeName(), 0x760);
        fields.push(field);
        field.set(0x4, 0x0, Name("curAnimZProgress", false), noTypeName(), 0x75c);
        fields.push(field);
        field.set(0x0, 0x0, Name("useJunctionRelay", false), noTypeName(), 0x820);
        fields.push(field);
        field.set(0x0, 0x0, Name("foundTurnRelayPoint", false), noTypeName(), 0x824);
        fields.push(field);
        field.set(0x7, 0x0, Name("junctionRelayPos", false), noTypeName(), 0x840);
        fields.push(field);
        field.set(0x7, 0x0, Name("toRelayRouteDir", false), noTypeName(), 0x830);
        fields.push(field);
        field.set(0xc, 0x0, Name("goalDP", false), detailPathName(), 0x638);
        fields.push(field);
        field.set(0xc, 0x0, Name("destDP", false), detailPathName(), 0x640);
        fields.push(field);
        field.set(0x0, 0x0, Name("useDestDP", false), noTypeName(), 0x648);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqUseGoalDP", false), noTypeName(), 0x64c);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqDisableGoalControl", false), noTypeName(), 0x650);
        fields.push(field);
        field.set(0x0, 0x0, Name("passVerify", false), noTypeName(), 0x3764);
        fields.push(field);
        field.set(0x4, 0x0, Name("scanWallRayLength", false), noTypeName(), 0x34f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("scanWallStep", false), noTypeName(), 0x34f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflSmplIntv", false), noTypeName(), 0x3538);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflSrchArea", false), noTypeName(), 0x3550);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflReconizeArea", false), noTypeName(), 0x35b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflExecSpace", false), noTypeName(), 0x35b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflGazeDstPointDist", false), noTypeName(), 0x35c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflGazePointNrmlDist", false), noTypeName(), 0x35c8);
        fields.push(field);
        field.set(0x0, 0x0, Name("wallInflActionGazeCancel", false), noTypeName(), 0x3610);
        fields.push(field);
        field.set(0x0, 0x0, Name("wallInflActionGazeCancelExec", false), noTypeName(), 0x3614);
        fields.push(field);
        field.set(0x0, 0x0, Name("wallInflTurnGazeControlExec", false), noTypeName(), 0x3618);
        fields.push(field);
        field.set(0x4, 0x0, Name("wallInflTurnGazeControlWallDist", false), noTypeName(), 0x361c);
        fields.push(field);
        field.set(0x0, 0x0, Name("wallInflTurnGazeControlForward", false), noTypeName(), 0x3620);
        fields.push(field);
        Object016c7020 &wallInflGazeSuspendFlagsTable = wallInflGazeSuspendFlagsNames057d0e78();
        if (wallInflGazeSuspendFlagsTable.size() == 0)
            wallInflGazeSuspendFlagsTable.set(Name("All"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &wallInflGazeSuspendFlagsTable,
                       Name("wallInflGazeSuspendFlags", false), 0x36c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("processState", false), noTypeName(), 0x7a0);
        fields.push(field);
        Object016c7020 &dbgFlagsTable = dbgFlagsNames057d0fa0();
        if (dbgFlagsTable.size() == 0) {
            dbgFlagsTable.set(Name("CircleTurnChk"), 0, 0, 0);
            dbgFlagsTable.set(Name("CirclePathChk"), 1, 0, 0);
            dbgFlagsTable.set(Name("VerifyPath"), 2, 0, 0);
            dbgFlagsTable.set(Name("ForceRefreshBhvPath"), 3, 0, 0);
            dbgFlagsTable.set(Name("ForceRefreshJunctionAssist"), 4, 0, 0);
            dbgFlagsTable.set(Name("NewJunctionAssist"), 5, 0, 0);
            dbgFlagsTable.set(Name("AlwaysApplyJunctionAssist"), 6, 0, 0);
            dbgFlagsTable.set(Name("PillarProcess"), 7, 0, 0);
            dbgFlagsTable.set(Name("AprGaze"), 8, 0, 0);
            dbgFlagsTable.set(Name("JobRefresh"), 9, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dbgFlagsTable, Name("dbgFlags", false), 0x3a28);
        fields.push(field);
        Object016c7020 &dispFlagsTable = dispFlagsNames057d10c8();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("Spchk"), 0, 0, 0);
            dispFlagsTable.set(Name("CmnPath"), 1, 0, 0);
            dispFlagsTable.set(Name("CircleTurnChk"), 2, 0, 0);
            dispFlagsTable.set(Name("JunctionAssist"), 3, 0, 0);
            dispFlagsTable.set(Name("BiasWallSensor"), 4, 0, 0);
            dispFlagsTable.set(Name("CalcPathRest"), 5, 0, 0);
            dispFlagsTable.set(Name("VerifyPath"), 6, 0, 0);
            dispFlagsTable.set(Name("FreemoveAlongLinePath"), 7, 0, 0);
            dispFlagsTable.set(Name("CheckKnot"), 8, 0, 0);
            dispFlagsTable.set(Name("CheckPathPull"), 9, 0, 0);
            dispFlagsTable.set(Name("ProcessPathDetail"), 10, 0, 0);
            dispFlagsTable.set(Name("CheckUnsafePath"), 11, 0, 0);
            dispFlagsTable.set(Name("WallInfluence"), 12, 0, 0);
            dispFlagsTable.set(Name("WallScan"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFlagsTable, Name("dispFlags", false), 0x3a2c);
        fields.push(field);
        Object016c7020 &freemoveFlagsTable = freemoveFlagsNames057d11f0();
        if (freemoveFlagsTable.size() == 0) {
            freemoveFlagsTable.set(Name("BodyCurvFix"), 0, 0, 0);
            freemoveFlagsTable.set(Name("SrchSafeScl"), 1, 0, 0);
            freemoveFlagsTable.set(Name("SclZero_FrontPrioRot"), 2, 0, 0);
            freemoveFlagsTable.set(Name("SclZero_AlongPath"), 3, 0, 0);
            freemoveFlagsTable.set(Name("SclZero_Hybrid"), 4, 0, 0);
            freemoveFlagsTable.set(Name("AlongPathOnly"), 5, 0, 0);
            freemoveFlagsTable.set(Name("DisableAlongPath"), 6, 0, 0);
            freemoveFlagsTable.set(Name("AlwaysAlongLinePath"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &freemoveFlagsTable, Name("freemoveFlags", false), 0x3b2c);
        fields.push(field);
        Object016c7020 &dispBreadCrumbFlagsTable = dispBreadCrumbFlagsNames057d1318();
        if (dispBreadCrumbFlagsTable.size() == 0) {
            dispBreadCrumbFlagsTable.set(Name("Enable"), 0, 0, 0);
            dispBreadCrumbFlagsTable.set(Name("FreemoveParams"), 1, 0, 0);
            dispBreadCrumbFlagsTable.set(Name("FreemoveGoalPath"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispBreadCrumbFlagsTable, Name("dispBreadCrumbFlags", false),
                       0x3b28);
        fields.push(field);
        field.set(0x5, 0x10000, Name("wallSensorRadiusParamSets", false), noTypeName(), 0x768);
        fields.push(field);
        fields.lock.unlock();
        D_57d0e68 = FUN_00cbb0e0(D_5945a38, condorPathGenName(), D_5949950[0].index, 0x3c50,
                                 &fields, 0x100, FUN_00387450, FUN_003875a0, 0, 0);
    }
    D_16dc090 = saved;
}
