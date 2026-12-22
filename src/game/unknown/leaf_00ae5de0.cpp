/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_object016b3c10.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's destructor
 * is inlined (its vptr store, then the two names). FUN_00ae5fd0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b3c10::~Object016b3c10() {}

/* derived names: the constructor (FUN_00ae5ad0): the names empty and the two
 * records made, then the name "DEFAULT" and the fields set in this order */
Object016b3c10::Object016b3c10(const Name &name)
    : Object016b9108(name), Proxy(0.57f, 0.05f, 0.37f, 0.2f), FrontSensor(0.55f, 0.13f, 0.6f, 0.4f)
{
    ControlMode = Name("DEFAULT");
    ProxyState = 0;
    DynamicsTransitTime = -1.0f;
    GroundDetectRayOffsetMs = ASSOCIATION_IDENTITY;
    GroundDetectRayStartOffset = -1.0f;
    GroundDetectRayEndOffset = -1.0f;
    YawRotationValidThreshold = 0.2f;
    YawRotationSpace = 0;
    YawRotateOperation = 0;
    YawRotationDirection = 0;
    YawRotationLimitAngularVelocity = 0.0f;
    YawRotationInertialDumper = 1.0f;
    YawRotationAngularAcceleration = 0.0f;
    YawRotationInitialAngularVelocity = FLT_MAX;
    PitchRotationValidThreshold = 0.2f;
    PitchRotationLimitAngularVelocity = 0.0f;
    PitchLimitAngle = 0.0f;
    SlopeSlipLimitVelocity = 0.0f;
    SlopeSlipDamping = -1.0f;
    IsSlopeSlipScaleByInput = 0;
    IsSlopeUseTrackingPointYAxis = 0;
    AttractedHelmetSlipVelocity = 0.0f;
    GeneralSensorOffsetByBoneUseSampledPose = 0;
    Ledge_ValidAttribute = 0;
    Ledge_Valid2ndAttribute = 0;
    Ledge_SelectedSensor = 0;
    Ledge_EnableContactSolve = 0;
    Ledge_EnableStabilizeBaseCoord = 0;
    terrainDifferenceOffset = 1.5f;
    terrainDifferenceHeight = 1.2f;
    terrainDifferenceDiv = 10;
    Aerial_InheritMaxVelocityMs = Float4A(FLT_MAX, FLT_MAX, FLT_MAX, 1.0f);
    Aerial_InheritVelocityHorizontalRatio = 1.0f;
    Aerial_InheritVelocityVerticalRatio = 1.0f;
    Aerial_InheritLerpTime = 0.2f;
    Aerial_FallMaxVelocityMs = Float4A(FLT_MAX, FLT_MAX, FLT_MAX, 1.0f);
    Aerial_GravityAccelerationConvergeToZeroTime = -1.0f;
    Aerial_GravityLerpTime = -1.0f;
    Aerial_ProxyCommandXzTranslationVelocityMs = Float4A(1.0f, 0.0f, 1.0f, 1.0f);
    ForceMove_LimitYawAngle = 0.0f;
    Deformable_SearchAngle = -1.0f;
    Chain_SelectedSensor = 0;
    Chain_ImpulseOffsetMs = ASSOCIATION_IDENTITY;
    Rope_SelectedSensor = 0;
    Hang_SelectedSensor = 0;
    Hang_EnableStabilizeBaseCoord = 1;
    Hang_StabilizeAxis = 0;
    Hang_EnableUpdateNonContact = 1;
    Hang_CorrectPosDeltaImmediateApply = 0;
    Hang_EnableContactSolveOfMeshSection = 1;
    XzFitSlip_GrabbableOnlyAtRigidBody = 0;
    Swim_InheritVelocityHorizontalRatio = 1.0f;
    Swim_InheritVelocityVerticalRatio = 1.0f;
    Lift_SelectedSensor = 1;
    Ladder_FeatureFlags = 0;
    Collider_FeatureFlags = 0;
    Attach_ParentType = 0;
    Attach_FeatureFlags = 0;
    Ragdoll_TrunkTarget = 0;
    CameraMode = 0;
    XZProgress = 0;
    ColliderRigidBodyShapeInterpolateTime = -1.0f;
    GlobalDemo_RegionName.release();
    Demo_FeatureFlags = 0;
    DetectSpace_UpAxis = 2;
    DetectSpace_FrontAxis = 0;
    ValidWindForce = 0;
    ValidWaterForce = 0;
    EaseImpulseStart = 0.2f;
    EaseImpulseTime = 3.0f;
    EaseImpulseOutStart = 1.0f;
    EaseImpulseOutTime = 0.0f;
    CarryConstraintUseLowerSensor = 0;
}
