/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016cb6d0.h"
#include "tlg_game_object016ce938.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_006e1da0.cpp, leaf_006e1ef0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_006e1da0(void *, const Name &name);
void FUN_006e1ef0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CustomProxyExt */
extern Type00503fb0 *D_5814e08; /* derived name */

/* derived names: tables defined elsewhere (D_59460d0 and D_5946310 func_00ce2e60.cpp; D_582d990, the proxy states' names, set by FUN_00ad9d20 at 0xadbc11, read once at 0x6e206f and held for three fields) */
extern Object016c7020 D_59460d0;
extern Object016c7020 D_5946310;
extern Object016ce938 *D_582d990;

/* derived name: the table sensorAvailableFlagsNames's address, stored after its fill; read elsewhere (stored at 0x6e5c76, read by FUN_007b3320 at 0x7cbb9c) */
extern Object016c7020 *D_5814e00;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca868 (guard 0x57ca860), 0x57cd9e0 (guard 0x57cd9d8), 0x5815780 (guard 0x5815778), 0x5815790 (guard 0x5815788), 0x57fbe50 (guard 0x57fbe48), 0x57fbe70 (guard 0x57fbe68), 0x57fd1b0 (guard 0x57fd1a8), 0x58157a0 (guard 0x5815798), 0x5816c80 (guard 0x5816c78), 0x5816c90 (guard 0x5816c88)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &overlapSensorExtName() /* derived name */
{
    static Name D_5815780("OverlapSensorExt", false);
    return D_5815780;
}

inline const Name &physicsShapeSphereName() /* derived name */
{
    static Name D_5815790("PhysicsShapeSphere", false);
    return D_5815790;
}

inline const Name &animationAssociationDataName() /* derived name */
{
    static Name D_57fbe50("AnimationAssociationData", false);
    return D_57fbe50;
}

inline const Name &physicsAssociationDataName() /* derived name */
{
    static Name D_57fbe70("PhysicsAssociationData", false);
    return D_57fbe70;
}

inline const Name &objectArrayName() /* derived name */
{
    static Name D_57fd1b0("ObjectArray", false);
    return D_57fd1b0;
}

inline const Name &dynamicsCharacterName() /* derived name */
{
    static Name D_58157a0("DynamicsCharacter", false);
    return D_58157a0;
}

inline const Name &customProxyExtName() /* derived name */
{
    static Name D_5816c80("CustomProxyExt", false);
    return D_5816c80;
}

inline const Name &characterProxyExtName() /* derived name */
{
    static Name D_5816c90("CharacterProxyExt", false);
    return D_5816c90;
}

/* derived names: the named values of "customProxyFlags", "colliderFlags", "rotPosDeltaFlags", "physicsFlags", "debugPrimFlags", "sensorDebugPrimFlags", "sensorAvailableFlags", "colliderShapeType", "colliderPenetrationPhase2CheckType", "previousDynamicsState", "attachDebugPrimFlags", "hangDebugPrimFlags", "hangAroundDebugPrimFlags", "deformableDebugPrimFlags", "deformableMeshSectionDispFlags", "ledgeDebugPrimFlags", "oopsDebugPrimFlags", "crawlDebugPrimFlags", "ropeDebugPrimFlags", "ragdollDebugPrimFlags", "ladderDebugPrimFlags", "handrailDebugPrimFlags", "switchDebugPrimFlags", "carryDebugPrimFlags", "chainDebugPrimFlags", "chainFeatureFlags", "waterDebugPrimFlags", "struckSpearDebugPrimFlags": guarded static tables (0x5814e18, guard 0x5814e10, vtable 0x16c7020; 0x5814f40, guard 0x5814f38, vtable 0x16c7020; 0x5815068, guard 0x5815060, vtable 0x16c7020; 0x5815190, guard 0x5815188, vtable 0x16c7020; 0x58152b8, guard 0x58152b0, vtable 0x16c7020; 0x58153e0, guard 0x58153d8, vtable 0x16c7020; 0x5815508, guard 0x5815500, vtable 0x16c7020; 0x5815720, guard 0x5815718, vtable 0x16c72e0; 0x5815750, guard 0x5815748, vtable 0x16c72e0; 0x5815630, guard 0x5815628, vtable 0x16cb6d0; 0x58157b0, guard 0x58157a8, vtable 0x16c7020; 0x58158d8, guard 0x58158d0, vtable 0x16c7020; 0x5815a00, guard 0x58159f8, vtable 0x16c7020; 0x5815b28, guard 0x5815b20, vtable 0x16c7020; 0x5815c50, guard 0x5815c48, vtable 0x16c7020; 0x5815d78, guard 0x5815d70, vtable 0x16c7020; 0x5815ea0, guard 0x5815e98, vtable 0x16c7020; 0x5815fc8, guard 0x5815fc0, vtable 0x16c7020; 0x58160f0, guard 0x58160e8, vtable 0x16c7020; 0x5816218, guard 0x5816210, vtable 0x16c7020; 0x5816340, guard 0x5816338, vtable 0x16c7020; 0x5816468, guard 0x5816460, vtable 0x16c7020; 0x5816590, guard 0x5816588, vtable 0x16c7020; 0x58166b8, guard 0x58166b0, vtable 0x16c7020; 0x58167e0, guard 0x58167d8, vtable 0x16c7020; 0x5816908, guard 0x5816900, vtable 0x16c7020; 0x5816a30, guard 0x5816a28, vtable 0x16c7020; 0x5816b58, guard 0x5816b50, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &customProxyFlagsNames05814e18() /* derived name */
{
    static Object016c7020 D_5814e18;
    return D_5814e18;
}

inline Object016c7020 &colliderFlagsNames05814f40() /* derived name */
{
    static Object016c7020 D_5814f40;
    return D_5814f40;
}

inline Object016c7020 &rotPosDeltaFlagsNames05815068() /* derived name */
{
    static Object016c7020 D_5815068;
    return D_5815068;
}

inline Object016c7020 &physicsFlagsNames05815190() /* derived name */
{
    static Object016c7020 D_5815190;
    return D_5815190;
}

inline Object016c7020 &debugPrimFlagsNames058152b8() /* derived name */
{
    static Object016c7020 D_58152b8;
    return D_58152b8;
}

inline Object016c7020 &sensorDebugPrimFlagsNames058153e0() /* derived name */
{
    static Object016c7020 D_58153e0;
    return D_58153e0;
}

inline Object016c7020 &sensorAvailableFlagsNames05815508() /* derived name */
{
    static Object016c7020 D_5815508;
    return D_5815508;
}

inline Object016c72e0 &colliderShapeTypeNames05815720() /* derived name */
{
    static Object016c72e0 D_5815720;
    return D_5815720;
}

inline Object016c72e0 &colliderPenetrationPhase2CheckTypeNames05815750() /* derived name */
{
    static Object016c72e0 D_5815750;
    return D_5815750;
}

inline Object016cb6d0 &previousDynamicsStateNames05815630() /* derived name */
{
    static Object016cb6d0 D_5815630;
    return D_5815630;
}

inline Object016c7020 &attachDebugPrimFlagsNames058157b0() /* derived name */
{
    static Object016c7020 D_58157b0;
    return D_58157b0;
}

inline Object016c7020 &hangDebugPrimFlagsNames058158d8() /* derived name */
{
    static Object016c7020 D_58158d8;
    return D_58158d8;
}

inline Object016c7020 &hangAroundDebugPrimFlagsNames05815a00() /* derived name */
{
    static Object016c7020 D_5815a00;
    return D_5815a00;
}

inline Object016c7020 &deformableDebugPrimFlagsNames05815b28() /* derived name */
{
    static Object016c7020 D_5815b28;
    return D_5815b28;
}

inline Object016c7020 &deformableMeshSectionDispFlagsNames05815c50() /* derived name */
{
    static Object016c7020 D_5815c50;
    return D_5815c50;
}

inline Object016c7020 &ledgeDebugPrimFlagsNames05815d78() /* derived name */
{
    static Object016c7020 D_5815d78;
    return D_5815d78;
}

inline Object016c7020 &oopsDebugPrimFlagsNames05815ea0() /* derived name */
{
    static Object016c7020 D_5815ea0;
    return D_5815ea0;
}

inline Object016c7020 &crawlDebugPrimFlagsNames05815fc8() /* derived name */
{
    static Object016c7020 D_5815fc8;
    return D_5815fc8;
}

inline Object016c7020 &ropeDebugPrimFlagsNames058160f0() /* derived name */
{
    static Object016c7020 D_58160f0;
    return D_58160f0;
}

inline Object016c7020 &ragdollDebugPrimFlagsNames05816218() /* derived name */
{
    static Object016c7020 D_5816218;
    return D_5816218;
}

inline Object016c7020 &ladderDebugPrimFlagsNames05816340() /* derived name */
{
    static Object016c7020 D_5816340;
    return D_5816340;
}

inline Object016c7020 &handrailDebugPrimFlagsNames05816468() /* derived name */
{
    static Object016c7020 D_5816468;
    return D_5816468;
}

inline Object016c7020 &switchDebugPrimFlagsNames05816590() /* derived name */
{
    static Object016c7020 D_5816590;
    return D_5816590;
}

inline Object016c7020 &carryDebugPrimFlagsNames058166b8() /* derived name */
{
    static Object016c7020 D_58166b8;
    return D_58166b8;
}

inline Object016c7020 &chainDebugPrimFlagsNames058167e0() /* derived name */
{
    static Object016c7020 D_58167e0;
    return D_58167e0;
}

inline Object016c7020 &chainFeatureFlagsNames05816908() /* derived name */
{
    static Object016c7020 D_5816908;
    return D_5816908;
}

inline Object016c7020 &waterDebugPrimFlagsNames05816a30() /* derived name */
{
    static Object016c7020 D_5816a30;
    return D_5816a30;
}

inline Object016c7020 &struckSpearDebugPrimFlagsNames05816b58() /* derived name */
{
    static Object016c7020 D_5816b58;
    return D_5816b58;
}

/* derived names: the registration of the class "CustomProxyExt" under "CharacterProxyExt" (0xade0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "CustomProxyFlags" at +0xad8 (kind 0x1, flags 0x2, on the table customProxyFlagsNames);
 * "ColliderFlags" at +0xadc (kind 0x1, flags 0x2, on the table colliderFlagsNames);
 * "RotPosDeltaFlags" at +0xae0 (kind 0x1, flags 0x2, on the table rotPosDeltaFlagsNames);
 * "PhysicsFlags" at +0xae4 (kind 0x1, flags 0x2, on the table physicsFlagsNames); "DebugPrimFlags"
 * at +0xae8 (kind 0x1, flags 0x2, on the table debugPrimFlagsNames); "SensorDebugPrimFlags" at
 * +0xaec (kind 0x1, flags 0x2, on the table sensorDebugPrimFlagsNames); "sensorAvailableFlags" at
 * +0xaf0 (kind 0x1, flags 0x2, on the table sensorAvailableFlagsNames); "rayFilterSelf" at +0xaf4
 * (kind 0x1, on the table D_59460d0); "rayFilterTarget" at +0xaf8 (kind 0x1, on the table
 * D_59460d0); "groundRayFilterTarget" at +0xafc (kind 0x1, on the table D_59460d0);
 * "wallRayFilterTarget" at +0xb00 (kind 0x1, on the table D_59460d0); "colliderFilterSelf" at
 * +0xb04 (kind 0x1, on the table D_59460d0); "colliderFilterTarget" at +0xb08 (kind 0x1, on the
 * table D_59460d0); "captureColliderIgnoreFilterTarget" at +0xb10 (kind 0x1, on the table
 * D_59460d0); "impactRigidBodyFilterSelf" at +0xb18 (kind 0x1, on the table D_59460d0);
 * "impactRigidBodyFilterTarget" at +0xb1c (kind 0x1, on the table D_59460d0); "sensorFilterSelf" at
 * +0xb24 (kind 0x1, on the table D_59460d0); "sensorFilterTarget" at +0xb28 (kind 0x1, on the table
 * D_59460d0); "waterFilterSelf" at +0xb2c (kind 0x1, on the table D_59460d0); "waterFilterTarget"
 * at +0xb30 (kind 0x1, on the table D_59460d0); "colliderNonContactGroup" at +0xb0c (kind 0x1, on
 * the table D_5946310); "captureColliderNonContactGroup" at +0xb14 (kind 0x1, on the table
 * D_5946310); "impactRigidBodyNonContactGroup" at +0xb20 (kind 0x1, on the table D_5946310);
 * "SurfaceTarget_triIndex" at +0x1b80 (kind 0x0, flags 0x3); "SurfaceTarget_UV0" at +0x1b84 (kind
 * 0x4, flags 0x3); "SurfaceTarget_UV1" at +0x1b88 (kind 0x4, flags 0x3); "rotDeltaOs" at +0xb70
 * (kind 0x7, flags 0x23); "posDeltaOs" at +0xb80 (kind 0x7, flags 0x3); "rotDelta" at +0xb90 (kind
 * 0x7, flags 0x23); "posDelta" at +0xba0 (kind 0x7, flags 0x3); "preProcessRotDelta" at +0xbb0
 * (kind 0x7, flags 0x23); "preProcessPosDelta" at +0xbc0 (kind 0x7, flags 0x3);
 * "RequestColliderMass" at +0xbf0 (kind 0x4, flags 0x2); "ColliderEntity" at +0xbf8 (kind 0xc,
 * flags 0x3); "ColliderRigidBody" at +0xc00 (kind 0xc, flags 0x3); "ColliderContainedEntity" at
 * +0xc08 (kind 0xc, flags 0x2); "ColliderRigidBodyShapeInterpolateDefaultTime" at +0xc20 (kind 0x4,
 * flags 0x2); "ColliderRigidBodyShapeInterpolateTimeCount" at +0xc24 (kind 0x4, flags 0x3);
 * "ColliderPenetrationRadius" at +0xc6c (kind 0x4, flags 0x2);
 * "ColliderPenetrationIgnoreFilterTarget" at +0xe60 (kind 0x1, on the table D_59460d0);
 * "ColliderPenetrationThresholdRbVelocityNorm" at +0xe64 (kind 0x4, flags 0x2);
 * "ColliderPenetrationThresholdRbAngularVelocityNorm" at +0xe68 (kind 0x4, flags 0x2);
 * "ColliderShapeType" at +0xe6c (kind 0x0, on the table colliderShapeTypeNames);
 * "ColliderPenetrationPhase2CheckType" at +0xe70 (kind 0x0, on the table
 * colliderPenetrationPhase2CheckTypeNames); "ColliderMaxAngularVelocity" at +0xc34 (kind 0x4, flags
 * 0x2); "ColliderDefaultInvInertia" at +0xc40 (kind 0x7, flags 0x2); "ColliderInvInertia" at +0xc50
 * (kind 0x7, flags 0x2); "ImpactEntity" at +0xe78 (kind 0xc, flags 0x3); "ImpactRigidBody" at
 * +0xe80 (kind 0xc, flags 0x3); "previousImpactRigidBodyParamName" at +0xea4 (kind 0xa, flags 0x3);
 * "MultiImpactRigidBodyJointNames" at +0xea8 (kind 0xa, flags 0x10002);
 * "MultiImpactRigidBodyEntities" at +0xec0 (kind 0xc, flags 0x10002); "MarkerVolumeNames" at +0xff8
 * (kind 0xa, flags 0x10002); "MarkerVolumeAttachJointNames" at +0x1010 (kind 0xa, flags 0x10002);
 * "MarkerVolumeFilters" at +0x1028 (kind 0xa, flags 0x10002); "MarkerVolumeSizes" at +0x1040 (kind
 * 0x7, flags 0x10002); "MarkerVolumeOffsets" at +0x1058 (kind 0x7, flags 0x10002); "worldSensor" at
 * +0xb38 (kind 0xc, flags 0x3); "WorldColliderTranslationRatio" at +0xb58 (kind 0x4, flags 0x2);
 * "WorldColliderRadiusRatio" at +0xb5c (kind 0x4, flags 0x2); "WorldColliderHeightRatio" at +0xb60
 * (kind 0x4, flags 0x2); "SlopeSlipLimitVelocity" at +0xb64 (kind 0x4, flags 0x2);
 * "General_EventIdVolumeEnter" at +0x26a8 (kind 0xa, flags 0x2); "General_EventIdVolumeLeave" at
 * +0x26ac (kind 0xa, flags 0x2); "General_WaterSamplerSensorTag" at +0x26b0 (kind 0xa, flags 0x2);
 * "General_AllowJumpTag" at +0x26b4 (kind 0xa, flags 0x2); "General_AllowJumpAngleTag" at +0x26c8
 * (kind 0xa, flags 0x2); "General_GestureMoveThresholdAngleDeg" at +0x26d8 (kind 0x4, flags 0x2);
 * "General_GestureMoveDecisionAngleDeg" at +0x26dc (kind 0x4, flags 0x2);
 * "General_GestureMoveDecisionTime" at +0x26e0 (kind 0x4, flags 0x2); "FallDetector_Shape" at
 * +0x28e0 (kind 0xc, flags 0x2); "FallDetector_InsideOfCapsuleRadiusBias" at +0x28f0 (kind 0x4,
 * flags 0x2); "SurfaceSmoother_Shape" at +0x2ae0 (kind 0xc, flags 0x2);
 * "SurfaceSmoother_ThresholdDistance" at +0x2af0 (kind 0x4, flags 0x2); "ForwardFallDetector_Shape"
 * at +0x2ce0 (kind 0xc, flags 0x2); "General_TriggerSpaceDistance" at +0x34b0 (kind 0x4, flags
 * 0x2); "General_TriggerSpaceRadius" at +0x34b4 (kind 0x4, flags 0x2);
 * "General_TriggerSpaceCastOffset" at +0x34c0 (kind 0x7, flags 0x2); "step" at +0x1b04 (kind 0x4);
 * "onLand" at +0x1b0c (kind 0x0, flags 0x3); "isPreventedPenetration" at +0x1b10 (kind 0x0, flags
 * 0x3); "preventedPenetrationPhase" at +0x1b14 (kind 0x1, flags 0x3); "PreviousState" at +0x1c10
 * (kind 0x0, flags 0x3, on the table D_582d990); "PreviousFrameState" at +0x1c14 (kind 0x0, flags
 * 0x3, on the table D_582d990); "State" at +0x1c18 (kind 0x0, flags 0x3, on the table D_582d990);
 * "PreviousDynamicsState" at +0x674 (kind 0x0, flags 0x3, on the table previousDynamicsStateNames);
 * "PreviousFrameDynamicsState" at +0x678 (kind 0x0, flags 0x3, on the table
 * previousDynamicsStateNames); "DynamicsState" at +0x67c (kind 0x0, flags 0x3, on the table
 * previousDynamicsStateNames); "IsAllowShapeParameterUpdate" at +0x6330 (kind 0x0);
 * "IsResetRequest" at +0x6334 (kind 0x0, flags 0x2); "IsReleaseRequestAllSensor" at +0x6338 (kind
 * 0x0, flags 0x2); "IsReleaseRequestChainSensor" at +0x633c (kind 0x0, flags 0x2);
 * "ValidCircleRaycast" at +0x6340 (kind 0x1); "smoothAccelerationPastTime" at +0x6344 (kind 0x4);
 * "smoothAccelerationCorrectPostVelocity" at +0x6348 (kind 0x0);
 * "AnimAssocTransitContext.m_TransitionTime" at +0x1c34 (kind 0x4, flags 0x2);
 * "AnimAssocTransitContext.m_PrevData" at +0x1c20 (kind 0xc, flags 0x3);
 * "AnimAssocTransitContext.m_CurrentData" at +0x1c28 (kind 0xc, flags 0x3);
 * "ModifiedAssociationData" at +0x1c60 (kind 0xc, flags 0x2); "DefaultPhysicsAssociationData" at
 * +0x1c70 (kind 0xc, flags 0x2); "ImpactRigidBodyParams" at +0x1c78 (kind 0xc, flags 0x2);
 * "RagdollImpulseParams" at +0x1c80 (kind 0xc, flags 0x2); "ImpulseParams" at +0x1c88 (kind 0xc,
 * flags 0x2); "WindImpulseReceiveRdNodeNames" at +0x1c90 (kind 0xa, flags 0x10002);
 * "WaterImpulseReceiveRdNodeNames" at +0x1ca8 (kind 0xa, flags 0x10002);
 * "SkinSlippageBody_NodeNames" at +0x1cc0 (kind 0xa, flags 0x10002);
 * "SkinSlippageBody_NodeOverrideRadius" at +0x1cf0 (kind 0x4, flags 0x10002);
 * "SkinSlippageBody_MassCoefficients" at +0x1d08 (kind 0x4, flags 0x10002);
 * "SkinSlippageBody_InvYImpulse" at +0x1d20 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_VelocityImpulseCoefficient" at +0x1d24 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_AccelImpulseCoefficient" at +0x1d28 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_Radius" at +0x1d2c (kind 0x4, flags 0x2); "SkinSlippageBody_CapsuleHalfHeight"
 * at +0x1d30 (kind 0x4, flags 0x2); "SkinSlippageBody_CapsuleOffset" at +0x1d40 (kind 0x7, flags
 * 0x2); "SkinSlippageBody_Mass" at +0x1d50 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_InterpolateTimeIn" at +0x1d54 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_InterpolateTimeOut" at +0x1d58 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_MassAttenuationMaxRatio" at +0x1d5c (kind 0x4, flags 0x2);
 * "SkinSlippageBody_MassAttenuationDistanceMax" at +0x1d60 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_MassAttenuationDistanceMin" at +0x1d64 (kind 0x4, flags 0x2);
 * "SkinSlippageBody_ClimbJumpDelay" at +0x1d68 (kind 0x4, flags 0x2); "SkinSlippageTail_NodeNames"
 * at +0x1d70 (kind 0xa, flags 0x10002); "SkinSlippageTail_NodeOverrideRadius" at +0x1da0 (kind 0x4,
 * flags 0x10002); "SkinSlippageTail_MassCoefficients" at +0x1db8 (kind 0x4, flags 0x10002);
 * "SkinSlippageTail_InvYImpulse" at +0x1dd0 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_VelocityImpulseCoefficient" at +0x1dd4 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_AccelImpulseCoefficient" at +0x1dd8 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_Radius" at +0x1ddc (kind 0x4, flags 0x2); "SkinSlippageTail_CapsuleHalfHeight"
 * at +0x1de0 (kind 0x4, flags 0x2); "SkinSlippageTail_CapsuleOffset" at +0x1df0 (kind 0x7, flags
 * 0x2); "SkinSlippageTail_Mass" at +0x1e00 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_InterpolateTimeIn" at +0x1e04 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_InterpolateTimeOut" at +0x1e08 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_MassAttenuationMaxRatio" at +0x1e0c (kind 0x4, flags 0x2);
 * "SkinSlippageTail_MassAttenuationDistanceMax" at +0x1e10 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_MassAttenuationDistanceMin" at +0x1e14 (kind 0x4, flags 0x2);
 * "SkinSlippageTail_ClimbJumpDelay" at +0x1e18 (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_NodeNames" at +0x1e20 (kind 0xa, flags 0x10002);
 * "SkinSlippageBodySpear_NodeOverrideRadius" at +0x1e50 (kind 0x4, flags 0x10002);
 * "SkinSlippageBodySpear_MassCoefficients" at +0x1e68 (kind 0x4, flags 0x10002);
 * "SkinSlippageBodySpear_InvYImpulse" at +0x1e80 (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_VelocityImpulseCoefficient" at +0x1e84 (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_AccelImpulseCoefficient" at +0x1e88 (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_Radius" at +0x1e8c (kind 0x4, flags 0x2); "SkinSlippageBodySpear_Mass" at
 * +0x1eb0 (kind 0x4, flags 0x2); "SkinSlippageBodySpear_InterpolateTimeIn" at +0x1eb4 (kind 0x4,
 * flags 0x2); "SkinSlippageBodySpear_InterpolateTimeOut" at +0x1eb8 (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_MassAttenuationMaxRatio" at +0x1ebc (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_MassAttenuationDistanceMax" at +0x1ec0 (kind 0x4, flags 0x2);
 * "SkinSlippageBodySpear_MassAttenuationDistanceMin" at +0x1ec4 (kind 0x4, flags 0x2);
 * "CaptureColliderEntity" at +0x12b8 (kind 0xc, flags 0x3); "CaptureColliderRigidBody" at +0x12c0
 * (kind 0xc, flags 0x3); "CaptureColliderMassScale" at +0x12c8 (kind 0x4, flags 0x2);
 * "CaptureColliderUseTargetMass" at +0x12cc (kind 0x0, flags 0x3);
 * "CaptureColliderDefaultInvInertia" at +0x12d0 (kind 0x7, flags 0x2); "CaptureColliderInvInertia"
 * at +0x12e0 (kind 0x7, flags 0x2); "CaptureColliderEnableSetOfVelocity" at +0x12f0 (kind 0x0,
 * flags 0x2); "CaptureImpactEntity" at +0x1490 (kind 0xc, flags 0x3); "CaptureImpactRigidBody" at
 * +0x1498 (kind 0xc, flags 0x3); "Dynamics" at +0x680 (kind 0xc, flags 0x10000);
 * "General_CondorLandingPlaceSensorFrontDistance" at +0x38d0 (kind 0x4, flags 0x2);
 * "General_CondorLandingPlaceSensorHeight" at +0x38d4 (kind 0x4, flags 0x2);
 * "General_CondorLandingPlaceSensorUnderDistance" at +0x38d8 (kind 0x4, flags 0x2);
 * "General_CondorLandingPlaceSensorSphereRadius" at +0x38dc (kind 0x4, flags 0x2);
 * "GeneralSensor_GroundDetectRayStartOffset" at +0x25b0 (kind 0x4, flags 0x2);
 * "GeneralSensor_GroundDetectRayEndOffset" at +0x25b4 (kind 0x4, flags 0x2);
 * "GeneralSensor_CharaActionRayStartOffsetY" at +0x25b8 (kind 0x4, flags 0x2);
 * "GeneralSensor_CharaActionRayEndOffsetY" at +0x25bc (kind 0x4, flags 0x2);
 * "GeneralSensor_GroundDetectRayOffsetMsCurrent" at +0x25e0 (kind 0x7, flags 0x3);
 * "GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount" at +0x25f0 (kind 0x4, flags 0x3);
 * "GeneralSensor_ForwardGroundDetectRayStartOffset" at +0x2604 (kind 0x4, flags 0x2);
 * "GeneralSensor_ForwardGroundDetectRayEndOffset" at +0x2608 (kind 0x4, flags 0x2);
 * "GeneralSensor_ForwardGroundDetectRayOffsetMs" at +0x2610 (kind 0x7, flags 0x2);
 * "GeneralSensor_PositionOs" at +0x2620 (kind 0x7, flags 0x2); "GeneralSensor_FrontSideAngleOs" at
 * +0x2630 (kind 0x4, flags 0x2); "GeneralSensor_BackSideAngleOs" at +0x2634 (kind 0x4, flags 0x2);
 * "GeneralSensor_TopSideAngleOs" at +0x2638 (kind 0x4, flags 0x2);
 * "GeneralSensor_BottomSideAngleOs" at +0x263c (kind 0x4, flags 0x2);
 * "GeneralSensor_OffsetByBoneName" at +0x2640 (kind 0xa, flags 0x2);
 * "GeneralSensor_NearestSensorSearchByBoneName" at +0x2644 (kind 0xa, flags 0x2);
 * "GeneralSensor_SameSpaceAcceptInputAngle" at +0x38e0 (kind 0x4, flags 0x2);
 * "GestureMoveEyeContactComplete" at +0x6358 (kind 0xa, flags 0x2); "GestureMoveMarkerName" at
 * +0x635c (kind 0xa, flags 0x2); "RegardContinuosCarryPivotFastMoveSpeed" at +0x637c (kind 0x4,
 * flags 0x2); "RegardContinuosCarryPivotFastMoveTime" at +0x6380 (kind 0x4, flags 0x2);
 * "Attach_DebugPrimFlags" at +0x5a94 (kind 0x1, flags 0x2, on the table attachDebugPrimFlagsNames);
 * "Attach_Allow" at +0x5ab0 (kind 0x0); "Attach_Owner" at +0x5ab8 (kind 0xc, flags 0x3);
 * "Attach_Parent" at +0x5ac0 (kind 0xc, flags 0x3); "Attach_Action" at +0x5ac8 (kind 0xa, flags
 * 0x3); "Capture_Allow" at +0x5b40 (kind 0x0); "Capture_Target" at +0x5b48 (kind 0xc, flags 0x3);
 * "Capture_Source" at +0x5b50 (kind 0xc, flags 0x3); "Carry_TreasureTarget" at +0x5910 (kind 0xc);
 * "Carry_TreasureDuration" at +0x5918 (kind 0x4); "PhysicsConstraint_Allow" at +0x5b88 (kind 0x0);
 * "PhysicsConstraint_Target" at +0x5b90 (kind 0xc); "PhysicsConstraint_TargetRigidBody" at +0x5b98
 * (kind 0xc); "GroundFrontJumpRay_StartOs" at +0x2cf0 (kind 0x7, flags 0x2);
 * "GroundFrontJumpRay_ViaOs" at +0x2d00 (kind 0x7, flags 0x2); "GroundFrontJumpRay_EndOs" at
 * +0x2d10 (kind 0x7, flags 0x2); "GroundStickJumpRay_StartOs" at +0x2e80 (kind 0x7, flags 0x2);
 * "GroundStickJumpRay_ViaOs" at +0x2e90 (kind 0x7, flags 0x2); "GroundStickJumpRay_EndOs" at
 * +0x2ea0 (kind 0x7, flags 0x2); "TerrainDifference_AcceptNormalY" at +0x3200 (kind 0x4, flags
 * 0x2); "TerrainDifference_AcceptActivelyNormalY" at +0x3204 (kind 0x4, flags 0x2);
 * "TerrainDifference_AcceptGradient" at +0x3208 (kind 0x4, flags 0x2);
 * "TerrainDifference_AcceptActivelyGradient" at +0x320c (kind 0x4, flags 0x2);
 * "TerrainDifference_AcceptSlopeAngle" at +0x3210 (kind 0x4, flags 0x2);
 * "TerrainDifference_AcceptActivelySlopeAngle" at +0x3214 (kind 0x4, flags 0x2);
 * "TerrainDifference_AcceptDownDiff" at +0x3218 (kind 0x4, flags 0x2);
 * "TerrainDifference_AcceptDiffAngle" at +0x321c (kind 0x4, flags 0x2);
 * "TerrainDifference_WallDetectOffsetY" at +0x3220 (kind 0x4, flags 0x2);
 * "TerrainDifference_SideDetectOffset" at +0x3224 (kind 0x4, flags 0x2);
 * "TerrainDifference_SideDetectHeight" at +0x3228 (kind 0x4, flags 0x2);
 * "TerrainDifference_TargetCharacterIdentifierTags" at +0x3270 (kind 0xa, flags 0x10002);
 * "TerrainDifference_TargetAnimationStateNames" at +0x3288 (kind 0xa, flags 0x10002);
 * "TerrainDifference_TargetAnimationStateUserData" at +0x32a0 (kind 0xa, flags 0x10002);
 * "Hang_DebugPrimFlags" at +0x3924 (kind 0x1, flags 0x2, on the table hangDebugPrimFlagsNames);
 * "Hang_IsPriorityGround" at +0x3bb0 (kind 0x0, flags 0x2); "Hang_SearchLength" at +0x3be0 (kind
 * 0x4, flags 0x2); "Hang_SearchVerticalAngle" at +0x3bc8 (kind 0x4, flags 0x2);
 * "Hang_SearchHorizontalAngle" at +0x3bcc (kind 0x4, flags 0x2); "Hang_GroundDetectRayOffset" at
 * +0x3bd0 (kind 0x4, flags 0x2); "Hang_GroundDetectRayAwayOffset" at +0x3bd4 (kind 0x4, flags 0x2);
 * "Hang_TargetCharacterIdentifierTags" at +0x3be8 (kind 0xa, flags 0x10002);
 * "Hang_BackJumpSafeLandingPlace_RayStartOs" at +0x3930 (kind 0x7, flags 0x2);
 * "Hang_BackJumpSafeLandingPlace_RayViaOs" at +0x3940 (kind 0x7, flags 0x2);
 * "Hang_BackJumpSafeLandingPlace_RayEndOs" at +0x3950 (kind 0x7, flags 0x2); "Hang_RayFilterTarget"
 * at +0x3928 (kind 0x1, on the table D_59460d0); "Hang_IgnoreCondorArmorAttributeAssetNames" at
 * +0x3c78 (kind 0xa, flags 0x10002); "HangAround_DebugPrimFlags" at +0x3c94 (kind 0x1, flags 0x2,
 * on the table hangAroundDebugPrimFlagsNames); "HangAround_SearchLength" at +0x3dc0 (kind 0x4,
 * flags 0x2); "HangAround_SensorPositionOs" at +0x3dd0 (kind 0x7, flags 0x2);
 * "Deformable_DebugPrimFlags" at +0x4124 (kind 0x1, flags 0x2, on the table
 * deformableDebugPrimFlagsNames); "Deformable_SearchLength" at +0x4210 (kind 0x4, flags 0x2);
 * "Deformable_SearchHeight" at +0x4214 (kind 0x4, flags 0x2); "Deformable_SearchAngle" at +0x4218
 * (kind 0x4, flags 0x2); "Deformable_SensorPositionOs" at +0x4220 (kind 0x7, flags 0x2);
 * "Deformable_EnableDetecTLocationMeshSectionQuery" at +0x42e0 (kind 0x0, flags 0x2);
 * "Deformable_MeshSectionDispFlags" at +0x4620 (kind 0x1, flags 0x2, on the table
 * deformableMeshSectionDispFlagsNames); "Deformable_DetectLocationMeshSectionDispFlags" at +0x4624
 * (kind 0x1, flags 0x2, on the table deformableMeshSectionDispFlagsNames);
 * "Deformable_DetectLocationMeshSectionDispSegmentIndex" at +0x4628 (kind 0x0, flags 0x2);
 * "Ledge_DebugPrimFlags" at +0x4634 (kind 0x1, flags 0x2, on the table ledgeDebugPrimFlagsNames);
 * "Ledge_TestUpperAcceptHeightOffset" at +0x4670 (kind 0x4, flags 0x2);
 * "Ledge_TestLowerAcceptHeightOffset" at +0x4674 (kind 0x4, flags 0x2);
 * "Ledge_TestUpperAcceptBoundingBoxHalfSize" at +0x4680 (kind 0x7, flags 0x2);
 * "Ledge_TestLowerAcceptBoundingBoxHalfSize" at +0x4690 (kind 0x7, flags 0x2);
 * "Ledge_ValidSensorDistance" at +0x46a4 (kind 0x4, flags 0x2); "Ledge_ValidOutsideLedgeDistance"
 * at +0x46a8 (kind 0x4, flags 0x2); "Ledge_NearestLedgeExcludeDistance" at +0x46b0 (kind 0x4, flags
 * 0x2); "Ledge_BackJumpSafeLandingPlace_RayStartOs" at +0x4700 (kind 0x7, flags 0x2);
 * "Ledge_BackJumpSafeLandingPlace_RayViaOs" at +0x4710 (kind 0x7, flags 0x2);
 * "Ledge_BackJumpSafeLandingPlace_RayEndOs" at +0x4720 (kind 0x7, flags 0x2);
 * "Ledge_GuideSafeLandingPlace_RayStartOs" at +0x4890 (kind 0x7, flags 0x2);
 * "Ledge_GuideSafeLandingPlace_RayViaOs" at +0x48a0 (kind 0x7, flags 0x2);
 * "Ledge_GuideSafeLandingPlace_RayEndOs" at +0x48b0 (kind 0x7, flags 0x2);
 * "Ledge_ValidSensorLeftRightDistance" at +0x46ac (kind 0x4, flags 0x2); "Oops_DebugPrimFlags" at
 * +0x4f84 (kind 0x1, flags 0x2, on the table oopsDebugPrimFlagsNames);
 * "Oops_AvailableFindCrossLedge" at +0x5070 (kind 0x0, flags 0x2); "Oops_ValidSensorDistance" at
 * +0x4f90 (kind 0x4, flags 0x2); "Crawl_DebugPrimFlags" at +0x5084 (kind 0x1, flags 0x2, on the
 * table crawlDebugPrimFlagsNames); "Rope_DebugPrimFlags" at +0x5124 (kind 0x1, flags 0x2, on the
 * table ropeDebugPrimFlagsNames); "Rope_ValidSensorDistance" at +0x5134 (kind 0x4, flags 0x2);
 * "Ragdoll_DebugPrimFlags" at +0x534c (kind 0x1, flags 0x2, on the table
 * ragdollDebugPrimFlagsNames); "Ragdoll_FrontTriangleName1" at +0x52f0 (kind 0xa, flags 0x2);
 * "Ragdoll_FrontTriangleName2" at +0x52f4 (kind 0xa, flags 0x2); "Ragdoll_FrontTriangleName3" at
 * +0x52f8 (kind 0xa, flags 0x2); "Ragdoll_UpNodeNamesList" at +0x5318 (kind 0xa, flags 0x10002);
 * "Ragdoll_VelocityMeasureNodeName" at +0x5348 (kind 0xa, flags 0x2); "Ragdoll_SensorFaceupRate" at
 * +0x52a0 (kind 0x4, flags 0x3); "Ladder_DebugPrimFlags" at +0x53c4 (kind 0x1, flags 0x2, on the
 * table ladderDebugPrimFlagsNames); "Ladder_BackJumpSafeLandingPlace.m_RayStartOs" at +0x53f0 (kind
 * 0x7, flags 0x2); "Ladder_BackJumpSafeLandingPlace.m_RayViaOs" at +0x5400 (kind 0x7, flags 0x2);
 * "Ladder_BackJumpSafeLandingPlace.m_RayEndOs" at +0x5410 (kind 0x7, flags 0x2);
 * "Handrail_DebugPrimFlags" at +0x56a4 (kind 0x1, flags 0x2, on the table
 * handrailDebugPrimFlagsNames); "Switch_DebugPrimFlags" at +0x5734 (kind 0x1, flags 0x2, on the
 * table switchDebugPrimFlagsNames); "Carry_DebugPrimFlags" at +0x57d4 (kind 0x1, flags 0x2, on the
 * table carryDebugPrimFlagsNames); "Chain_DebugPrimFlags" at +0x5bf8 (kind 0x1, flags 0x2, on the
 * table chainDebugPrimFlagsNames); "Chain_FeatureFlags" at +0x5bf4 (kind 0x1, flags 0x2, on the
 * table chainFeatureFlagsNames); "Chain_BindRotationDistanceToTop" at +0x5c6c (kind 0x4, flags
 * 0x2); "Chain_BackJumpSafeLandingPlace_RayStartOs" at +0x5c70 (kind 0x7, flags 0x2);
 * "Chain_BackJumpSafeLandingPlace_RayViaOs" at +0x5c80 (kind 0x7, flags 0x2);
 * "Chain_BackJumpSafeLandingPlace_RayEndOs" at +0x5c90 (kind 0x7, flags 0x2);
 * "Chain_ReplaceMassForConstraint" at +0x5e00 (kind 0x4, flags 0x2); "Water_DebugPrimFlags" at
 * +0x5f54 (kind 0x1, flags 0x2, on the table waterDebugPrimFlagsNames); "Water_ForceScale" at
 * +0x5ffc (kind 0x4, flags 0x2); "StruckSpear_DebugPrimFlags" at +0x60f4 (kind 0x1, flags 0x2, on
 * the table struckSpearDebugPrimFlagsNames); "StruckSpear_PulloutStandOffset" at +0x6200 (kind 0x7,
 * flags 0x2); "Wind_SearchWindBoneName" at +0x6240 (kind 0xa, flags 0x2);
 * "Wind_SearchShockBallBoneName" at +0x6244 (kind 0xa, flags 0x2); then the registry's entry
 * (0x70407e) */
void FUN_006e1f00()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5814e08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016ce938 *previousStateTable = D_582d990;
        Object016c7020 &customProxyFlagsTable = customProxyFlagsNames05814e18();
        if (customProxyFlagsTable.size() == 0) {
            customProxyFlagsTable.set(Name("ShowToggleDebugPrim"), 0, 0, 0);
            customProxyFlagsTable.set(Name("ZTestToggleDebugPrim"), 1, 0, 0);
            customProxyFlagsTable.set(Name("UnavailableProxyCommand"), 3, 0, 0);
            customProxyFlagsTable.set(Name("UnavailableSurfaceSmoother"), 4, 0, 0);
            customProxyFlagsTable.set(Name("FallDetectorAfterPhysics"), 5, 0, 0);
            customProxyFlagsTable.set(Name("SurfaceHeightFitBeforePhysics"), 7, 0, 0);
            customProxyFlagsTable.set(Name("UnavailableFallDetectorOffsetInterpolator"), 8, 0, 0);
            customProxyFlagsTable.set(Name("DivideRayFilterTargetToGroundAndWall"), 9, 0, 0);
            customProxyFlagsTable.set(Name("UnavailableGroundDetectRayOfsAdjustAtCapture"), 10, 0,
                                      0);
            customProxyFlagsTable.set(Name("UnavailableSurfaceSlopeTest"), 11, 0, 0);
            customProxyFlagsTable.set(Name("DetailDetectedGroundNormal"), 12, 0, 0);
            customProxyFlagsTable.set(Name("ExtraShallowDetect"), 13, 0, 0);
            customProxyFlagsTable.set(Name("FallDetectorForceInsideOfCollider"), 14, 0, 0);
            customProxyFlagsTable.set(Name("UnavailableKeyframeObjAnimTracking"), 15, 0, 0);
        }
        Object016c7020 &colliderFlagsTable = colliderFlagsNames05814f40();
        if (colliderFlagsTable.size() == 0) {
            colliderFlagsTable.set(Name("UnavailableCaptureConstraint"), 0, 0, 0);
            colliderFlagsTable.set(Name("UnavailableCaptureCompundShape"), 1, 0, 0);
            colliderFlagsTable.set(Name("UnavailableColliderShapeInterpolator"), 2, 0, 0);
            colliderFlagsTable.set(Name("AlwaysAvailableColliderAngularVelocity"), 3, 0, 0);
            colliderFlagsTable.set(Name("UnavailableColliderAngularVelocity"), 4, 0, 0);
            colliderFlagsTable.set(Name("UnavailableStaticRbPenetrationCheck"), 5, 0, 0);
            colliderFlagsTable.set(Name("UnavailableColliderPredictTrackingVelocity"), 6, 0, 0);
            colliderFlagsTable.set(Name("AlwaysAvailableColliderNotRelocate"), 7, 0, 0);
            colliderFlagsTable.set(Name("UnavailableColliderNotRelocate"), 8, 0, 0);
            colliderFlagsTable.set(Name("UnavailableCaptureColliderPreventPenetration"), 9, 0, 0);
            colliderFlagsTable.set(Name("UnavailableShapeChangeToSphereWhenPreventedPenetration"),
                                   10, 0, 0);
            colliderFlagsTable.set(Name("UnavailableRelocateCaptureEntityAtResetConstraint"), 11, 0,
                                   0);
        }
        Object016c7020 &rotPosDeltaFlagsTable = rotPosDeltaFlagsNames05815068();
        if (rotPosDeltaFlagsTable.size() == 0) {
            rotPosDeltaFlagsTable.set(Name("IgnoreAnimationDelta"), 0, 0, 0);
            rotPosDeltaFlagsTable.set(Name("IgnoreGravity"), 1, 0, 0);
            rotPosDeltaFlagsTable.set(Name("UnavailableTracking"), 2, 0, 0);
            rotPosDeltaFlagsTable.set(Name("AvailableInheritTrackerPosDelta"), 3, 0, 0);
            rotPosDeltaFlagsTable.set(Name("AvailableInheritContactSolvePosDelta"), 4, 0, 0);
            rotPosDeltaFlagsTable.set(Name("AdjustPosDeltaBySurfaceCoord"), 5, 0, 0);
            rotPosDeltaFlagsTable.set(Name("AvailableLocomotionModifier"), 6, 0, 0);
        }
        Object016c7020 &physicsFlagsTable = physicsFlagsNames05815190();
        if (physicsFlagsTable.size() == 0) {
            physicsFlagsTable.set(Name("UnavailableAllImpulse"), 0, 0, 0);
            physicsFlagsTable.set(Name("UnavailableYImpulse"), 1, 0, 0);
            physicsFlagsTable.set(Name("UnavailableXZImpulse"), 2, 0, 0);
            physicsFlagsTable.set(Name("AdjustImpulseBySurfaceCoord"), 3, 0, 0);
            physicsFlagsTable.set(Name("UnavailableMarkerImpulse"), 4, 0, 0);
            physicsFlagsTable.set(Name("UnavailableAssocImpulse"), 5, 0, 0);
            physicsFlagsTable.set(Name("UnavailableImpactorImpulse"), 6, 0, 0);
            physicsFlagsTable.set(Name("UnavailableRagdollImpulse"), 7, 0, 0);
            physicsFlagsTable.set(Name("AvailableBeforeRagdollImpulse"), 8, 0, 0);
            physicsFlagsTable.set(Name("UnavailableSkinSlippageImpulse"), 9, 0, 0);
            physicsFlagsTable.set(Name("UnavailableImpactRigidBody"), 10, 0, 0);
            physicsFlagsTable.set(Name("UnavailableCaptureImpactRigidBody"), 11, 0, 0);
            physicsFlagsTable.set(Name("ForceKinematicImpactRigidBody"), 12, 0, 0);
            physicsFlagsTable.set(Name("UnavailableWindImpulse"), 13, 0, 0);
            physicsFlagsTable.set(Name("UnavailableWaterImpulse"), 14, 0, 0);
            physicsFlagsTable.set(Name("UnavailableStruckSpearImpulse"), 15, 0, 0);
        }
        Object016c7020 &debugPrimFlagsTable = debugPrimFlagsNames058152b8();
        if (debugPrimFlagsTable.size() == 0) {
            debugPrimFlagsTable.set(Name("AnimationDelta"), 0, 0, 0);
            debugPrimFlagsTable.set(Name("OriginAxis"), 1, 0, 0);
            debugPrimFlagsTable.set(Name("PredictOriginAxis"), 2, 0, 0);
            debugPrimFlagsTable.set(Name("LandPosition"), 3, 0, 0);
            debugPrimFlagsTable.set(Name("CurToPredictPosition"), 4, 0, 0);
            debugPrimFlagsTable.set(Name("ProxyCommand"), 5, 0, 0);
            debugPrimFlagsTable.set(Name("FallDetector"), 6, 0, 0);
            debugPrimFlagsTable.set(Name("SurfaceSmoother"), 7, 0, 0);
            debugPrimFlagsTable.set(Name("ApplyImpulseAt"), 8, 0, 0);
            debugPrimFlagsTable.set(Name("ReceiveImpulse"), 9, 0, 0);
            debugPrimFlagsTable.set(Name("AdjustPosDeltaBySurfaceCoord"), 10, 0, 0);
            debugPrimFlagsTable.set(Name("SafeLandingPlace"), 11, 0, 0);
            debugPrimFlagsTable.set(Name("Penetration"), 12, 0, 0);
            debugPrimFlagsTable.set(Name("SampledPose"), 13, 0, 0);
            debugPrimFlagsTable.set(Name("PrevSampledPose"), 14, 0, 0);
            debugPrimFlagsTable.set(Name("SkinSlippageImpulse"), 15, 0, 0);
            debugPrimFlagsTable.set(Name("StabilizeDelta"), 16, 0, 0);
            debugPrimFlagsTable.set(Name("CondorLandingPlace"), 17, 0, 0);
            debugPrimFlagsTable.set(Name("SmoothNormal"), 18, 0, 0);
            debugPrimFlagsTable.set(Name("LandingHistory"), 19, 0, 0);
            debugPrimFlagsTable.set(Name("StruckSpearImpulse"), 20, 0, 0);
            debugPrimFlagsTable.set(Name("ColliderShape"), 21, 0, 0);
            debugPrimFlagsTable.set(Name("PredictColliderShape"), 22, 0, 0);
            debugPrimFlagsTable.set(Name("ForwardFallDetector"), 23, 0, 0);
            debugPrimFlagsTable.set(Name("TriggerSpace"), 24, 0, 0);
            debugPrimFlagsTable.set(Name("PenetrationBB"), 25, 0, 0);
        }
        Object016c7020 &sensorDebugPrimFlagsTable = sensorDebugPrimFlagsNames058153e0();
        if (sensorDebugPrimFlagsTable.size() == 0) {
            sensorDebugPrimFlagsTable.set(Name("Ground"), 0, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("Wall"), 1, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("TerrainDifference"), 2, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("TerrainRaycast"), 3, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("TerrainSpaceChecker"), 4, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("TerrainPoolLedges"), 5, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("TerrainCrossLedge"), 6, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("TerrainTrackingAxis"), 7, 0, 0);
            sensorDebugPrimFlagsTable.set(Name("Deformable"), 8, 0, 0);
        }
        Object016c7020 &sensorAvailableFlagsTable = sensorAvailableFlagsNames05815508();
        if (sensorAvailableFlagsTable.size() == 0) {
            sensorAvailableFlagsTable.set(Name("General"), 0, 0, 0);
            sensorAvailableFlagsTable.set(Name("Ground"), 1, 0, 0);
            sensorAvailableFlagsTable.set(Name("Wall"), 2, 0, 0);
            sensorAvailableFlagsTable.set(Name("TerrainDifference"), 3, 0, 0);
            sensorAvailableFlagsTable.set(Name("Hang"), 4, 0, 0);
            sensorAvailableFlagsTable.set(Name("Deformable"), 5, 0, 0);
            sensorAvailableFlagsTable.set(Name("Ledge"), 6, 0, 0);
            sensorAvailableFlagsTable.set(Name("Ladder"), 7, 0, 0);
            sensorAvailableFlagsTable.set(Name("Oops"), 8, 0, 0);
            sensorAvailableFlagsTable.set(Name("Crawl"), 24, 0, 0);
            sensorAvailableFlagsTable.set(Name("Rope"), 25, 0, 0);
            sensorAvailableFlagsTable.set(Name("Handrail"), 9, 0, 0);
            sensorAvailableFlagsTable.set(Name("Switch"), 10, 0, 0);
            sensorAvailableFlagsTable.set(Name("Capture"), 11, 0, 0);
            sensorAvailableFlagsTable.set(Name("Carry"), 12, 0, 0);
            sensorAvailableFlagsTable.set(Name("Chain"), 13, 0, 0);
            sensorAvailableFlagsTable.set(Name("Water"), 14, 0, 0);
            sensorAvailableFlagsTable.set(Name("CondorLandingPlace"), 15, 0, 0);
            sensorAvailableFlagsTable.set(Name("WallHide"), 16, 0, 0);
            sensorAvailableFlagsTable.set(Name("StruckSpear"), 17, 0, 0);
            sensorAvailableFlagsTable.set(Name("ColliderImpulse"), 18, 0, 0);
            sensorAvailableFlagsTable.set(Name("ImpactorImpulse"), 19, 0, 0);
            sensorAvailableFlagsTable.set(Name("JumpLandingPlace"), 20, 0, 0);
            sensorAvailableFlagsTable.set(Name("StickLandingPlace"), 21, 0, 0);
            sensorAvailableFlagsTable.set(Name("Ragdoll"), 22, 0, 0);
            sensorAvailableFlagsTable.set(Name("Wind"), 23, 0, 0);
            sensorAvailableFlagsTable.set(Name("Soldier"), 26, 0, 0);
            sensorAvailableFlagsTable.set(Name("ForwardGround"), 27, 0, 0);
            sensorAvailableFlagsTable.set(Name("TriggerSpace"), 28, 0, 0);
            sensorAvailableFlagsTable.set(Name("CondorAccessory"), 29, 0, 0);
        }
        D_5814e00 = &sensorAvailableFlagsTable;
        Object016cb6d0 &previousDynamicsStateTable = previousDynamicsStateNames05815630();
        if (previousDynamicsStateTable.size() == 0) {
            previousDynamicsStateTable.add(Name("None"), 0);
            previousDynamicsStateTable.add(Name("Boot"), 1);
            previousDynamicsStateTable.add(Name("Default"), 2);
            previousDynamicsStateTable.add(Name("Aerial"), 3);
            previousDynamicsStateTable.add(Name("Hang"), 4);
            previousDynamicsStateTable.add(Name("Ledge"), 5);
            previousDynamicsStateTable.add(Name("Oops"), 6);
            previousDynamicsStateTable.add(Name("Crawl"), 7);
            previousDynamicsStateTable.add(Name("Rope"), 8);
            previousDynamicsStateTable.add(Name("Ladder"), 9);
            previousDynamicsStateTable.add(Name("GroundNarrow"), 10);
            previousDynamicsStateTable.add(Name("Handrail"), 11);
            previousDynamicsStateTable.add(Name("Switch"), 12);
            previousDynamicsStateTable.add(Name("Lift"), 13);
            previousDynamicsStateTable.add(Name("Carry"), 14);
            previousDynamicsStateTable.add(Name("CarryConstraint"), 15);
            previousDynamicsStateTable.add(Name("Attach"), 16);
            previousDynamicsStateTable.add(Name("DirectLead"), 17);
            previousDynamicsStateTable.add(Name("Demo"), 18);
            previousDynamicsStateTable.add(Name("Chain"), 19);
            previousDynamicsStateTable.add(Name("Swim"), 20);
            previousDynamicsStateTable.add(Name("SwimCarry"), 21);
            previousDynamicsStateTable.add(Name("WallHide"), 22);
            previousDynamicsStateTable.add(Name("ForceMove"), 23);
            previousDynamicsStateTable.add(Name("Ragdoll"), 24);
            previousDynamicsStateTable.add(Name("Debug"), 25);
        }
        field.setNamed(0x1, 0x2, &customProxyFlagsTable, Name("CustomProxyFlags", false), 0xad8);
        fields.push(field);
        field.setNamed(0x1, 0x2, &colliderFlagsTable, Name("ColliderFlags", false), 0xadc);
        fields.push(field);
        field.setNamed(0x1, 0x2, &rotPosDeltaFlagsTable, Name("RotPosDeltaFlags", false), 0xae0);
        fields.push(field);
        field.setNamed(0x1, 0x2, &physicsFlagsTable, Name("PhysicsFlags", false), 0xae4);
        fields.push(field);
        field.setNamed(0x1, 0x2, &debugPrimFlagsTable, Name("DebugPrimFlags", false), 0xae8);
        fields.push(field);
        field.setNamed(0x1, 0x2, &sensorDebugPrimFlagsTable, Name("SensorDebugPrimFlags", false),
                       0xaec);
        fields.push(field);
        field.setNamed(0x1, 0x2, &sensorAvailableFlagsTable, Name("sensorAvailableFlags", false),
                       0xaf0);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("rayFilterSelf", false), 0xaf4);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("rayFilterTarget", false), 0xaf8);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("groundRayFilterTarget", false), 0xafc);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("wallRayFilterTarget", false), 0xb00);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("colliderFilterSelf", false), 0xb04);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("colliderFilterTarget", false), 0xb08);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("captureColliderIgnoreFilterTarget", false),
                       0xb10);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("impactRigidBodyFilterSelf", false), 0xb18);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("impactRigidBodyFilterTarget", false), 0xb1c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("sensorFilterSelf", false), 0xb24);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("sensorFilterTarget", false), 0xb28);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("waterFilterSelf", false), 0xb2c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("waterFilterTarget", false), 0xb30);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5946310, Name("colliderNonContactGroup", false), 0xb0c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5946310, Name("captureColliderNonContactGroup", false), 0xb14);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5946310, Name("impactRigidBodyNonContactGroup", false), 0xb20);
        fields.push(field);
        field.set(0x0, 0x3, Name("SurfaceTarget_triIndex", false), noTypeName(), 0x1b80);
        fields.push(field);
        field.set(0x4, 0x3, Name("SurfaceTarget_UV0", false), noTypeName(), 0x1b84);
        fields.push(field);
        field.set(0x4, 0x3, Name("SurfaceTarget_UV1", false), noTypeName(), 0x1b88);
        fields.push(field);
        field.set(0x7, 0x23, Name("rotDeltaOs", false), noTypeName(), 0xb70);
        fields.push(field);
        field.set(0x7, 0x3, Name("posDeltaOs", false), noTypeName(), 0xb80);
        fields.push(field);
        field.set(0x7, 0x23, Name("rotDelta", false), noTypeName(), 0xb90);
        fields.push(field);
        field.set(0x7, 0x3, Name("posDelta", false), noTypeName(), 0xba0);
        fields.push(field);
        field.set(0x7, 0x23, Name("preProcessRotDelta", false), noTypeName(), 0xbb0);
        fields.push(field);
        field.set(0x7, 0x3, Name("preProcessPosDelta", false), noTypeName(), 0xbc0);
        fields.push(field);
        field.set(0x4, 0x2, Name("RequestColliderMass", false), noTypeName(), 0xbf0);
        fields.push(field);
        field.set(0xc, 0x3, Name("ColliderEntity", false), entityName(), 0xbf8);
        fields.push(field);
        field.set(0xc, 0x3, Name("ColliderRigidBody", false), rigidBodyExtName(), 0xc00);
        fields.push(field);
        field.set(0xc, 0x2, Name("ColliderContainedEntity", false), entityName(), 0xc08);
        fields.push(field);
        field.set(0x4, 0x2, Name("ColliderRigidBodyShapeInterpolateDefaultTime", false),
                  noTypeName(), 0xc20);
        fields.push(field);
        field.set(0x4, 0x3, Name("ColliderRigidBodyShapeInterpolateTimeCount", false), noTypeName(),
                  0xc24);
        fields.push(field);
        field.set(0x4, 0x2, Name("ColliderPenetrationRadius", false), noTypeName(), 0xc6c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("ColliderPenetrationIgnoreFilterTarget", false),
                       0xe60);
        fields.push(field);
        field.set(0x4, 0x2, Name("ColliderPenetrationThresholdRbVelocityNorm", false), noTypeName(),
                  0xe64);
        fields.push(field);
        field.set(0x4, 0x2, Name("ColliderPenetrationThresholdRbAngularVelocityNorm", false),
                  noTypeName(), 0xe68);
        fields.push(field);
        Object016c72e0 &colliderShapeTypeTable = colliderShapeTypeNames05815720();
        if (colliderShapeTypeTable.size() == 0) {
            colliderShapeTypeTable.add(Name("Capsule"), 0);
            colliderShapeTypeTable.add(Name("Sphere"), 1);
        }
        field.setNamed(0x0, 0x0, &colliderShapeTypeTable, Name("ColliderShapeType", false), 0xe6c);
        fields.push(field);
        Object016c72e0 &colliderPenetrationPhase2CheckTypeTable =
            colliderPenetrationPhase2CheckTypeNames05815750();
        if (colliderPenetrationPhase2CheckTypeTable.size() == 0) {
            colliderPenetrationPhase2CheckTypeTable.add(Name("Raycast"), 0);
            colliderPenetrationPhase2CheckTypeTable.add(Name("SphereCast"), 1);
        }
        field.setNamed(0x0, 0x0, &colliderPenetrationPhase2CheckTypeTable,
                       Name("ColliderPenetrationPhase2CheckType", false), 0xe70);
        fields.push(field);
        field.set(0x4, 0x2, Name("ColliderMaxAngularVelocity", false), noTypeName(), 0xc34);
        fields.push(field);
        field.set(0x7, 0x2, Name("ColliderDefaultInvInertia", false), noTypeName(), 0xc40);
        fields.push(field);
        field.set(0x7, 0x2, Name("ColliderInvInertia", false), noTypeName(), 0xc50);
        fields.push(field);
        field.set(0xc, 0x3, Name("ImpactEntity", false), entityName(), 0xe78);
        fields.push(field);
        field.set(0xc, 0x3, Name("ImpactRigidBody", false), rigidBodyExtName(), 0xe80);
        fields.push(field);
        field.set(0xa, 0x3, Name("previousImpactRigidBodyParamName", false), noTypeName(), 0xea4);
        fields.push(field);
        field.set(0xa, 0x10002, Name("MultiImpactRigidBodyJointNames", false), noTypeName(), 0xea8);
        fields.push(field);
        field.set(0xc, 0x10002, Name("MultiImpactRigidBodyEntities", false), entityName(), 0xec0);
        fields.push(field);
        field.set(0xa, 0x10002, Name("MarkerVolumeNames", false), noTypeName(), 0xff8);
        fields.push(field);
        field.set(0xa, 0x10002, Name("MarkerVolumeAttachJointNames", false), noTypeName(), 0x1010);
        fields.push(field);
        field.set(0xa, 0x10002, Name("MarkerVolumeFilters", false), noTypeName(), 0x1028);
        fields.push(field);
        field.set(0x7, 0x10002, Name("MarkerVolumeSizes", false), noTypeName(), 0x1040);
        fields.push(field);
        field.set(0x7, 0x10002, Name("MarkerVolumeOffsets", false), noTypeName(), 0x1058);
        fields.push(field);
        field.set(0xc, 0x3, Name("worldSensor", false), overlapSensorExtName(), 0xb38);
        fields.push(field);
        field.set(0x4, 0x2, Name("WorldColliderTranslationRatio", false), noTypeName(), 0xb58);
        fields.push(field);
        field.set(0x4, 0x2, Name("WorldColliderRadiusRatio", false), noTypeName(), 0xb5c);
        fields.push(field);
        field.set(0x4, 0x2, Name("WorldColliderHeightRatio", false), noTypeName(), 0xb60);
        fields.push(field);
        field.set(0x4, 0x2, Name("SlopeSlipLimitVelocity", false), noTypeName(), 0xb64);
        fields.push(field);
        field.set(0xa, 0x2, Name("General_EventIdVolumeEnter", false), noTypeName(), 0x26a8);
        fields.push(field);
        field.set(0xa, 0x2, Name("General_EventIdVolumeLeave", false), noTypeName(), 0x26ac);
        fields.push(field);
        field.set(0xa, 0x2, Name("General_WaterSamplerSensorTag", false), noTypeName(), 0x26b0);
        fields.push(field);
        field.set(0xa, 0x2, Name("General_AllowJumpTag", false), noTypeName(), 0x26b4);
        fields.push(field);
        field.set(0xa, 0x2, Name("General_AllowJumpAngleTag", false), noTypeName(), 0x26c8);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_GestureMoveThresholdAngleDeg", false), noTypeName(),
                  0x26d8);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_GestureMoveDecisionAngleDeg", false), noTypeName(),
                  0x26dc);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_GestureMoveDecisionTime", false), noTypeName(), 0x26e0);
        fields.push(field);
        field.set(0xc, 0x2, Name("FallDetector_Shape", false), physicsShapeSphereName(), 0x28e0);
        fields.push(field);
        field.set(0x4, 0x2, Name("FallDetector_InsideOfCapsuleRadiusBias", false), noTypeName(),
                  0x28f0);
        fields.push(field);
        field.set(0xc, 0x2, Name("SurfaceSmoother_Shape", false), physicsShapeSphereName(), 0x2ae0);
        fields.push(field);
        field.set(0x4, 0x2, Name("SurfaceSmoother_ThresholdDistance", false), noTypeName(), 0x2af0);
        fields.push(field);
        field.set(0xc, 0x2, Name("ForwardFallDetector_Shape", false), physicsShapeSphereName(),
                  0x2ce0);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_TriggerSpaceDistance", false), noTypeName(), 0x34b0);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_TriggerSpaceRadius", false), noTypeName(), 0x34b4);
        fields.push(field);
        field.set(0x7, 0x2, Name("General_TriggerSpaceCastOffset", false), noTypeName(), 0x34c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("step", false), noTypeName(), 0x1b04);
        fields.push(field);
        field.set(0x0, 0x3, Name("onLand", false), noTypeName(), 0x1b0c);
        fields.push(field);
        field.set(0x0, 0x3, Name("isPreventedPenetration", false), noTypeName(), 0x1b10);
        fields.push(field);
        field.set(0x1, 0x3, Name("preventedPenetrationPhase", false), noTypeName(), 0x1b14);
        fields.push(field);
        field.setNamed(0x0, 0x3, previousStateTable, Name("PreviousState", false), 0x1c10);
        fields.push(field);
        field.setNamed(0x0, 0x3, previousStateTable, Name("PreviousFrameState", false), 0x1c14);
        fields.push(field);
        field.setNamed(0x0, 0x3, previousStateTable, Name("State", false), 0x1c18);
        fields.push(field);
        field.setNamed(0x0, 0x3, &previousDynamicsStateTable, Name("PreviousDynamicsState", false),
                       0x674);
        fields.push(field);
        field.setNamed(0x0, 0x3, &previousDynamicsStateTable,
                       Name("PreviousFrameDynamicsState", false), 0x678);
        fields.push(field);
        field.setNamed(0x0, 0x3, &previousDynamicsStateTable, Name("DynamicsState", false), 0x67c);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsAllowShapeParameterUpdate", false), noTypeName(), 0x6330);
        fields.push(field);
        field.set(0x0, 0x2, Name("IsResetRequest", false), noTypeName(), 0x6334);
        fields.push(field);
        field.set(0x0, 0x2, Name("IsReleaseRequestAllSensor", false), noTypeName(), 0x6338);
        fields.push(field);
        field.set(0x0, 0x2, Name("IsReleaseRequestChainSensor", false), noTypeName(), 0x633c);
        fields.push(field);
        field.set(0x1, 0x0, Name("ValidCircleRaycast", false), noTypeName(), 0x6340);
        fields.push(field);
        field.set(0x4, 0x0, Name("smoothAccelerationPastTime", false), noTypeName(), 0x6344);
        fields.push(field);
        field.set(0x0, 0x0, Name("smoothAccelerationCorrectPostVelocity", false), noTypeName(),
                  0x6348);
        fields.push(field);
        field.set(0x4, 0x2, Name("AnimAssocTransitContext.m_TransitionTime", false), noTypeName(),
                  0x1c34);
        fields.push(field);
        field.set(0xc, 0x3, Name("AnimAssocTransitContext.m_PrevData", false), D_5949950[0],
                  0x1c20);
        fields.push(field);
        field.set(0xc, 0x3, Name("AnimAssocTransitContext.m_CurrentData", false), D_5949950[0],
                  0x1c28);
        fields.push(field);
        field.set(0xc, 0x2, Name("ModifiedAssociationData", false), animationAssociationDataName(),
                  0x1c60);
        fields.push(field);
        field.set(0xc, 0x2, Name("DefaultPhysicsAssociationData", false),
                  physicsAssociationDataName(), 0x1c70);
        fields.push(field);
        field.set(0xc, 0x2, Name("ImpactRigidBodyParams", false), objectArrayName(), 0x1c78);
        fields.push(field);
        field.set(0xc, 0x2, Name("RagdollImpulseParams", false), objectArrayName(), 0x1c80);
        fields.push(field);
        field.set(0xc, 0x2, Name("ImpulseParams", false), objectArrayName(), 0x1c88);
        fields.push(field);
        field.set(0xa, 0x10002, Name("WindImpulseReceiveRdNodeNames", false), noTypeName(), 0x1c90);
        fields.push(field);
        field.set(0xa, 0x10002, Name("WaterImpulseReceiveRdNodeNames", false), noTypeName(),
                  0x1ca8);
        fields.push(field);
        field.set(0xa, 0x10002, Name("SkinSlippageBody_NodeNames", false), noTypeName(), 0x1cc0);
        fields.push(field);
        field.set(0x4, 0x10002, Name("SkinSlippageBody_NodeOverrideRadius", false), noTypeName(),
                  0x1cf0);
        fields.push(field);
        field.set(0x4, 0x10002, Name("SkinSlippageBody_MassCoefficients", false), noTypeName(),
                  0x1d08);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_InvYImpulse", false), noTypeName(), 0x1d20);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_VelocityImpulseCoefficient", false),
                  noTypeName(), 0x1d24);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_AccelImpulseCoefficient", false), noTypeName(),
                  0x1d28);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_Radius", false), noTypeName(), 0x1d2c);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_CapsuleHalfHeight", false), noTypeName(),
                  0x1d30);
        fields.push(field);
        field.set(0x7, 0x2, Name("SkinSlippageBody_CapsuleOffset", false), noTypeName(), 0x1d40);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_Mass", false), noTypeName(), 0x1d50);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_InterpolateTimeIn", false), noTypeName(),
                  0x1d54);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_InterpolateTimeOut", false), noTypeName(),
                  0x1d58);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_MassAttenuationMaxRatio", false), noTypeName(),
                  0x1d5c);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_MassAttenuationDistanceMax", false),
                  noTypeName(), 0x1d60);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_MassAttenuationDistanceMin", false),
                  noTypeName(), 0x1d64);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBody_ClimbJumpDelay", false), noTypeName(), 0x1d68);
        fields.push(field);
        field.set(0xa, 0x10002, Name("SkinSlippageTail_NodeNames", false), noTypeName(), 0x1d70);
        fields.push(field);
        field.set(0x4, 0x10002, Name("SkinSlippageTail_NodeOverrideRadius", false), noTypeName(),
                  0x1da0);
        fields.push(field);
        field.set(0x4, 0x10002, Name("SkinSlippageTail_MassCoefficients", false), noTypeName(),
                  0x1db8);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_InvYImpulse", false), noTypeName(), 0x1dd0);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_VelocityImpulseCoefficient", false),
                  noTypeName(), 0x1dd4);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_AccelImpulseCoefficient", false), noTypeName(),
                  0x1dd8);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_Radius", false), noTypeName(), 0x1ddc);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_CapsuleHalfHeight", false), noTypeName(),
                  0x1de0);
        fields.push(field);
        field.set(0x7, 0x2, Name("SkinSlippageTail_CapsuleOffset", false), noTypeName(), 0x1df0);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_Mass", false), noTypeName(), 0x1e00);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_InterpolateTimeIn", false), noTypeName(),
                  0x1e04);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_InterpolateTimeOut", false), noTypeName(),
                  0x1e08);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_MassAttenuationMaxRatio", false), noTypeName(),
                  0x1e0c);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_MassAttenuationDistanceMax", false),
                  noTypeName(), 0x1e10);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_MassAttenuationDistanceMin", false),
                  noTypeName(), 0x1e14);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageTail_ClimbJumpDelay", false), noTypeName(), 0x1e18);
        fields.push(field);
        field.set(0xa, 0x10002, Name("SkinSlippageBodySpear_NodeNames", false), noTypeName(),
                  0x1e20);
        fields.push(field);
        field.set(0x4, 0x10002, Name("SkinSlippageBodySpear_NodeOverrideRadius", false),
                  noTypeName(), 0x1e50);
        fields.push(field);
        field.set(0x4, 0x10002, Name("SkinSlippageBodySpear_MassCoefficients", false), noTypeName(),
                  0x1e68);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_InvYImpulse", false), noTypeName(), 0x1e80);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_VelocityImpulseCoefficient", false),
                  noTypeName(), 0x1e84);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_AccelImpulseCoefficient", false),
                  noTypeName(), 0x1e88);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_Radius", false), noTypeName(), 0x1e8c);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_Mass", false), noTypeName(), 0x1eb0);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_InterpolateTimeIn", false), noTypeName(),
                  0x1eb4);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_InterpolateTimeOut", false), noTypeName(),
                  0x1eb8);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_MassAttenuationMaxRatio", false),
                  noTypeName(), 0x1ebc);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_MassAttenuationDistanceMax", false),
                  noTypeName(), 0x1ec0);
        fields.push(field);
        field.set(0x4, 0x2, Name("SkinSlippageBodySpear_MassAttenuationDistanceMin", false),
                  noTypeName(), 0x1ec4);
        fields.push(field);
        field.set(0xc, 0x3, Name("CaptureColliderEntity", false), entityName(), 0x12b8);
        fields.push(field);
        field.set(0xc, 0x3, Name("CaptureColliderRigidBody", false), rigidBodyExtName(), 0x12c0);
        fields.push(field);
        field.set(0x4, 0x2, Name("CaptureColliderMassScale", false), noTypeName(), 0x12c8);
        fields.push(field);
        field.set(0x0, 0x3, Name("CaptureColliderUseTargetMass", false), noTypeName(), 0x12cc);
        fields.push(field);
        field.set(0x7, 0x2, Name("CaptureColliderDefaultInvInertia", false), noTypeName(), 0x12d0);
        fields.push(field);
        field.set(0x7, 0x2, Name("CaptureColliderInvInertia", false), noTypeName(), 0x12e0);
        fields.push(field);
        field.set(0x0, 0x2, Name("CaptureColliderEnableSetOfVelocity", false), noTypeName(),
                  0x12f0);
        fields.push(field);
        field.set(0xc, 0x3, Name("CaptureImpactEntity", false), entityName(), 0x1490);
        fields.push(field);
        field.set(0xc, 0x3, Name("CaptureImpactRigidBody", false), rigidBodyExtName(), 0x1498);
        fields.push(field);
        field.set(0xc, 0x10000, Name("Dynamics", false), dynamicsCharacterName(), 0x680);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_CondorLandingPlaceSensorFrontDistance", false),
                  noTypeName(), 0x38d0);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_CondorLandingPlaceSensorHeight", false), noTypeName(),
                  0x38d4);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_CondorLandingPlaceSensorUnderDistance", false),
                  noTypeName(), 0x38d8);
        fields.push(field);
        field.set(0x4, 0x2, Name("General_CondorLandingPlaceSensorSphereRadius", false),
                  noTypeName(), 0x38dc);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_GroundDetectRayStartOffset", false), noTypeName(),
                  0x25b0);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_GroundDetectRayEndOffset", false), noTypeName(),
                  0x25b4);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_CharaActionRayStartOffsetY", false), noTypeName(),
                  0x25b8);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_CharaActionRayEndOffsetY", false), noTypeName(),
                  0x25bc);
        fields.push(field);
        field.set(0x7, 0x3, Name("GeneralSensor_GroundDetectRayOffsetMsCurrent", false),
                  noTypeName(), 0x25e0);
        fields.push(field);
        field.set(0x4, 0x3,
                  Name("GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount", false),
                  noTypeName(), 0x25f0);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_ForwardGroundDetectRayStartOffset", false),
                  noTypeName(), 0x2604);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_ForwardGroundDetectRayEndOffset", false),
                  noTypeName(), 0x2608);
        fields.push(field);
        field.set(0x7, 0x2, Name("GeneralSensor_ForwardGroundDetectRayOffsetMs", false),
                  noTypeName(), 0x2610);
        fields.push(field);
        field.set(0x7, 0x2, Name("GeneralSensor_PositionOs", false), noTypeName(), 0x2620);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_FrontSideAngleOs", false), noTypeName(), 0x2630);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_BackSideAngleOs", false), noTypeName(), 0x2634);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_TopSideAngleOs", false), noTypeName(), 0x2638);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_BottomSideAngleOs", false), noTypeName(), 0x263c);
        fields.push(field);
        field.set(0xa, 0x2, Name("GeneralSensor_OffsetByBoneName", false), noTypeName(), 0x2640);
        fields.push(field);
        field.set(0xa, 0x2, Name("GeneralSensor_NearestSensorSearchByBoneName", false),
                  noTypeName(), 0x2644);
        fields.push(field);
        field.set(0x4, 0x2, Name("GeneralSensor_SameSpaceAcceptInputAngle", false), noTypeName(),
                  0x38e0);
        fields.push(field);
        field.set(0xa, 0x2, Name("GestureMoveEyeContactComplete", false), noTypeName(), 0x6358);
        fields.push(field);
        field.set(0xa, 0x2, Name("GestureMoveMarkerName", false), noTypeName(), 0x635c);
        fields.push(field);
        field.set(0x4, 0x2, Name("RegardContinuosCarryPivotFastMoveSpeed", false), noTypeName(),
                  0x637c);
        fields.push(field);
        field.set(0x4, 0x2, Name("RegardContinuosCarryPivotFastMoveTime", false), noTypeName(),
                  0x6380);
        fields.push(field);
        Object016c7020 &attachDebugPrimFlagsTable = attachDebugPrimFlagsNames058157b0();
        if (attachDebugPrimFlagsTable.size() == 0)
            attachDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &attachDebugPrimFlagsTable, Name("Attach_DebugPrimFlags", false),
                       0x5a94);
        fields.push(field);
        field.set(0x0, 0x0, Name("Attach_Allow", false), noTypeName(), 0x5ab0);
        fields.push(field);
        field.set(0xc, 0x3, Name("Attach_Owner", false), entityName(), 0x5ab8);
        fields.push(field);
        field.set(0xc, 0x3, Name("Attach_Parent", false), entityName(), 0x5ac0);
        fields.push(field);
        field.set(0xa, 0x3, Name("Attach_Action", false), noTypeName(), 0x5ac8);
        fields.push(field);
        field.set(0x0, 0x0, Name("Capture_Allow", false), noTypeName(), 0x5b40);
        fields.push(field);
        field.set(0xc, 0x3, Name("Capture_Target", false), entityName(), 0x5b48);
        fields.push(field);
        field.set(0xc, 0x3, Name("Capture_Source", false), entityName(), 0x5b50);
        fields.push(field);
        field.set(0xc, 0x0, Name("Carry_TreasureTarget", false), entityName(), 0x5910);
        fields.push(field);
        field.set(0x4, 0x0, Name("Carry_TreasureDuration", false), noTypeName(), 0x5918);
        fields.push(field);
        field.set(0x0, 0x0, Name("PhysicsConstraint_Allow", false), noTypeName(), 0x5b88);
        fields.push(field);
        field.set(0xc, 0x0, Name("PhysicsConstraint_Target", false), entityName(), 0x5b90);
        fields.push(field);
        field.set(0xc, 0x0, Name("PhysicsConstraint_TargetRigidBody", false), rigidBodyExtName(),
                  0x5b98);
        fields.push(field);
        field.set(0x7, 0x2, Name("GroundFrontJumpRay_StartOs", false), noTypeName(), 0x2cf0);
        fields.push(field);
        field.set(0x7, 0x2, Name("GroundFrontJumpRay_ViaOs", false), noTypeName(), 0x2d00);
        fields.push(field);
        field.set(0x7, 0x2, Name("GroundFrontJumpRay_EndOs", false), noTypeName(), 0x2d10);
        fields.push(field);
        field.set(0x7, 0x2, Name("GroundStickJumpRay_StartOs", false), noTypeName(), 0x2e80);
        fields.push(field);
        field.set(0x7, 0x2, Name("GroundStickJumpRay_ViaOs", false), noTypeName(), 0x2e90);
        fields.push(field);
        field.set(0x7, 0x2, Name("GroundStickJumpRay_EndOs", false), noTypeName(), 0x2ea0);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptNormalY", false), noTypeName(), 0x3200);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptActivelyNormalY", false), noTypeName(),
                  0x3204);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptGradient", false), noTypeName(), 0x3208);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptActivelyGradient", false), noTypeName(),
                  0x320c);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptSlopeAngle", false), noTypeName(),
                  0x3210);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptActivelySlopeAngle", false), noTypeName(),
                  0x3214);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptDownDiff", false), noTypeName(), 0x3218);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_AcceptDiffAngle", false), noTypeName(), 0x321c);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_WallDetectOffsetY", false), noTypeName(),
                  0x3220);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_SideDetectOffset", false), noTypeName(),
                  0x3224);
        fields.push(field);
        field.set(0x4, 0x2, Name("TerrainDifference_SideDetectHeight", false), noTypeName(),
                  0x3228);
        fields.push(field);
        field.set(0xa, 0x10002, Name("TerrainDifference_TargetCharacterIdentifierTags", false),
                  noTypeName(), 0x3270);
        fields.push(field);
        field.set(0xa, 0x10002, Name("TerrainDifference_TargetAnimationStateNames", false),
                  noTypeName(), 0x3288);
        fields.push(field);
        field.set(0xa, 0x10002, Name("TerrainDifference_TargetAnimationStateUserData", false),
                  noTypeName(), 0x32a0);
        fields.push(field);
        Object016c7020 &hangDebugPrimFlagsTable = hangDebugPrimFlagsNames058158d8();
        if (hangDebugPrimFlagsTable.size() == 0) {
            hangDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            hangDebugPrimFlagsTable.set(Name("DetectLocation"), 1, 0, 0);
            hangDebugPrimFlagsTable.set(Name("QueryAabb"), 2, 0, 0);
            hangDebugPrimFlagsTable.set(Name("IllegalTriangle"), 3, 0, 0);
            hangDebugPrimFlagsTable.set(Name("MeshSection"), 4, 0, 0);
            hangDebugPrimFlagsTable.set(Name("PredictTrackingAxis"), 5, 0, 0);
            hangDebugPrimFlagsTable.set(Name("PredictOriginAxis"), 6, 0, 0);
            hangDebugPrimFlagsTable.set(Name("SlipBySlope"), 7, 0, 0);
            hangDebugPrimFlagsTable.set(Name("ContactSolve"), 8, 0, 0);
            hangDebugPrimFlagsTable.set(Name("Ragdoll"), 9, 0, 0);
            hangDebugPrimFlagsTable.set(Name("AveragedTrans"), 10, 0, 0);
            hangDebugPrimFlagsTable.set(Name("DetectGround"), 11, 0, 0);
            hangDebugPrimFlagsTable.set(Name("MoveableBoundary"), 12, 0, 0);
            hangDebugPrimFlagsTable.set(Name("NonContactRbShape"), 13, 0, 0);
            hangDebugPrimFlagsTable.set(Name("NextLocationContact"), 14, 0, 0);
        }
        field.setNamed(0x1, 0x2, &hangDebugPrimFlagsTable, Name("Hang_DebugPrimFlags", false),
                       0x3924);
        fields.push(field);
        field.set(0x0, 0x2, Name("Hang_IsPriorityGround", false), noTypeName(), 0x3bb0);
        fields.push(field);
        field.set(0x4, 0x2, Name("Hang_SearchLength", false), noTypeName(), 0x3be0);
        fields.push(field);
        field.set(0x4, 0x2, Name("Hang_SearchVerticalAngle", false), noTypeName(), 0x3bc8);
        fields.push(field);
        field.set(0x4, 0x2, Name("Hang_SearchHorizontalAngle", false), noTypeName(), 0x3bcc);
        fields.push(field);
        field.set(0x4, 0x2, Name("Hang_GroundDetectRayOffset", false), noTypeName(), 0x3bd0);
        fields.push(field);
        field.set(0x4, 0x2, Name("Hang_GroundDetectRayAwayOffset", false), noTypeName(), 0x3bd4);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Hang_TargetCharacterIdentifierTags", false), noTypeName(),
                  0x3be8);
        fields.push(field);
        field.set(0x7, 0x2, Name("Hang_BackJumpSafeLandingPlace_RayStartOs", false), noTypeName(),
                  0x3930);
        fields.push(field);
        field.set(0x7, 0x2, Name("Hang_BackJumpSafeLandingPlace_RayViaOs", false), noTypeName(),
                  0x3940);
        fields.push(field);
        field.set(0x7, 0x2, Name("Hang_BackJumpSafeLandingPlace_RayEndOs", false), noTypeName(),
                  0x3950);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("Hang_RayFilterTarget", false), 0x3928);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Hang_IgnoreCondorArmorAttributeAssetNames", false),
                  noTypeName(), 0x3c78);
        fields.push(field);
        Object016c7020 &hangAroundDebugPrimFlagsTable = hangAroundDebugPrimFlagsNames05815a00();
        if (hangAroundDebugPrimFlagsTable.size() == 0) {
            hangAroundDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            hangAroundDebugPrimFlagsTable.set(Name("DetectLocation"), 1, 0, 0);
            hangAroundDebugPrimFlagsTable.set(Name("LeaveLocation"), 2, 0, 0);
            hangAroundDebugPrimFlagsTable.set(Name("MeshSection"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x2, &hangAroundDebugPrimFlagsTable,
                       Name("HangAround_DebugPrimFlags", false), 0x3c94);
        fields.push(field);
        field.set(0x4, 0x2, Name("HangAround_SearchLength", false), noTypeName(), 0x3dc0);
        fields.push(field);
        field.set(0x7, 0x2, Name("HangAround_SensorPositionOs", false), noTypeName(), 0x3dd0);
        fields.push(field);
        Object016c7020 &deformableDebugPrimFlagsTable = deformableDebugPrimFlagsNames05815b28();
        if (deformableDebugPrimFlagsTable.size() == 0) {
            deformableDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            deformableDebugPrimFlagsTable.set(Name("MeshSection"), 1, 0, 0);
            deformableDebugPrimFlagsTable.set(Name("DetectLocationMeshSection"), 2, 0, 0);
            deformableDebugPrimFlagsTable.set(Name("PredictTrackingAxis"), 3, 0, 0);
            deformableDebugPrimFlagsTable.set(Name("PredictOriginAxis"), 4, 0, 0);
            deformableDebugPrimFlagsTable.set(Name("AveragedTrans"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x2, &deformableDebugPrimFlagsTable,
                       Name("Deformable_DebugPrimFlags", false), 0x4124);
        fields.push(field);
        field.set(0x4, 0x2, Name("Deformable_SearchLength", false), noTypeName(), 0x4210);
        fields.push(field);
        field.set(0x4, 0x2, Name("Deformable_SearchHeight", false), noTypeName(), 0x4214);
        fields.push(field);
        field.set(0x4, 0x2, Name("Deformable_SearchAngle", false), noTypeName(), 0x4218);
        fields.push(field);
        field.set(0x7, 0x2, Name("Deformable_SensorPositionOs", false), noTypeName(), 0x4220);
        fields.push(field);
        field.set(0x0, 0x2, Name("Deformable_EnableDetecTLocationMeshSectionQuery", false),
                  noTypeName(), 0x42e0);
        fields.push(field);
        Object016c7020 &deformableMeshSectionDispFlagsTable =
            deformableMeshSectionDispFlagsNames05815c50();
        if (deformableMeshSectionDispFlagsTable.size() == 0) {
            deformableMeshSectionDispFlagsTable.set(Name("Disc"), 0, 0, 0);
            deformableMeshSectionDispFlagsTable.set(Name("Section"), 1, 0, 0);
            deformableMeshSectionDispFlagsTable.set(Name("Process"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x2, &deformableMeshSectionDispFlagsTable,
                       Name("Deformable_MeshSectionDispFlags", false), 0x4620);
        fields.push(field);
        field.setNamed(0x1, 0x2, &deformableMeshSectionDispFlagsTable,
                       Name("Deformable_DetectLocationMeshSectionDispFlags", false), 0x4624);
        fields.push(field);
        field.set(0x0, 0x2, Name("Deformable_DetectLocationMeshSectionDispSegmentIndex", false),
                  noTypeName(), 0x4628);
        fields.push(field);
        Object016c7020 &ledgeDebugPrimFlagsTable = ledgeDebugPrimFlagsNames05815d78();
        if (ledgeDebugPrimFlagsTable.size() == 0) {
            ledgeDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("PoolLedges"), 1, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("UpperLowerLedges"), 2, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("NarrowLedge"), 3, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("LowerLeftRightLedges"), 4, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("GroundNarrowApproachedInfo"), 5, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("BoundingShapeBox"), 6, 0, 0);
            ledgeDebugPrimFlagsTable.set(Name("GuideLandingPlace"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x2, &ledgeDebugPrimFlagsTable, Name("Ledge_DebugPrimFlags", false),
                       0x4634);
        fields.push(field);
        field.set(0x4, 0x2, Name("Ledge_TestUpperAcceptHeightOffset", false), noTypeName(), 0x4670);
        fields.push(field);
        field.set(0x4, 0x2, Name("Ledge_TestLowerAcceptHeightOffset", false), noTypeName(), 0x4674);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_TestUpperAcceptBoundingBoxHalfSize", false), noTypeName(),
                  0x4680);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_TestLowerAcceptBoundingBoxHalfSize", false), noTypeName(),
                  0x4690);
        fields.push(field);
        field.set(0x4, 0x2, Name("Ledge_ValidSensorDistance", false), noTypeName(), 0x46a4);
        fields.push(field);
        field.set(0x4, 0x2, Name("Ledge_ValidOutsideLedgeDistance", false), noTypeName(), 0x46a8);
        fields.push(field);
        field.set(0x4, 0x2, Name("Ledge_NearestLedgeExcludeDistance", false), noTypeName(), 0x46b0);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_BackJumpSafeLandingPlace_RayStartOs", false), noTypeName(),
                  0x4700);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_BackJumpSafeLandingPlace_RayViaOs", false), noTypeName(),
                  0x4710);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_BackJumpSafeLandingPlace_RayEndOs", false), noTypeName(),
                  0x4720);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_GuideSafeLandingPlace_RayStartOs", false), noTypeName(),
                  0x4890);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_GuideSafeLandingPlace_RayViaOs", false), noTypeName(),
                  0x48a0);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ledge_GuideSafeLandingPlace_RayEndOs", false), noTypeName(),
                  0x48b0);
        fields.push(field);
        field.set(0x4, 0x2, Name("Ledge_ValidSensorLeftRightDistance", false), noTypeName(),
                  0x46ac);
        fields.push(field);
        Object016c7020 &oopsDebugPrimFlagsTable = oopsDebugPrimFlagsNames05815ea0();
        if (oopsDebugPrimFlagsTable.size() == 0) {
            oopsDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            oopsDebugPrimFlagsTable.set(Name("PoolLedges"), 1, 0, 0);
            oopsDebugPrimFlagsTable.set(Name("ArrivalInfo"), 2, 0, 0);
            oopsDebugPrimFlagsTable.set(Name("CrossLedge"), 3, 0, 0);
            oopsDebugPrimFlagsTable.set(Name("CrossLedgeByOffset"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x2, &oopsDebugPrimFlagsTable, Name("Oops_DebugPrimFlags", false),
                       0x4f84);
        fields.push(field);
        field.set(0x0, 0x2, Name("Oops_AvailableFindCrossLedge", false), noTypeName(), 0x5070);
        fields.push(field);
        field.set(0x4, 0x2, Name("Oops_ValidSensorDistance", false), noTypeName(), 0x4f90);
        fields.push(field);
        Object016c7020 &crawlDebugPrimFlagsTable = crawlDebugPrimFlagsNames05815fc8();
        if (crawlDebugPrimFlagsTable.size() == 0) {
            crawlDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            crawlDebugPrimFlagsTable.set(Name("PoolLedges"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &crawlDebugPrimFlagsTable, Name("Crawl_DebugPrimFlags", false),
                       0x5084);
        fields.push(field);
        Object016c7020 &ropeDebugPrimFlagsTable = ropeDebugPrimFlagsNames058160f0();
        if (ropeDebugPrimFlagsTable.size() == 0) {
            ropeDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            ropeDebugPrimFlagsTable.set(Name("PoolLedges"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &ropeDebugPrimFlagsTable, Name("Rope_DebugPrimFlags", false),
                       0x5124);
        fields.push(field);
        field.set(0x4, 0x2, Name("Rope_ValidSensorDistance", false), noTypeName(), 0x5134);
        fields.push(field);
        Object016c7020 &ragdollDebugPrimFlagsTable = ragdollDebugPrimFlagsNames05816218();
        if (ragdollDebugPrimFlagsTable.size() == 0) {
            ragdollDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            ragdollDebugPrimFlagsTable.set(Name("FrontDir"), 1, 0, 0);
            ragdollDebugPrimFlagsTable.set(Name("Coordinate"), 2, 0, 0);
            ragdollDebugPrimFlagsTable.set(Name("Slope"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x2, &ragdollDebugPrimFlagsTable, Name("Ragdoll_DebugPrimFlags", false),
                       0x534c);
        fields.push(field);
        field.set(0xa, 0x2, Name("Ragdoll_FrontTriangleName1", false), noTypeName(), 0x52f0);
        fields.push(field);
        field.set(0xa, 0x2, Name("Ragdoll_FrontTriangleName2", false), noTypeName(), 0x52f4);
        fields.push(field);
        field.set(0xa, 0x2, Name("Ragdoll_FrontTriangleName3", false), noTypeName(), 0x52f8);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Ragdoll_UpNodeNamesList", false), noTypeName(), 0x5318);
        fields.push(field);
        field.set(0xa, 0x2, Name("Ragdoll_VelocityMeasureNodeName", false), noTypeName(), 0x5348);
        fields.push(field);
        field.set(0x4, 0x3, Name("Ragdoll_SensorFaceupRate", false), noTypeName(), 0x52a0);
        fields.push(field);
        Object016c7020 &ladderDebugPrimFlagsTable = ladderDebugPrimFlagsNames05816340();
        if (ladderDebugPrimFlagsTable.size() == 0) {
            ladderDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            ladderDebugPrimFlagsTable.set(Name("PoolLedges"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &ladderDebugPrimFlagsTable, Name("Ladder_DebugPrimFlags", false),
                       0x53c4);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ladder_BackJumpSafeLandingPlace.m_RayStartOs", false),
                  noTypeName(), 0x53f0);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ladder_BackJumpSafeLandingPlace.m_RayViaOs", false), noTypeName(),
                  0x5400);
        fields.push(field);
        field.set(0x7, 0x2, Name("Ladder_BackJumpSafeLandingPlace.m_RayEndOs", false), noTypeName(),
                  0x5410);
        fields.push(field);
        Object016c7020 &handrailDebugPrimFlagsTable = handrailDebugPrimFlagsNames05816468();
        if (handrailDebugPrimFlagsTable.size() == 0)
            handrailDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &handrailDebugPrimFlagsTable,
                       Name("Handrail_DebugPrimFlags", false), 0x56a4);
        fields.push(field);
        Object016c7020 &switchDebugPrimFlagsTable = switchDebugPrimFlagsNames05816590();
        if (switchDebugPrimFlagsTable.size() == 0)
            switchDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &switchDebugPrimFlagsTable, Name("Switch_DebugPrimFlags", false),
                       0x5734);
        fields.push(field);
        Object016c7020 &carryDebugPrimFlagsTable = carryDebugPrimFlagsNames058166b8();
        if (carryDebugPrimFlagsTable.size() == 0)
            carryDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &carryDebugPrimFlagsTable, Name("Carry_DebugPrimFlags", false),
                       0x57d4);
        fields.push(field);
        Object016c7020 &chainDebugPrimFlagsTable = chainDebugPrimFlagsNames058167e0();
        if (chainDebugPrimFlagsTable.size() == 0)
            chainDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        Object016c7020 &chainFeatureFlagsTable = chainFeatureFlagsNames05816908();
        if (chainFeatureFlagsTable.size() == 0) {
            chainFeatureFlagsTable.set(Name("GenerateConstraint"), 0, 0, 0);
            chainFeatureFlagsTable.set(Name("UseTargetRigidBodyMass"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &chainDebugPrimFlagsTable, Name("Chain_DebugPrimFlags", false),
                       0x5bf8);
        fields.push(field);
        field.setNamed(0x1, 0x2, &chainFeatureFlagsTable, Name("Chain_FeatureFlags", false),
                       0x5bf4);
        fields.push(field);
        field.set(0x4, 0x2, Name("Chain_BindRotationDistanceToTop", false), noTypeName(), 0x5c6c);
        fields.push(field);
        field.set(0x7, 0x2, Name("Chain_BackJumpSafeLandingPlace_RayStartOs", false), noTypeName(),
                  0x5c70);
        fields.push(field);
        field.set(0x7, 0x2, Name("Chain_BackJumpSafeLandingPlace_RayViaOs", false), noTypeName(),
                  0x5c80);
        fields.push(field);
        field.set(0x7, 0x2, Name("Chain_BackJumpSafeLandingPlace_RayEndOs", false), noTypeName(),
                  0x5c90);
        fields.push(field);
        field.set(0x4, 0x2, Name("Chain_ReplaceMassForConstraint", false), noTypeName(), 0x5e00);
        fields.push(field);
        Object016c7020 &waterDebugPrimFlagsTable = waterDebugPrimFlagsNames05816a30();
        if (waterDebugPrimFlagsTable.size() == 0) {
            waterDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
            waterDebugPrimFlagsTable.set(Name("Surface"), 1, 0, 0);
            waterDebugPrimFlagsTable.set(Name("Buoyancy"), 2, 0, 0);
            waterDebugPrimFlagsTable.set(Name("SampleBone"), 3, 0, 0);
            waterDebugPrimFlagsTable.set(Name("WaterStream"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x2, &waterDebugPrimFlagsTable, Name("Water_DebugPrimFlags", false),
                       0x5f54);
        fields.push(field);
        field.set(0x4, 0x2, Name("Water_ForceScale", false), noTypeName(), 0x5ffc);
        fields.push(field);
        Object016c7020 &struckSpearDebugPrimFlagsTable = struckSpearDebugPrimFlagsNames05816b58();
        if (struckSpearDebugPrimFlagsTable.size() == 0)
            struckSpearDebugPrimFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &struckSpearDebugPrimFlagsTable,
                       Name("StruckSpear_DebugPrimFlags", false), 0x60f4);
        fields.push(field);
        field.set(0x7, 0x2, Name("StruckSpear_PulloutStandOffset", false), noTypeName(), 0x6200);
        fields.push(field);
        field.set(0xa, 0x2, Name("Wind_SearchWindBoneName", false), noTypeName(), 0x6240);
        fields.push(field);
        field.set(0xa, 0x2, Name("Wind_SearchShockBallBoneName", false), noTypeName(), 0x6244);
        fields.push(field);
        fields.lock.unlock();
        D_5814e08 = FUN_00cbb0e0(D_5945a38, customProxyExtName(), characterProxyExtName().index,
                                 0xade0, &fields, 0x100, FUN_006e1da0, FUN_006e1ef0, 0, 1);
    }
    D_16dc090 = saved;
}
