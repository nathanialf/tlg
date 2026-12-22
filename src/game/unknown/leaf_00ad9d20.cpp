/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object016ce938.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ad9bc0.cpp, leaf_00ad9d10.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ad9bc0(void *, const Name &name);
void FUN_00ad9d10(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationAssociationData */
extern Type00503fb0 *D_582d998; /* derived name */

/* derived names: tables defined elsewhere (D_5945e00, a pointer to a table, set by FUN_00cd66d0 at 0xcd6ae7, read once at 0xade448 and held for its two fields) */
extern Object016c7020 *D_5945e00;

/* derived name: the proxy states' names, stored after the fill (0xadbc11) and read by FUN_006e1f00,
 * FUN_00719c40, FUN_007d8880, FUN_00f8c8f0, FUN_00ffe8c0, FUN_01039fe0 and FUN_0126a510 */
extern Object016ce938 *D_582d990;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57fbe50 (guard 0x57fbe48)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationAssociationDataName() /* derived name */
{
    static Name D_57fbe50("AnimationAssociationData", false);
    return D_57fbe50;
}

/* derived names: the named values of "proxyState", "yawRotationSpace", "yawRotateOperation", "yawRotationDirection", "ledgeSelectedSensor", "hangSelectedSensor", "hangStabilizeAxis", "liftSelectedSensor", "ladderFeatureFlags", "attachParentType", "attachFeatureFlags", "ragdollTrunkTarget", "colliderFeatureFlags", "cameraMode", "xZProgress", "demoFeatureFlags", "detectSpaceUpAxis": guarded static tables (0x582d9a8, guard 0x582d9a0, vtable 0x16ce938; 0x582db60, guard 0x582db58, vtable 0x16c72e0; 0x582db90, guard 0x582db88, vtable 0x16c73a8; 0x582dbd0, guard 0x582dbc8, vtable 0x16c72e0; 0x582dc00, guard 0x582dbf8, vtable 0x16cb078; 0x582dc50, guard 0x582dc48, vtable 0x16c73a8; 0x582dc90, guard 0x582dc88, vtable 0x16c72e0; 0x582dcc0, guard 0x582dcb8, vtable 0x16c72e0; 0x582dcf0, guard 0x582dce8, vtable 0x16c7020; 0x582de18, guard 0x582de10, vtable 0x16c72e0; 0x582de48, guard 0x582de40, vtable 0x16c7020; 0x582df70, guard 0x582df68, vtable 0x16c73f0; 0x582dfa8, guard 0x582dfa0, vtable 0x16c7020; 0x582e0d0, guard 0x582e0c8, vtable 0x16cb078; 0x582e120, guard 0x582e118, vtable 0x16cb078; 0x582e170, guard 0x582e168, vtable 0x16c7020; 0x582e298, guard 0x582e290, vtable 0x16cb078; each registered
 * with its destructor through __cxa_atexit) */
inline Object016ce938 &proxyStateNames0582d9a8() /* derived name */
{
    static Object016ce938 D_582d9a8;
    return D_582d9a8;
}

inline Object016c72e0 &yawRotationSpaceNames0582db60() /* derived name */
{
    static Object016c72e0 D_582db60;
    return D_582db60;
}

inline Object016c73a8 &yawRotateOperationNames0582db90() /* derived name */
{
    static Object016c73a8 D_582db90;
    return D_582db90;
}

inline Object016c72e0 &yawRotationDirectionNames0582dbd0() /* derived name */
{
    static Object016c72e0 D_582dbd0;
    return D_582dbd0;
}

inline Object016cb078 &ledgeSelectedSensorNames0582dc00() /* derived name */
{
    static Object016cb078 D_582dc00;
    return D_582dc00;
}

inline Object016c73a8 &hangSelectedSensorNames0582dc50() /* derived name */
{
    static Object016c73a8 D_582dc50;
    return D_582dc50;
}

inline Object016c72e0 &hangStabilizeAxisNames0582dc90() /* derived name */
{
    static Object016c72e0 D_582dc90;
    return D_582dc90;
}

inline Object016c72e0 &liftSelectedSensorNames0582dcc0() /* derived name */
{
    static Object016c72e0 D_582dcc0;
    return D_582dcc0;
}

inline Object016c7020 &ladderFeatureFlagsNames0582dcf0() /* derived name */
{
    static Object016c7020 D_582dcf0;
    return D_582dcf0;
}

inline Object016c72e0 &attachParentTypeNames0582de18() /* derived name */
{
    static Object016c72e0 D_582de18;
    return D_582de18;
}

inline Object016c7020 &attachFeatureFlagsNames0582de48() /* derived name */
{
    static Object016c7020 D_582de48;
    return D_582de48;
}

inline Object016c73f0 &ragdollTrunkTargetNames0582df70() /* derived name */
{
    static Object016c73f0 D_582df70;
    return D_582df70;
}

inline Object016c7020 &colliderFeatureFlagsNames0582dfa8() /* derived name */
{
    static Object016c7020 D_582dfa8;
    return D_582dfa8;
}

inline Object016cb078 &cameraModeNames0582e0d0() /* derived name */
{
    static Object016cb078 D_582e0d0;
    return D_582e0d0;
}

inline Object016cb078 &xZProgressNames0582e120() /* derived name */
{
    static Object016cb078 D_582e120;
    return D_582e120;
}

inline Object016c7020 &demoFeatureFlagsNames0582e170() /* derived name */
{
    static Object016c7020 D_582e170;
    return D_582e170;
}

inline Object016cb078 &detectSpaceUpAxisNames0582e298() /* derived name */
{
    static Object016cb078 D_582e298;
    return D_582e298;
}

/* derived names: the registration of the class "AnimationAssociationData" under "Object" (0x210 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "ControlMode" at +0x24 (kind 0xa); "ProxyState" at +0x28 (kind 0x0, on the table
 * proxyStateNames); "DynamicsTransitTime" at +0x2c (kind 0x4); "GroundDetectRayOffsetMs" at +0x30
 * (kind 0x7); "GroundDetectRayStartOffset" at +0x40 (kind 0x4); "GroundDetectRayEndOffset" at +0x44
 * (kind 0x4); "YawRotationValidThreshold" at +0x48 (kind 0x4); "YawRotationSpace" at +0x4c (kind
 * 0x0, on the table yawRotationSpaceNames); "YawRotateOperation" at +0x50 (kind 0x0, on the table
 * yawRotateOperationNames); "YawRotationDirection" at +0x54 (kind 0x0, on the table
 * yawRotationDirectionNames); "YawRotationLimitAngularVelocity" at +0x58 (kind 0x4);
 * "YawRotationInertialDumper" at +0x5c (kind 0x4); "YawRotationAngularAcceleration" at +0x60 (kind
 * 0x4); "YawRotationInitialAngularVelocity" at +0x64 (kind 0x4); "PitchRotationValidThreshold" at
 * +0x68 (kind 0x4); "PitchRotationLimitAngularVelocity" at +0x6c (kind 0x4); "PitchLimitAngle" at
 * +0x70 (kind 0x4); "SlopeSlipLimitVelocity" at +0x74 (kind 0x4); "SlopeSlipDamping" at +0x78 (kind
 * 0x4); "IsSlopeSlipScaleByInput" at +0x7c (kind 0x0); "IsSlopeUseTrackingPointYAxis" at +0x80
 * (kind 0x0); "AttractedHelmetSlipVelocity" at +0x84 (kind 0x4);
 * "GeneralSensorOffsetByBoneUseSampledPose" at +0x88 (kind 0x0); "GeneralSensorOffsetByBoneName" at
 * +0x8c (kind 0xa); "Ledge_ValidAttribute" at +0x90 (kind 0x1, on the table D_5945e00);
 * "Ledge_Valid2ndAttribute" at +0x94 (kind 0x1, on the table D_5945e00); "Ledge_SelectedSensor" at
 * +0x98 (kind 0x0, on the table ledgeSelectedSensorNames); "Ledge_EnableContactSolve" at +0x9c
 * (kind 0x0); "Ledge_EnableStabilizeBaseCoord" at +0xa0 (kind 0x0); "terrainDifferenceOffset" at
 * +0xa4 (kind 0x4); "terrainDifferenceHeight" at +0xa8 (kind 0x4); "terrainDifferenceDiv" at +0xac
 * (kind 0x1); "Aerial_InheritMaxVelocityMs" at +0xb0 (kind 0x7);
 * "Aerial_InheritVelocityHorizontalRatio" at +0xc0 (kind 0x4);
 * "Aerial_InheritVelocityVerticalRatio" at +0xc4 (kind 0x4); "Aerial_InheritLerpTime" at +0xc8
 * (kind 0x4); "Aerial_FallMaxVelocityMs" at +0xe0 (kind 0x7);
 * "Aerial_GravityAccelerationConvergeToZeroTime" at +0xcc (kind 0x4); "Aerial_GravityLerpTime" at
 * +0xd0 (kind 0x4); "Aerial_ProxyCommandXzTranslationVelocityMs" at +0xf0 (kind 0x7);
 * "ForceMove_LimitYawAngle" at +0x100 (kind 0x4); "Deformable_SearchAngle" at +0x104 (kind 0x4);
 * "Chain_SelectedSensor" at +0x108 (kind 0x0, on the table ledgeSelectedSensorNames);
 * "Chain_ImpulseOffsetMs" at +0x110 (kind 0x7); "Rope_SelectedSensor" at +0x120 (kind 0x0, on the
 * table ledgeSelectedSensorNames); "Hang_SelectedSensor" at +0x124 (kind 0x0, on the table
 * hangSelectedSensorNames); "Hang_EnableStabilizeBaseCoord" at +0x128 (kind 0x0);
 * "Hang_StabilizeAxis" at +0x12c (kind 0x0, on the table hangStabilizeAxisNames);
 * "Hang_EnableUpdateNonContact" at +0x130 (kind 0x0); "Hang_CorrectPosDeltaImmediateApply" at
 * +0x134 (kind 0x0); "Hang_EnableContactSolveOfMeshSection" at +0x138 (kind 0x0);
 * "XzFitSlip_GrabbableOnlyAtRigidBody" at +0x13c (kind 0x0); "Swim_InheritVelocityHorizontalRatio"
 * at +0x140 (kind 0x4); "Swim_InheritVelocityVerticalRatio" at +0x144 (kind 0x4);
 * "Lift_SelectedSensor" at +0x148 (kind 0x0, on the table liftSelectedSensorNames);
 * "Ladder_FeatureFlags" at +0x14c (kind 0x1, on the table ladderFeatureFlagsNames);
 * "Attach_BindBone" at +0x150 (kind 0xa); "Attach_ParentBoneName" at +0x154 (kind 0xa);
 * "Attach_ParentType" at +0x158 (kind 0x0, on the table attachParentTypeNames);
 * "Attach_FeatureFlags" at +0x15c (kind 0x1, on the table attachFeatureFlagsNames);
 * "Ragdoll_TrunkTarget" at +0x160 (kind 0x0, on the table ragdollTrunkTargetNames);
 * "Proxy_Rotation" at +0x1a0 (kind 0x7, flags 0x20); "Proxy_Translation" at +0x1b0 (kind 0x7);
 * "Proxy_halfHeight" at +0x1c0 (kind 0x4); "Proxy_Radius" at +0x1c4 (kind 0x4);
 * "FrontSensor_Rotation" at +0x1d0 (kind 0x7, flags 0x20); "FrontSensor_Translation" at +0x1e0
 * (kind 0x7); "FrontSensor_halfHeight" at +0x1f0 (kind 0x4); "FrontSensor_Radius" at +0x1f4 (kind
 * 0x4); "Collider_FeatureFlags" at +0x204 (kind 0x1, on the table colliderFeatureFlagsNames);
 * "ColliderRigidBodyShapeInterpolateTime" at +0x200 (kind 0x4); "CameraMode" at +0x168 (kind 0x0,
 * on the table cameraModeNames); "XZProgress" at +0x164 (kind 0x0, on the table xZProgressNames);
 * "GlobalDemo_RegionName" at +0x208 (kind 0xa); "Demo_FeatureFlags" at +0x20c (kind 0x1, on the
 * table demoFeatureFlagsNames); "DetectSpace_ReferenceBoneName" at +0x16c (kind 0xa);
 * "DetectSpace_UpAxis" at +0x170 (kind 0x0, on the table detectSpaceUpAxisNames);
 * "DetectSpace_FrontAxis" at +0x174 (kind 0x0, on the table detectSpaceUpAxisNames);
 * "ValidWindForce" at +0x178 (kind 0x0); "ValidWaterForce" at +0x17c (kind 0x0); "EaseImpulseStart"
 * at +0x180 (kind 0x4); "EaseImpulseTime" at +0x184 (kind 0x4); "EaseImpulseOutStart" at +0x188
 * (kind 0x4); "EaseImpulseOutTime" at +0x18c (kind 0x4); "CarryConstraintUseLowerSensor" at +0x190
 * (kind 0x0); then the registry's entry (0xae5919) */
void FUN_00ad9d20()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582d998) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016ce938 &proxyStateTable = proxyStateNames0582d9a8();
        if (proxyStateTable.size() == 0) {
            proxyStateTable.add(Name("None"), 0);
            proxyStateTable.add(Name("Boot"), 1);
            proxyStateTable.add(Name("Default"), 2);
            proxyStateTable.add(Name("Hang"), 3);
            proxyStateTable.add(Name("HangMove"), 4);
            proxyStateTable.add(Name("HangRagdoll"), 5);
            proxyStateTable.add(Name("HangJumpReady"), 6);
            proxyStateTable.add(Name("XzFitSlip"), 7);
            proxyStateTable.add(Name("HoldSpear"), 8);
            proxyStateTable.add(Name("Jump"), 9);
            proxyStateTable.add(Name("Fall"), 10);
            proxyStateTable.add(Name("AutoFall"), 11);
            proxyStateTable.add(Name("Ledge"), 12);
            proxyStateTable.add(Name("LedgeTop"), 13);
            proxyStateTable.add(Name("LedgeEnd"), 14);
            proxyStateTable.add(Name("LedgeToLedge"), 15);
            proxyStateTable.add(Name("RopeToLedge"), 16);
            proxyStateTable.add(Name("Oops"), 17);
            proxyStateTable.add(Name("OopsFront"), 18);
            proxyStateTable.add(Name("OopsBack"), 19);
            proxyStateTable.add(Name("Crawl"), 20);
            proxyStateTable.add(Name("CrawlMove"), 21);
            proxyStateTable.add(Name("Rope"), 22);
            proxyStateTable.add(Name("RopeTurn"), 23);
            proxyStateTable.add(Name("RopeTop"), 24);
            proxyStateTable.add(Name("Ladder"), 25);
            proxyStateTable.add(Name("LadderTop"), 26);
            proxyStateTable.add(Name("LadderStart"), 27);
            proxyStateTable.add(Name("GroundNarrow"), 28);
            proxyStateTable.add(Name("Handrail"), 29);
            proxyStateTable.add(Name("Switch"), 30);
            proxyStateTable.add(Name("Lift"), 31);
            proxyStateTable.add(Name("Carry"), 32);
            proxyStateTable.add(Name("CarryConstraint"), 33);
            proxyStateTable.add(Name("Attach"), 34);
            proxyStateTable.add(Name("DirectLead"), 35);
            proxyStateTable.add(Name("GlobalDemo"), 36);
            proxyStateTable.add(Name("LocalDemo"), 37);
            proxyStateTable.add(Name("AiLocalDemo"), 38);
            proxyStateTable.add(Name("Chain"), 39);
            proxyStateTable.add(Name("ChainTop"), 40);
            proxyStateTable.add(Name("ChainStart"), 41);
            proxyStateTable.add(Name("WaterEnter"), 42);
            proxyStateTable.add(Name("WaterExit"), 43);
            proxyStateTable.add(Name("WaterSurface"), 44);
            proxyStateTable.add(Name("WaterUnder"), 45);
            proxyStateTable.add(Name("SwimCarry"), 46);
            proxyStateTable.add(Name("WallHide"), 47);
            proxyStateTable.add(Name("ForceMove"), 48);
            proxyStateTable.add(Name("Ragdoll"), 49);
            proxyStateTable.add(Name("Debug"), 50);
        }
        D_582d990 = &proxyStateTable;
        Object016c72e0 &yawRotationSpaceTable = yawRotationSpaceNames0582db60();
        if (yawRotationSpaceTable.size() == 0) {
            yawRotationSpaceTable.add(Name("ModelSpace"), 0);
            yawRotationSpaceTable.add(Name("WorldSpace"), 1);
        }
        Object016c73a8 &yawRotateOperationTable = yawRotateOperationNames0582db90();
        if (yawRotateOperationTable.size() == 0) {
            yawRotateOperationTable.add(Name("ViewAxisBase"), 0);
            yawRotateOperationTable.add(Name("ViewAxisOppositeBase"), 1);
            yawRotateOperationTable.add(Name("ViewAxisProjectionBase"), 2);
            yawRotateOperationTable.add(Name("MsAxisBase"), 3);
        }
        Object016c72e0 &yawRotationDirectionTable = yawRotationDirectionNames0582dbd0();
        if (yawRotationDirectionTable.size() == 0) {
            yawRotationDirectionTable.add(Name("Normal"), 0);
            yawRotationDirectionTable.add(Name("Inverse"), 1);
        }
        field.set(0xa, 0x0, Name("ControlMode", false), noTypeName(), 0x24);
        fields.push(field);
        field.setNamed(0x0, 0x0, &proxyStateTable, Name("ProxyState", false), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("DynamicsTransitTime", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x7, 0x0, Name("GroundDetectRayOffsetMs", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("GroundDetectRayStartOffset", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("GroundDetectRayEndOffset", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("YawRotationValidThreshold", false), noTypeName(), 0x48);
        fields.push(field);
        field.setNamed(0x0, 0x0, &yawRotationSpaceTable, Name("YawRotationSpace", false), 0x4c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &yawRotateOperationTable, Name("YawRotateOperation", false), 0x50);
        fields.push(field);
        field.setNamed(0x0, 0x0, &yawRotationDirectionTable, Name("YawRotationDirection", false),
                       0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("YawRotationLimitAngularVelocity", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("YawRotationInertialDumper", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("YawRotationAngularAcceleration", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("YawRotationInitialAngularVelocity", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("PitchRotationValidThreshold", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("PitchRotationLimitAngularVelocity", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("PitchLimitAngle", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("SlopeSlipLimitVelocity", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("SlopeSlipDamping", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsSlopeSlipScaleByInput", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsSlopeUseTrackingPointYAxis", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("AttractedHelmetSlipVelocity", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x0, 0x0, Name("GeneralSensorOffsetByBoneUseSampledPose", false), noTypeName(),
                  0x88);
        fields.push(field);
        field.set(0xa, 0x0, Name("GeneralSensorOffsetByBoneName", false), noTypeName(), 0x8c);
        fields.push(field);
        Object016c7020 *ledgeValidAttributeTable = D_5945e00;
        field.setNamed(0x1, 0x0, ledgeValidAttributeTable, Name("Ledge_ValidAttribute", false),
                       0x90);
        fields.push(field);
        field.setNamed(0x1, 0x0, ledgeValidAttributeTable, Name("Ledge_Valid2ndAttribute", false),
                       0x94);
        fields.push(field);
        Object016cb078 &ledgeSelectedSensorTable = ledgeSelectedSensorNames0582dc00();
        if (ledgeSelectedSensorTable.size() == 0) {
            ledgeSelectedSensorTable.add(Name("None"), 0);
            ledgeSelectedSensorTable.add(Name("Upper"), 1);
            ledgeSelectedSensorTable.add(Name("Lower"), 2);
            ledgeSelectedSensorTable.add(Name("Narrow"), 3);
            ledgeSelectedSensorTable.add(Name("LowerLeft"), 4);
            ledgeSelectedSensorTable.add(Name("LowerRight"), 5);
        }
        field.setNamed(0x0, 0x0, &ledgeSelectedSensorTable, Name("Ledge_SelectedSensor", false),
                       0x98);
        fields.push(field);
        field.set(0x0, 0x0, Name("Ledge_EnableContactSolve", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x0, 0x0, Name("Ledge_EnableStabilizeBaseCoord", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("terrainDifferenceOffset", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("terrainDifferenceHeight", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x1, 0x0, Name("terrainDifferenceDiv", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x7, 0x0, Name("Aerial_InheritMaxVelocityMs", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Aerial_InheritVelocityHorizontalRatio", false), noTypeName(),
                  0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Aerial_InheritVelocityVerticalRatio", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Aerial_InheritLerpTime", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x7, 0x0, Name("Aerial_FallMaxVelocityMs", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Aerial_GravityAccelerationConvergeToZeroTime", false),
                  noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Aerial_GravityLerpTime", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x7, 0x0, Name("Aerial_ProxyCommandXzTranslationVelocityMs", false), noTypeName(),
                  0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("ForceMove_LimitYawAngle", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("Deformable_SearchAngle", false), noTypeName(), 0x104);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ledgeSelectedSensorTable, Name("Chain_SelectedSensor", false),
                       0x108);
        fields.push(field);
        field.set(0x7, 0x0, Name("Chain_ImpulseOffsetMs", false), noTypeName(), 0x110);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ledgeSelectedSensorTable, Name("Rope_SelectedSensor", false),
                       0x120);
        fields.push(field);
        Object016c73a8 &hangSelectedSensorTable = hangSelectedSensorNames0582dc50();
        if (hangSelectedSensorTable.size() == 0) {
            hangSelectedSensorTable.add(Name("None"), 0);
            hangSelectedSensorTable.add(Name("Lower"), 1);
            hangSelectedSensorTable.add(Name("Leave"), 2);
            hangSelectedSensorTable.add(Name("Ground"), 3);
        }
        field.setNamed(0x0, 0x0, &hangSelectedSensorTable, Name("Hang_SelectedSensor", false),
                       0x124);
        fields.push(field);
        field.set(0x0, 0x0, Name("Hang_EnableStabilizeBaseCoord", false), noTypeName(), 0x128);
        fields.push(field);
        Object016c72e0 &hangStabilizeAxisTable = hangStabilizeAxisNames0582dc90();
        if (hangStabilizeAxisTable.size() == 0) {
            hangStabilizeAxisTable.add(Name("ZAxis"), 0);
            hangStabilizeAxisTable.add(Name("YAxis"), 1);
        }
        field.setNamed(0x0, 0x0, &hangStabilizeAxisTable, Name("Hang_StabilizeAxis", false), 0x12c);
        fields.push(field);
        field.set(0x0, 0x0, Name("Hang_EnableUpdateNonContact", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x0, 0x0, Name("Hang_CorrectPosDeltaImmediateApply", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x0, 0x0, Name("Hang_EnableContactSolveOfMeshSection", false), noTypeName(),
                  0x138);
        fields.push(field);
        field.set(0x0, 0x0, Name("XzFitSlip_GrabbableOnlyAtRigidBody", false), noTypeName(), 0x13c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Swim_InheritVelocityHorizontalRatio", false), noTypeName(),
                  0x140);
        fields.push(field);
        field.set(0x4, 0x0, Name("Swim_InheritVelocityVerticalRatio", false), noTypeName(), 0x144);
        fields.push(field);
        Object016c72e0 &liftSelectedSensorTable = liftSelectedSensorNames0582dcc0();
        if (liftSelectedSensorTable.size() == 0) {
            liftSelectedSensorTable.add(Name("None"), 0);
            liftSelectedSensorTable.add(Name("ApproachInterest"), 1);
        }
        field.setNamed(0x0, 0x0, &liftSelectedSensorTable, Name("Lift_SelectedSensor", false),
                       0x148);
        fields.push(field);
        Object016c7020 &ladderFeatureFlagsTable = ladderFeatureFlagsNames0582dcf0();
        if (ladderFeatureFlagsTable.size() == 0)
            ladderFeatureFlagsTable.set(Name("AvailableRotation"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &ladderFeatureFlagsTable, Name("Ladder_FeatureFlags", false),
                       0x14c);
        fields.push(field);
        field.set(0xa, 0x0, Name("Attach_BindBone", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0xa, 0x0, Name("Attach_ParentBoneName", false), noTypeName(), 0x154);
        fields.push(field);
        Object016c72e0 &attachParentTypeTable = attachParentTypeNames0582de18();
        if (attachParentTypeTable.size() == 0) {
            attachParentTypeTable.add(Name("None"), 0);
            attachParentTypeTable.add(Name("NearestSoldier"), 1);
        }
        field.setNamed(0x0, 0x0, &attachParentTypeTable, Name("Attach_ParentType", false), 0x158);
        fields.push(field);
        Object016c7020 &attachFeatureFlagsTable = attachFeatureFlagsNames0582de48();
        if (attachFeatureFlagsTable.size() == 0) {
            attachFeatureFlagsTable.set(Name("UnavailableRotationAdjust"), 0, 0, 0);
            attachFeatureFlagsTable.set(Name("PreventPenetrationWhenLeaved"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &attachFeatureFlagsTable, Name("Attach_FeatureFlags", false),
                       0x15c);
        fields.push(field);
        Object016c73f0 &ragdollTrunkTargetTable = ragdollTrunkTargetNames0582df70();
        if (ragdollTrunkTargetTable.size() == 0) {
            ragdollTrunkTargetTable.add(Name("Auto"), 0);
            ragdollTrunkTargetTable.add(Name("Up"), 1);
            ragdollTrunkTargetTable.add(Name("Front"), 2);
        }
        field.setNamed(0x0, 0x0, &ragdollTrunkTargetTable, Name("Ragdoll_TrunkTarget", false),
                       0x160);
        fields.push(field);
        field.set(0x7, 0x20, Name("Proxy_Rotation", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("Proxy_Translation", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Proxy_halfHeight", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Proxy_Radius", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x7, 0x20, Name("FrontSensor_Rotation", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("FrontSensor_Translation", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("FrontSensor_halfHeight", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("FrontSensor_Radius", false), noTypeName(), 0x1f4);
        fields.push(field);
        Object016c7020 &colliderFeatureFlagsTable = colliderFeatureFlagsNames0582dfa8();
        if (colliderFeatureFlagsTable.size() == 0) {
            colliderFeatureFlagsTable.set(Name("UnavailableCaptureTarget"), 0, 0, 0);
            colliderFeatureFlagsTable.set(Name("ShapeTranslationFitToRootBone"), 1, 0, 0);
            colliderFeatureFlagsTable.set(Name("ShapeRotationFitToRootBone"), 2, 0, 0);
            colliderFeatureFlagsTable.set(Name("UnavailableAngularVelocity"), 3, 0, 0);
            colliderFeatureFlagsTable.set(Name("UnavailableNotRelocate"), 4, 0, 0);
            colliderFeatureFlagsTable.set(Name("UnavailablePredictShape"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &colliderFeatureFlagsTable, Name("Collider_FeatureFlags", false),
                       0x204);
        fields.push(field);
        field.set(0x4, 0x0, Name("ColliderRigidBodyShapeInterpolateTime", false), noTypeName(),
                  0x200);
        fields.push(field);
        Object016cb078 &cameraModeTable = cameraModeNames0582e0d0();
        if (cameraModeTable.size() == 0) {
            cameraModeTable.add(Name("Ground"), 0);
            cameraModeTable.add(Name("Water"), 1);
            cameraModeTable.add(Name("Ladder"), 2);
            cameraModeTable.add(Name("Chain"), 3);
            cameraModeTable.add(Name("Ledge"), 4);
            cameraModeTable.add(Name("Condor"), 5);
        }
        field.setNamed(0x0, 0x0, &cameraModeTable, Name("CameraMode", false), 0x168);
        fields.push(field);
        Object016cb078 &xZProgressTable = xZProgressNames0582e120();
        if (xZProgressTable.size() == 0) {
            xZProgressTable.add(Name("MotionBase"), 0);
            xZProgressTable.add(Name("PathBase"), 1);
        }
        field.setNamed(0x0, 0x0, &xZProgressTable, Name("XZProgress", false), 0x164);
        fields.push(field);
        field.set(0xa, 0x0, Name("GlobalDemo_RegionName", false), noTypeName(), 0x208);
        fields.push(field);
        Object016c7020 &demoFeatureFlagsTable = demoFeatureFlagsNames0582e170();
        if (demoFeatureFlagsTable.size() == 0) {
            demoFeatureFlagsTable.set(Name("SurfaceHeightFit"), 0, 0, 0);
            demoFeatureFlagsTable.set(Name("UnavailableTracking"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &demoFeatureFlagsTable, Name("Demo_FeatureFlags", false), 0x20c);
        fields.push(field);
        Object016cb078 &detectSpaceUpAxisTable = detectSpaceUpAxisNames0582e298();
        if (detectSpaceUpAxisTable.size() == 0) {
            detectSpaceUpAxisTable.add(Name("DetectSpaceAxis_PlusX"), 0);
            detectSpaceUpAxisTable.add(Name("DetectSpaceAxis_MinusX"), 1);
            detectSpaceUpAxisTable.add(Name("DetectSpaceAxis_PlusY"), 2);
            detectSpaceUpAxisTable.add(Name("DetectSpaceAxis_MinusY"), 3);
            detectSpaceUpAxisTable.add(Name("DetectSpaceAxis_PlusZ"), 4);
            detectSpaceUpAxisTable.add(Name("DetectSpaceAxis_MinusZ"), 5);
        }
        field.set(0xa, 0x0, Name("DetectSpace_ReferenceBoneName", false), noTypeName(), 0x16c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &detectSpaceUpAxisTable, Name("DetectSpace_UpAxis", false), 0x170);
        fields.push(field);
        field.setNamed(0x0, 0x0, &detectSpaceUpAxisTable, Name("DetectSpace_FrontAxis", false),
                       0x174);
        fields.push(field);
        field.set(0x0, 0x0, Name("ValidWindForce", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x0, 0x0, Name("ValidWaterForce", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x4, 0x0, Name("EaseImpulseStart", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x4, 0x0, Name("EaseImpulseTime", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x4, 0x0, Name("EaseImpulseOutStart", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x4, 0x0, Name("EaseImpulseOutTime", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x0, 0x0, Name("CarryConstraintUseLowerSensor", false), noTypeName(), 0x190);
        fields.push(field);
        fields.lock.unlock();
        D_582d998 = FUN_00cbb0e0(D_5945a38, animationAssociationDataName(), D_5949950[0].index,
                                 0x210, &fields, 0x100, FUN_00ad9bc0, FUN_00ad9d10, 0, 0);
    }
    D_16dc090 = saved;
}
