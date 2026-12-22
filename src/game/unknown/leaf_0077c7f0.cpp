/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb8b0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0077c690.cpp, leaf_0077c7e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0077c690(void *, const Name &name);
void FUN_0077c7e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of DynamicsHang */
extern Type00503fb0 *D_5817c20; /* derived name */

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5818308 (guard 0x5818300), 0x58157a0 (guard 0x5815798)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &dynamicsHangName() /* derived name */
{
    static Name D_5818308("DynamicsHang", false);
    return D_5818308;
}

inline const Name &dynamicsCharacterName() /* derived name */
{
    static Name D_58157a0("DynamicsCharacter", false);
    return D_58157a0;
}

/* derived names: the named values of "slideMovePosDeltaFeatureFlags", "nonContactType", "checkTriangleAttributeForCorrectPosDelta", "dispFlags", "queryDispFlags", "moveableBoundaryDispFlags", "dispBridgeCheckPhase", "debugTrackingSkipReason": guarded static tables (0x5817c30, guard 0x5817c28, vtable 0x16c7020; 0x5817d58, guard 0x5817d50, vtable 0x16c73a8; 0x5817d98, guard 0x5817d90, vtable 0x16c7020; 0x5817ec0, guard 0x5817eb8, vtable 0x16c7020; 0x5817fe8, guard 0x5817fe0, vtable 0x16c7020; 0x5818110, guard 0x5818108, vtable 0x16c7020; 0x5818238, guard 0x5818230, vtable 0x16cb8b0; 0x58182d0, guard 0x58182c8, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &slideMovePosDeltaFeatureFlagsNames05817c30() /* derived name */
{
    static Object016c7020 D_5817c30;
    return D_5817c30;
}

inline Object016c73a8 &nonContactTypeNames05817d58() /* derived name */
{
    static Object016c73a8 D_5817d58;
    return D_5817d58;
}

inline Object016c7020 &checkTriangleAttributeForCorrectPosDeltaNames05817d98() /* derived name */
{
    static Object016c7020 D_5817d98;
    return D_5817d98;
}

inline Object016c7020 &dispFlagsNames05817ec0() /* derived name */
{
    static Object016c7020 D_5817ec0;
    return D_5817ec0;
}

inline Object016c7020 &queryDispFlagsNames05817fe8() /* derived name */
{
    static Object016c7020 D_5817fe8;
    return D_5817fe8;
}

inline Object016c7020 &moveableBoundaryDispFlagsNames05818110() /* derived name */
{
    static Object016c7020 D_5818110;
    return D_5818110;
}

inline Object016cb8b0 &dispBridgeCheckPhaseNames05818238() /* derived name */
{
    static Object016cb8b0 D_5818238;
    return D_5818238;
}

inline Object016c73f0 &debugTrackingSkipReasonNames058182d0() /* derived name */
{
    static Object016c73f0 D_58182d0;
    return D_58182d0;
}

/* derived names: the registration of the class "DynamicsHang" under "DynamicsCharacter" (0x780 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "BindBoneName" at +0x108 (kind 0xa, flags 0x2); "ragdollDirectionFitVerticalAngle" at +0x10c
 * (kind 0x4, flags 0x2); "stabilizeTime" at +0x110 (kind 0x4, flags 0x2); "stabilizeElapsedTime" at
 * +0x114 (kind 0x4, flags 0x3); "TrackingSkipTime" at +0x11c (kind 0x4, flags 0x2);
 * "TrackingSkipElapsedTime" at +0x120 (kind 0x4, flags 0x3); "TrackingSkipTimeLerpRatio" at +0x124
 * (kind 0x4, flags 0x3); "colliderIgnoreFilterTarget" at +0x150 (kind 0x1, on the table D_59460d0);
 * "maxRadius" at +0x154 (kind 0x4, flags 0x2); "radius" at +0x158 (kind 0x4, flags 0x2);
 * "sideWeightForAveraged" at +0x178 (kind 0x4, flags 0x2); "moveRadius" at +0x17c (kind 0x4, flags
 * 0x2); "maxSolveLength" at +0x180 (kind 0x4, flags 0x2); "filterDiscIndex" at +0x184 (kind 0x0,
 * flags 0x2); "lengthOfBridgeCheckOffset" at +0x188 (kind 0x4, flags 0x2);
 * "enableSlideMovePosDelta" at +0x18c (kind 0x0, flags 0x2); "slideMovePosDeltaFeatureFlags" at
 * +0x190 (kind 0x1, on the table slideMovePosDeltaFeatureFlagsNames);
 * "slideMovePosDeltaReverseThresholdAngle" at +0x194 (kind 0x4, flags 0x2);
 * "enableUpdateNonContact" at +0x198 (kind 0x0, flags 0x2);
 * "denyUpdateNonContactTargetAnimationStateNames" at +0x1a0 (kind 0xa, flags 0x10002);
 * "denyUpdateNonContactTargetAnimationStateUserData" at +0x1b8 (kind 0xa, flags 0x10002);
 * "nonContactType" at +0x1d0 (kind 0x0, on the table nonContactTypeNames); "nonContactAcceptWeight"
 * at +0x1d4 (kind 0x4, flags 0x2); "needsRdNodeNotFoundWarning" at +0x1d8 (kind 0x0, flags 0x2);
 * "applyAveragedTrans" at +0x1e0 (kind 0x0, flags 0x2); "enableSlopeAngleCalcByPointSampling" at
 * +0x1dc (kind 0x0, flags 0x2); "enableCancelFailureIfNonContact" at +0x1e4 (kind 0x0, flags 0x2);
 * "enableContactSolve" at +0x1f8 (kind 0x0, flags 0x2); "enableTrackingSolve" at +0x1fc (kind 0x0,
 * flags 0x2); "enableAttributeCheck" at +0x200 (kind 0x0, flags 0x2);
 * "checkTriangleAttributeForCorrectPosDelta" at +0x204 (kind 0x1, flags 0x2, on the table
 * checkTriangleAttributeForCorrectPosDeltaNames); "checkTriangleAttributeForAveragedTrans" at
 * +0x208 (kind 0x1, flags 0x2, on the table checkTriangleAttributeForCorrectPosDeltaNames);
 * "enableNotifyFailureToSensor" at +0x20c (kind 0x0, flags 0x2); "ragdollTurnAwayThresholdAngle" at
 * +0x214 (kind 0x4, flags 0x2); "condorGrabDummyAssetNames" at +0x220 (kind 0xa, flags 0x10002);
 * "dispFlags" at +0x6e8 (kind 0x1, on the table dispFlagsNames); "queryDispFlags" at +0x6ec (kind
 * 0x1, on the table queryDispFlagsNames); "moveableBoundaryDispFlags" at +0x6f0 (kind 0x1, on the
 * table moveableBoundaryDispFlagsNames); "dispTriangleIndex" at +0x6f4 (kind 0x0);
 * "dispConsecutiveIndex" at +0x6f8 (kind 0x0); "dispSegmentIndex" at +0x6fc (kind 0x0);
 * "dispAreaIndex" at +0x700 (kind 0x0); "dispDiscIndex" at +0x704 (kind 0x0); "dispSolveLoopIndex"
 * at +0x708 (kind 0x0); "dispBridgeCheckPhase" at +0x70c (kind 0x0, flags 0x2, on the table
 * dispBridgeCheckPhaseNames); "debugForceFailure" at +0x710 (kind 0x0, flags 0x2);
 * "debugTrackingSkipReason" at +0x714 (kind 0x0, flags 0x3, on the table
 * debugTrackingSkipReasonNames); "tracking_triIndex" at +0x470 (kind 0x0, flags 0x3);
 * "tracking_UV0" at +0x474 (kind 0x4, flags 0x3); "tracking_UV1" at +0x478 (kind 0x4, flags 0x3);
 * "tracking_localPos" at +0x330 (kind 0x7, flags 0x3); "next_tracking_triIndex" at +0x2c0 (kind
 * 0x0, flags 0x3); "next_tracking_UV0" at +0x2c4 (kind 0x4, flags 0x3); "next_tracking_UV1" at
 * +0x2c8 (kind 0x4, flags 0x3); "isFailure" at +0x23c (kind 0x0, flags 0x3); "isExceedsSlipRange"
 * at +0x240 (kind 0x0, flags 0x3); "isMoveable" at +0x244 (kind 0x0, flags 0x3); then the
 * registry's entry (0x78398f) */
void FUN_0077c7f0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5817c20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x2, Name("BindBoneName", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x2, Name("ragdollDirectionFitVerticalAngle", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x2, Name("stabilizeTime", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x3, Name("stabilizeElapsedTime", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x4, 0x2, Name("TrackingSkipTime", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x3, Name("TrackingSkipElapsedTime", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x4, 0x3, Name("TrackingSkipTimeLerpRatio", false), noTypeName(), 0x124);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("colliderIgnoreFilterTarget", false), 0x150);
        fields.push(field);
        field.set(0x4, 0x2, Name("maxRadius", false), noTypeName(), 0x154);
        fields.push(field);
        field.set(0x4, 0x2, Name("radius", false), noTypeName(), 0x158);
        fields.push(field);
        field.set(0x4, 0x2, Name("sideWeightForAveraged", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x4, 0x2, Name("moveRadius", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x4, 0x2, Name("maxSolveLength", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x0, 0x2, Name("filterDiscIndex", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x4, 0x2, Name("lengthOfBridgeCheckOffset", false), noTypeName(), 0x188);
        fields.push(field);
        Object016c7020 &slideMovePosDeltaFeatureFlagsTable =
            slideMovePosDeltaFeatureFlagsNames05817c30();
        if (slideMovePosDeltaFeatureFlagsTable.size() == 0)
            slideMovePosDeltaFeatureFlagsTable.set(Name("ExcludeReverseSlideOfOriginalDiretion"), 0,
                                                   0, 0);
        field.set(0x0, 0x2, Name("enableSlideMovePosDelta", false), noTypeName(), 0x18c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &slideMovePosDeltaFeatureFlagsTable,
                       Name("slideMovePosDeltaFeatureFlags", false), 0x190);
        fields.push(field);
        field.set(0x4, 0x2, Name("slideMovePosDeltaReverseThresholdAngle", false), noTypeName(),
                  0x194);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableUpdateNonContact", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0xa, 0x10002, Name("denyUpdateNonContactTargetAnimationStateNames", false),
                  noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0xa, 0x10002, Name("denyUpdateNonContactTargetAnimationStateUserData", false),
                  noTypeName(), 0x1b8);
        fields.push(field);
        Object016c73a8 &nonContactTypeTable = nonContactTypeNames05817d58();
        if (nonContactTypeTable.size() == 0) {
            nonContactTypeTable.add(Name("TrackingWeight"), 0);
            nonContactTypeTable.add(Name("MoveableWeight"), 1);
            nonContactTypeTable.add(Name("PartsGroupSelf"), 2);
            nonContactTypeTable.add(Name("PartsGroupLink"), 3);
        }
        field.setNamed(0x0, 0x0, &nonContactTypeTable, Name("nonContactType", false), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x2, Name("nonContactAcceptWeight", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x0, 0x2, Name("needsRdNodeNotFoundWarning", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x0, 0x2, Name("applyAveragedTrans", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableSlopeAngleCalcByPointSampling", false), noTypeName(),
                  0x1dc);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableCancelFailureIfNonContact", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableContactSolve", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableTrackingSolve", false), noTypeName(), 0x1fc);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableAttributeCheck", false), noTypeName(), 0x200);
        fields.push(field);
        Object016c7020 &checkTriangleAttributeForCorrectPosDeltaTable =
            checkTriangleAttributeForCorrectPosDeltaNames05817d98();
        if (checkTriangleAttributeForCorrectPosDeltaTable.size() == 0) {
            checkTriangleAttributeForCorrectPosDeltaTable.set(Name("Grabbable"), 0, 0, 0);
            checkTriangleAttributeForCorrectPosDeltaTable.set(Name("NotGrabbable"), 1, 0, 0);
            checkTriangleAttributeForCorrectPosDeltaTable.set(Name("NotGrabbableByIgnoreParts"), 2,
                                                              0, 0);
        }
        field.setNamed(0x1, 0x2, &checkTriangleAttributeForCorrectPosDeltaTable,
                       Name("checkTriangleAttributeForCorrectPosDelta", false), 0x204);
        fields.push(field);
        field.setNamed(0x1, 0x2, &checkTriangleAttributeForCorrectPosDeltaTable,
                       Name("checkTriangleAttributeForAveragedTrans", false), 0x208);
        fields.push(field);
        field.set(0x0, 0x2, Name("enableNotifyFailureToSensor", false), noTypeName(), 0x20c);
        fields.push(field);
        field.set(0x4, 0x2, Name("ragdollTurnAwayThresholdAngle", false), noTypeName(), 0x214);
        fields.push(field);
        field.set(0xa, 0x10002, Name("condorGrabDummyAssetNames", false), noTypeName(), 0x220);
        fields.push(field);
        Object016c7020 &dispFlagsTable = dispFlagsNames05817ec0();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("Disc"), 0, 0, 0);
            dispFlagsTable.set(Name("BoundingBox"), 1, 0, 0);
            dispFlagsTable.set(Name("Section"), 2, 0, 0);
            dispFlagsTable.set(Name("Normal"), 3, 0, 0);
            dispFlagsTable.set(Name("Mesh"), 4, 0, 0);
            dispFlagsTable.set(Name("Process"), 5, 0, 0);
            dispFlagsTable.set(Name("AreaSegments"), 6, 0, 0);
            dispFlagsTable.set(Name("AllSegments"), 7, 0, 0);
            dispFlagsTable.set(Name("BridgeCheck"), 8, 0, 0);
            dispFlagsTable.set(Name("BridgeCheckProcess"), 9, 0, 0);
            dispFlagsTable.set(Name("Averaged"), 10, 0, 0);
            dispFlagsTable.set(Name("Move"), 11, 0, 0);
            dispFlagsTable.set(Name("AdjustNearest"), 12, 0, 0);
            dispFlagsTable.set(Name("TrackingSove"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFlagsTable, Name("dispFlags", false), 0x6e8);
        fields.push(field);
        Object016c7020 &queryDispFlagsTable = queryDispFlagsNames05817fe8();
        if (queryDispFlagsTable.size() == 0) {
            queryDispFlagsTable.set(Name("Before"), 0, 0, 0);
            queryDispFlagsTable.set(Name("After"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &queryDispFlagsTable, Name("queryDispFlags", false), 0x6ec);
        fields.push(field);
        Object016c7020 &moveableBoundaryDispFlagsTable = moveableBoundaryDispFlagsNames05818110();
        if (moveableBoundaryDispFlagsTable.size() == 0) {
            moveableBoundaryDispFlagsTable.set(Name("AreaTriangle"), 0, 0, 0);
            moveableBoundaryDispFlagsTable.set(Name("AdjacentTriangle"), 1, 0, 0);
            moveableBoundaryDispFlagsTable.set(Name("BoundaryTriangleEdge"), 2, 0, 0);
            moveableBoundaryDispFlagsTable.set(Name("SlideMovePosDelta"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &moveableBoundaryDispFlagsTable,
                       Name("moveableBoundaryDispFlags", false), 0x6f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("dispTriangleIndex", false), noTypeName(), 0x6f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("dispConsecutiveIndex", false), noTypeName(), 0x6f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("dispSegmentIndex", false), noTypeName(), 0x6fc);
        fields.push(field);
        field.set(0x0, 0x0, Name("dispAreaIndex", false), noTypeName(), 0x700);
        fields.push(field);
        field.set(0x0, 0x0, Name("dispDiscIndex", false), noTypeName(), 0x704);
        fields.push(field);
        field.set(0x0, 0x0, Name("dispSolveLoopIndex", false), noTypeName(), 0x708);
        fields.push(field);
        Object016cb8b0 &dispBridgeCheckPhaseTable = dispBridgeCheckPhaseNames05818238();
        if (dispBridgeCheckPhaseTable.size() == 0) {
            dispBridgeCheckPhaseTable.add(Name("UnitDivide"), 0);
            dispBridgeCheckPhaseTable.add(Name("UnitOffset"), 1);
            dispBridgeCheckPhaseTable.add(Name("UnitConsecutiveOffset"), 2);
            dispBridgeCheckPhaseTable.add(Name("UnitSolveUnder"), 3);
            dispBridgeCheckPhaseTable.add(Name("RemoteOffset"), 4);
            dispBridgeCheckPhaseTable.add(Name("RemoteConsecutiveOffset"), 5);
            dispBridgeCheckPhaseTable.add(Name("RemoteSolveUnder"), 6);
            dispBridgeCheckPhaseTable.add(Name("RemoteCheck"), 7);
            dispBridgeCheckPhaseTable.add(Name("RemoteHit"), 8);
            dispBridgeCheckPhaseTable.add(Name("CombinedSolveUnder"), 9);
            dispBridgeCheckPhaseTable.add(Name("CombinedDivide"), 10);
            dispBridgeCheckPhaseTable.add(Name("Projection"), 11);
            dispBridgeCheckPhaseTable.add(Name("ProjectionHit"), 12);
            dispBridgeCheckPhaseTable.add(Name("ProjectionSolveUnder"), 13);
            dispBridgeCheckPhaseTable.add(Name("ProjectionDivide"), 14);
        }
        field.setNamed(0x0, 0x2, &dispBridgeCheckPhaseTable, Name("dispBridgeCheckPhase", false),
                       0x70c);
        fields.push(field);
        field.set(0x0, 0x2, Name("debugForceFailure", false), noTypeName(), 0x710);
        fields.push(field);
        Object016c73f0 &debugTrackingSkipReasonTable = debugTrackingSkipReasonNames058182d0();
        if (debugTrackingSkipReasonTable.size() == 0) {
            debugTrackingSkipReasonTable.add(Name("NextBridgeSkiped"), 0);
            debugTrackingSkipReasonTable.add(Name("CurrentBridgeSkiped"), 1);
            debugTrackingSkipReasonTable.add(Name("ChangedTrackingTriIndex"), 2);
        }
        field.setNamed(0x0, 0x3, &debugTrackingSkipReasonTable,
                       Name("debugTrackingSkipReason", false), 0x714);
        fields.push(field);
        field.set(0x0, 0x3, Name("tracking_triIndex", false), noTypeName(), 0x470);
        fields.push(field);
        field.set(0x4, 0x3, Name("tracking_UV0", false), noTypeName(), 0x474);
        fields.push(field);
        field.set(0x4, 0x3, Name("tracking_UV1", false), noTypeName(), 0x478);
        fields.push(field);
        field.set(0x7, 0x3, Name("tracking_localPos", false), noTypeName(), 0x330);
        fields.push(field);
        field.set(0x0, 0x3, Name("next_tracking_triIndex", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x4, 0x3, Name("next_tracking_UV0", false), noTypeName(), 0x2c4);
        fields.push(field);
        field.set(0x4, 0x3, Name("next_tracking_UV1", false), noTypeName(), 0x2c8);
        fields.push(field);
        field.set(0x0, 0x3, Name("isFailure", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0x0, 0x3, Name("isExceedsSlipRange", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x0, 0x3, Name("isMoveable", false), noTypeName(), 0x244);
        fields.push(field);
        fields.lock.unlock();
        D_5817c20 = FUN_00cbb0e0(D_5945a38, dynamicsHangName(), dynamicsCharacterName().index,
                                 0x780, &fields, 0x100, FUN_0077c690, FUN_0077c7e0, 0, 0);
    }
    D_16dc090 = saved;
}
