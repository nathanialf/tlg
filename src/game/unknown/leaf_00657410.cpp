/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object016cb468.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_006572b0.cpp, leaf_00657400.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_006572b0(void *, const Name &name);
void FUN_00657400(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of GameCameraParam */
extern Type00503fb0 *D_5811608; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5810370 (guard 0x5810368)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gameCameraParamName() /* derived name */
{
    static Name D_5810370("GameCameraParam", false);
    return D_5810370;
}

/* derived names: the named values of "baseFlags", "rodFlags", "rodLengthExtValidFlags", "rodYawBasisType", "rodRootOffsetApplyType", "tightFlags", "gazeFlags", "gazeTargetType", "keyFlags", "targetTargetType", "moveVecFlags", "autoAvoidFlags", "objAvoidFlags", "preAvoidFlags", "narrowAvoidFlags", "preShortenFlags", "camSurfaceFlags", "noticeFlags", "objSensorFlags", "nearCondorFlags", "wipeFlags", "wipeCondition": guarded static tables (0x5811740, guard 0x5811738, vtable 0x16c7020; 0x5811868, guard 0x5811860, vtable 0x16c7020; 0x5811990, guard 0x5811988, vtable 0x16c7020; 0x58116a8, guard 0x58116a0, vtable 0x16c7498; 0x5811710, guard 0x5811708, vtable 0x16c72e0; 0x5811ab8, guard 0x5811ab0, vtable 0x16c7020; 0x5811be0, guard 0x5811bd8, vtable 0x16c7020; 0x5811618, guard 0x5811610, vtable 0x16cb468; 0x5811d08, guard 0x5811d00, vtable 0x16c7020; 0x5811e30, guard 0x5811e28, vtable 0x16c7498; 0x5811e98, guard 0x5811e90, vtable 0x16c7020; 0x5811fc0, guard 0x5811fb8, vtable 0x16c7020; 0x58120e8, guard 0x58120e0, vtable 0x16c7020; 0x5812210, guard 0x5812208, vtable 0x16c7020; 0x5812338, guard 0x5812330, vtable 0x16c7020; 0x5812460, guard 0x5812458, vtable 0x16c7020; 0x5812588, guard 0x5812580, vtable 0x16c7020; 0x58126b0, guard 0x58126a8, vtable 0x16c7020; 0x58127d8, guard 0x58127d0, vtable 0x16c7020; 0x5812900, guard 0x58128f8, vtable 0x16c7020; 0x5812a28, guard 0x5812a20, vtable 0x16c7020; 0x5812b50, guard 0x5812b48, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &baseFlagsNames05811740() /* derived name */
{
    static Object016c7020 D_5811740;
    return D_5811740;
}

inline Object016c7020 &rodFlagsNames05811868() /* derived name */
{
    static Object016c7020 D_5811868;
    return D_5811868;
}

inline Object016c7020 &rodLengthExtValidFlagsNames05811990() /* derived name */
{
    static Object016c7020 D_5811990;
    return D_5811990;
}

inline Object016c7498 &rodYawBasisTypeNames058116a8() /* derived name */
{
    static Object016c7498 D_58116a8;
    return D_58116a8;
}

inline Object016c72e0 &rodRootOffsetApplyTypeNames05811710() /* derived name */
{
    static Object016c72e0 D_5811710;
    return D_5811710;
}

inline Object016c7020 &tightFlagsNames05811ab8() /* derived name */
{
    static Object016c7020 D_5811ab8;
    return D_5811ab8;
}

inline Object016c7020 &gazeFlagsNames05811be0() /* derived name */
{
    static Object016c7020 D_5811be0;
    return D_5811be0;
}

inline Object016cb468 &gazeTargetTypeNames05811618() /* derived name */
{
    static Object016cb468 D_5811618;
    return D_5811618;
}

inline Object016c7020 &keyFlagsNames05811d08() /* derived name */
{
    static Object016c7020 D_5811d08;
    return D_5811d08;
}

inline Object016c7498 &targetTargetTypeNames05811e30() /* derived name */
{
    static Object016c7498 D_5811e30;
    return D_5811e30;
}

inline Object016c7020 &moveVecFlagsNames05811e98() /* derived name */
{
    static Object016c7020 D_5811e98;
    return D_5811e98;
}

inline Object016c7020 &autoAvoidFlagsNames05811fc0() /* derived name */
{
    static Object016c7020 D_5811fc0;
    return D_5811fc0;
}

inline Object016c7020 &objAvoidFlagsNames058120e8() /* derived name */
{
    static Object016c7020 D_58120e8;
    return D_58120e8;
}

inline Object016c7020 &preAvoidFlagsNames05812210() /* derived name */
{
    static Object016c7020 D_5812210;
    return D_5812210;
}

inline Object016c7020 &narrowAvoidFlagsNames05812338() /* derived name */
{
    static Object016c7020 D_5812338;
    return D_5812338;
}

inline Object016c7020 &preShortenFlagsNames05812460() /* derived name */
{
    static Object016c7020 D_5812460;
    return D_5812460;
}

inline Object016c7020 &camSurfaceFlagsNames05812588() /* derived name */
{
    static Object016c7020 D_5812588;
    return D_5812588;
}

inline Object016c7020 &noticeFlagsNames058126b0() /* derived name */
{
    static Object016c7020 D_58126b0;
    return D_58126b0;
}

inline Object016c7020 &objSensorFlagsNames058127d8() /* derived name */
{
    static Object016c7020 D_58127d8;
    return D_58127d8;
}

inline Object016c7020 &nearCondorFlagsNames05812900() /* derived name */
{
    static Object016c7020 D_5812900;
    return D_5812900;
}

inline Object016c7020 &wipeFlagsNames05812a28() /* derived name */
{
    static Object016c7020 D_5812a28;
    return D_5812a28;
}

inline Object016c7020 &wipeConditionNames05812b50() /* derived name */
{
    static Object016c7020 D_5812b50;
    return D_5812b50;
}

/* derived names: the registration of the class "GameCameraParam" under "Object" (0x500 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "Base_Flags" at +0x24 (kind 0x1, on the table baseFlagsNames); "Base_FovDeg" at +0x28 (kind 0x4);
 * "Base_ValidTime" at +0x2c (kind 0x4); "Base_ActivateTime" at +0x30 (kind 0x4); "Base_FadeTime" at
 * +0x34 (kind 0x4); "Base_CharaNearClip" at +0x38 (kind 0x4); "Base_ParamInterpIn" at +0x3c (kind
 * 0x4); "Base_ParamInterpOut" at +0x40 (kind 0x4); "Base_SpringBasePos_Str" at +0x48 (kind 0x4);
 * "Base_SpringBasePos_Range" at +0x4c (kind 0x5); "Base_SpringBasePos_Fric" at +0x54 (kind 0x5);
 * "Base_SpringBasePosXZ_Str" at +0x60 (kind 0x4); "Base_SpringBasePosXZ_Range" at +0x64 (kind 0x5);
 * "Base_SpringBasePosXZ_Fric" at +0x6c (kind 0x5); "Base_SpringBasePosY_Str" at +0x78 (kind 0x4);
 * "Base_SpringBasePosY_Range" at +0x7c (kind 0x5); "Base_SpringBasePosY_Fric" at +0x84 (kind 0x5);
 * "Base_SpringFov_Str" at +0x90 (kind 0x4); "Base_SpringFov_Range" at +0x94 (kind 0x5);
 * "Base_SpringFov_Fric" at +0x9c (kind 0x5); "Rod_Flags" at +0xb0 (kind 0x1, on the table
 * rodFlagsNames); "Rod_LengthBase" at +0xb4 (kind 0x4); "Rod_LengthMin" at +0xb8 (kind 0x4);
 * "Rod_LengthExtend" at +0xbc (kind 0x4); "Rod_LengthExtendPitchLimitDeg" at +0xc0 (kind 0x4);
 * "Rod_LengthRestoreTime" at +0xc4 (kind 0x4); "Rod_LengthCrossExtend" at +0xc8 (kind 0x4);
 * "Rod_LengthCrossExtendRangeDeg" at +0xcc (kind 0x4); "Rod_LengthByPitch" at +0xd0 (kind 0x4);
 * "Rod_LengthExtValidFlags" at +0xd4 (kind 0x1, on the table rodLengthExtValidFlagsNames);
 * "Rod_PitchBaseDeg" at +0xd8 (kind 0x4); "Rod_PitchMinDeg" at +0xdc (kind 0x4); "Rod_PitchMaxDeg"
 * at +0xe0 (kind 0x4); "Rod_PitchHardness" at +0xe4 (kind 0x4); "Rod_ShortenPitchBaseDeg" at +0xe8
 * (kind 0x4); "Rod_YawBasisType" at +0xec (kind 0x0, on the table rodYawBasisTypeNames);
 * "Rod_YawBaseDeg" at +0xf0 (kind 0x4); "Rod_YawRangeDeg" at +0xf4 (kind 0x4); "Rod_YawAddGazeDeg"
 * at +0xf8 (kind 0x4); "Rod_YawHardness" at +0xfc (kind 0x4); "Rod_YawTarget" at +0x100 (kind 0xa);
 * "Rod_InertiaInterp" at +0x104 (kind 0x4); "Rod_RootOffset" at +0x110 (kind 0x7);
 * "Rod_RootOffsetBasisType" at +0x120 (kind 0x0, on the table rodYawBasisTypeNames);
 * "Rod_RootOffsetApplyType" at +0x124 (kind 0x0, on the table rodRootOffsetApplyTypeNames);
 * "Rod_RootOffsetInterp" at +0x128 (kind 0x4); "Rod_RootOfsByPitch" at +0x130 (kind 0x7);
 * "Rod_RootOfsByPitchBorderDeg" at +0x140 (kind 0x4); "Rod_FovByPitchDeg" at +0x144 (kind 0x4);
 * "Rod_FovByPitchBorderDeg" at +0x148 (kind 0x4); "Rod_SpringPosXZ_Str" at +0x150 (kind 0x4);
 * "Rod_SpringPosXZ_Range" at +0x154 (kind 0x5); "Rod_SpringPosXZ_Fric" at +0x15c (kind 0x5);
 * "Rod_SpringPosY_Str" at +0x168 (kind 0x4); "Rod_SpringPosY_Range" at +0x16c (kind 0x5);
 * "Rod_SpringPosY_Fric" at +0x174 (kind 0x5); "Rod_SpringLength_Str" at +0x180 (kind 0x4);
 * "Rod_SpringLength_Range" at +0x184 (kind 0x5); "Rod_SpringLength_Fric" at +0x18c (kind 0x5);
 * "Rod_SpringShorten_Str" at +0x198 (kind 0x4); "Rod_SpringShorten_Range" at +0x19c (kind 0x5);
 * "Rod_SpringShorten_Fric" at +0x1a4 (kind 0x5); "Rod_SpringPitch_Str" at +0x1b0 (kind 0x4);
 * "Rod_SpringPitch_Range" at +0x1b4 (kind 0x5); "Rod_SpringPitch_Fric" at +0x1bc (kind 0x5);
 * "Rod_SpringYaw_Str" at +0x1c8 (kind 0x4); "Rod_SpringYaw_Range" at +0x1cc (kind 0x5);
 * "Rod_SpringYaw_Fric" at +0x1d4 (kind 0x5); "Tight_Flags" at +0x1e0 (kind 0x1, on the table
 * tightFlagsNames); "Tight_PitchDeg" at +0x1e4 (kind 0x5); "Tight_Length" at +0x1ec (kind 0x5);
 * "Tight_RotVelDeg" at +0x1f4 (kind 0x5); "Tight_MoveDirDeg" at +0x1fc (kind 0x5); "Tight_Interp"
 * at +0x204 (kind 0x4); "Gaze_Flags" at +0x210 (kind 0x1, on the table gazeFlagsNames);
 * "Gaze_TargetType" at +0x214 (kind 0x0, on the table gazeTargetTypeNames); "Gaze_TargetName" at
 * +0x218 (kind 0xa); "Gaze_PitchOfsLimitDeg" at +0x21c (kind 0x4); "Gaze_Offset" at +0x220 (kind
 * 0x7); "Gaze_OffsetBasisType" at +0x230 (kind 0x0, on the table rodYawBasisTypeNames);
 * "Gaze_OffsetApplyType" at +0x234 (kind 0x0, on the table rodRootOffsetApplyTypeNames);
 * "Gaze_SpringGazePos_Str" at +0x23c (kind 0x4); "Gaze_SpringGazePos_Range" at +0x240 (kind 0x5);
 * "Gaze_SpringGazePos_Fric" at +0x248 (kind 0x5); "Gaze_SpringLookPitch_Str" at +0x254 (kind 0x4);
 * "Gaze_SpringLookPitch_Range" at +0x258 (kind 0x5); "Gaze_SpringLookPitch_Fric" at +0x260 (kind
 * 0x5); "Gaze_SpringLookYaw_Str" at +0x26c (kind 0x4); "Gaze_SpringLookYaw_Range" at +0x270 (kind
 * 0x5); "Gaze_SpringLookYaw_Fric" at +0x278 (kind 0x5); "Key_Flags" at +0x280 (kind 0x1, on the
 * table keyFlagsNames); "Key_AngleVelocityDeg" at +0x284 (kind 0x4); "Key_AngleFadeRangeDeg" at
 * +0x288 (kind 0x4); "Key_PitchRatio" at +0x28c (kind 0x4); "Key_CancelWaitTime" at +0x290 (kind
 * 0x4); "Key_CancelRestoreTime" at +0x294 (kind 0x4); "Key_InputDeniedTime" at +0x298 (kind 0x4);
 * "Target_TargetName" at +0x2a0 (kind 0xa); "Target_TargetType" at +0x2a4 (kind 0x0, on the table
 * targetTargetTypeNames); "Target_JointName" at +0x2a8 (kind 0xa); "Target_Offset" at +0x2b0 (kind
 * 0x7); "Target_HeadOfsY" at +0x2c0 (kind 0x4); "Target_QuatInterp" at +0x2c4 (kind 0x4);
 * "Target_MoveQuatInterp" at +0x2c8 (kind 0x4); "Target_SwitchInterp" at +0x2cc (kind 0x4);
 * "MoveVec_Flags" at +0x2d0 (kind 0x1, on the table moveVecFlagsNames); "MoveVec_BaseInterp" at
 * +0x2d4 (kind 0x4); "MoveVec_GazeScaleXZ" at +0x2d8 (kind 0x4); "MoveVec_GazeScaleY" at +0x2dc
 * (kind 0x4); "MoveVec_GazeMaxDistXZ" at +0x2e0 (kind 0x4); "MoveVec_GazeMinDistXZ" at +0x2e8 (kind
 * 0x4); "MoveVec_GazeMaxDistY" at +0x2e4 (kind 0x4); "MoveVec_GazeMinDistY" at +0x2ec (kind 0x4);
 * "AutoAvoid_Flags" at +0x2f0 (kind 0x1, on the table autoAvoidFlagsNames);
 * "AutoAvoid_Terrain_WaitTime" at +0x2f4 (kind 0x4); "AutoAvoid_Terrain_PitchVelDeg" at +0x2f8
 * (kind 0x4); "AutoAvoid_Terrain_YawVelDeg" at +0x2fc (kind 0x4); "AutoAvoid_Terrain_AccInterp" at
 * +0x300 (kind 0x4); "AutoAvoid_Terrain_OutRatio" at +0x304 (kind 0x4); "AutoAvoid_Condor_WaitTime"
 * at +0x308 (kind 0x4); "AutoAvoid_Condor_PitchVelDeg" at +0x30c (kind 0x4);
 * "AutoAvoid_Condor_YawVelDeg" at +0x310 (kind 0x4); "AutoAvoid_Condor_AccInterp" at +0x314 (kind
 * 0x4); "AutoAvoid_Condor_OutRatio" at +0x318 (kind 0x4); "ObjAvoid_Flags" at +0x31c (kind 0x1, on
 * the table objAvoidFlagsNames); "ObjAvoid_Radius" at +0x320 (kind 0x4);
 * "ObjAvoid_SpringCenterPos_Str" at +0x328 (kind 0x4); "ObjAvoid_SpringCenterPos_Range" at +0x32c
 * (kind 0x5); "ObjAvoid_SpringCenterPos_Fric" at +0x334 (kind 0x5); "ObjAvoid_SpringRodYaw_Str" at
 * +0x340 (kind 0x4); "ObjAvoid_SpringRodYaw_Range" at +0x344 (kind 0x5);
 * "ObjAvoid_SpringRodYaw_Fric" at +0x34c (kind 0x5); "PreAvoid_Flags" at +0x354 (kind 0x1, on the
 * table preAvoidFlagsNames); "PreAvoid_Dist" at +0x358 (kind 0x4); "PreAvoid_Space" at +0x35c (kind
 * 0x4); "PreAvoid_AddPitch" at +0x360 (kind 0x4); "PreAvoid_SpringPitch_Str" at +0x368 (kind 0x4);
 * "PreAvoid_SpringPitch_Range" at +0x36c (kind 0x5); "PreAvoid_SpringPitch_Fric" at +0x374 (kind
 * 0x5); "PreAvoid_SpringYaw_Str" at +0x380 (kind 0x4); "PreAvoid_SpringYaw_Range" at +0x384 (kind
 * 0x5); "PreAvoid_SpringYaw_Fric" at +0x38c (kind 0x5); "NarrowAvoid_Flags" at +0x394 (kind 0x1, on
 * the table narrowAvoidFlagsNames); "NarrowAvoid_StartRodLen" at +0x398 (kind 0x4);
 * "NarrowAvoid_EndRodLen" at +0x39c (kind 0x4); "NarrowAvoid_WaitTime" at +0x3a0 (kind 0x4);
 * "NarrowAvoid_PitchVelDeg" at +0x3a4 (kind 0x4); "NarrowAvoid_YawVelDeg" at +0x3a8 (kind 0x4);
 * "NarrowAvoid_AccInterp" at +0x3ac (kind 0x4); "PreShorten_Flags" at +0x3b0 (kind 0x1, on the
 * table preShortenFlagsNames); "PreShorten_Time" at +0x3b4 (kind 0x4); "PreShorten_VelMinDeg" at
 * +0x3b8 (kind 0x4); "PreShorten_AddDist" at +0x3bc (kind 0x4); "PreShorten_DampingRatio" at +0x3c0
 * (kind 0x4); "PreShorten_Div" at +0x3c4 (kind 0x1); "PreShorten_SpringRodLength_Str" at +0x3cc
 * (kind 0x4); "PreShorten_SpringRodLength_Range" at +0x3d0 (kind 0x5);
 * "PreShorten_SpringRodLength_Fric" at +0x3d8 (kind 0x5); "CamBackAway_Dist" at +0x3e0 (kind 0x4);
 * "CamBackAway_ValidMin" at +0x3e4 (kind 0x4); "CamBackAway_RestoreMax" at +0x3e8 (kind 0x4);
 * "CamBackAway_RestoreTime" at +0x3ec (kind 0x4); "CamSurface_Flags" at +0x3f0 (kind 0x1, on the
 * table camSurfaceFlagsNames); "CamSurface_Size" at +0x3f4 (kind 0x4); "CamSurface_RestoreInterp"
 * at +0x3f8 (kind 0x4); "CamSurface_FeedbackInterp" at +0x3fc (kind 0x4);
 * "CamSurface_SpringCenterPos_Str" at +0x404 (kind 0x4); "CamSurface_SpringCenterPos_Range" at
 * +0x408 (kind 0x5); "CamSurface_SpringCenterPos_Fric" at +0x410 (kind 0x5); "Notice_Flags" at
 * +0x418 (kind 0x1, on the table noticeFlagsNames); "Notice_BrakeRatio" at +0x41c (kind 0x4);
 * "Notice_ParamName" at +0x420 (kind 0xa); "ObjSensor_Flags" at +0x424 (kind 0x1, on the table
 * objSensorFlagsNames); "NearCondor_Flags" at +0x430 (kind 0x1, on the table nearCondorFlagsNames);
 * "NearCondor_RodPosOfs" at +0x440 (kind 0x7); "NearCondor_MinDist" at +0x450 (kind 0x4);
 * "NearCondor_MaxDist" at +0x454 (kind 0x4); "NearCondor_GazeRatio" at +0x458 (kind 0x4);
 * "NearCondor_AddRodDist" at +0x45c (kind 0x4); "NearCondor_PitchDeg" at +0x460 (kind 0x4);
 * "NearCondor_AddRangePitchDeg" at +0x464 (kind 0x4); "NearCondor_AddRangeYawDeg" at +0x468 (kind
 * 0x4); "NearSoldier_Flags" at +0x470 (kind 0x1, on the table nearCondorFlagsNames);
 * "NearSoldier_RodPosOfs" at +0x480 (kind 0x7); "NearSoldier_MinDist" at +0x490 (kind 0x4);
 * "NearSoldier_MaxDist" at +0x494 (kind 0x4); "NearSoldier_GazeRatio" at +0x498 (kind 0x4);
 * "NearSoldier_AddRodDist" at +0x49c (kind 0x4); "NearSoldier_PitchDeg" at +0x4a0 (kind 0x4);
 * "NearSoldier_AddRangePitchDeg" at +0x4a4 (kind 0x4); "NearSoldier_AddRangeYawDeg" at +0x4a8 (kind
 * 0x4); "Wipe_Flags" at +0x4b0 (kind 0x1, on the table wipeFlagsNames); "Wipe_Condition" at +0x4b4
 * (kind 0x1, on the table wipeConditionNames); "Wipe_Cond_TargetDistance" at +0x4b8 (kind 0x5);
 * "Wipe_Cond_CamMoveDistance" at +0x4c0 (kind 0x5); "Wipe_Cond_CamMoveAngle" at +0x4c8 (kind 0x5);
 * "Wipe_Cond_HitDistance" at +0x4d0 (kind 0x4); "Wipe_Cond_AfterDistance" at +0x4d4 (kind 0x4);
 * "Wipe_Cond_SpaceRadius" at +0x4d8 (kind 0x4); "Wipe_Chk_PredictTime" at +0x4dc (kind 0x4);
 * "Wipe_Chk_WaitTime" at +0x4e0 (kind 0x4); "Wipe_Chk_DivideNum" at +0x4e4 (kind 0x1);
 * "Wipe_Eff_GradationWidth" at +0x4e8 (kind 0x4); "Wipe_Eff_EffectTime" at +0x4ec (kind 0x4);
 * "Wipe_Eff_BlackOutTime" at +0x4f0 (kind 0x4); "Wipe_Eff_OutVelRatio" at +0x4f4 (kind 0x4); then
 * the registry's entry (0x66db17) */
void FUN_00657410()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5811608) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb468 &gazeTargetTypeTable = gazeTargetTypeNames05811618();
        if (gazeTargetTypeTable.size() == 0) {
            gazeTargetTypeTable.add(Name("GazeVec"), 0);
            gazeTargetTypeTable.add(Name("Visible"), 1);
            gazeTargetTypeTable.add(Name("RodRoot"), 2);
            gazeTargetTypeTable.add(Name("Boy"), 3);
            gazeTargetTypeTable.add(Name("Trico"), 4);
            gazeTargetTypeTable.add(Name("Arico"), 5);
            gazeTargetTypeTable.add(Name("Condor"), 6);
            gazeTargetTypeTable.add(Name("Soldier"), 7);
            gazeTargetTypeTable.add(Name("Throw"), 8);
            gazeTargetTypeTable.add(Name("Item"), 9);
            gazeTargetTypeTable.add(Name("Object"), 10);
            gazeTargetTypeTable.add(Name("JumpGoal"), 11);
            gazeTargetTypeTable.add(Name("GameObject"), 12);
            gazeTargetTypeTable.add(Name("Path"), 13);
        }
        Object016c7498 &rodYawBasisTypeTable = rodYawBasisTypeNames058116a8();
        if (rodYawBasisTypeTable.size() == 0) {
            rodYawBasisTypeTable.add(Name("Free"), 0);
            rodYawBasisTypeTable.add(Name("Global"), 1);
            rodYawBasisTypeTable.add(Name("Local"), 2);
            rodYawBasisTypeTable.add(Name("Camera"), 3);
            rodYawBasisTypeTable.add(Name("Condor"), 4);
            rodYawBasisTypeTable.add(Name("Volume"), 5);
            rodYawBasisTypeTable.add(Name("MoveVec"), 6);
            rodYawBasisTypeTable.add(Name("Inside"), 7);
            rodYawBasisTypeTable.add(Name("Outside"), 8);
        }
        Object016c72e0 &rodRootOffsetApplyTypeTable = rodRootOffsetApplyTypeNames05811710();
        if (rodRootOffsetApplyTypeTable.size() == 0) {
            rodRootOffsetApplyTypeTable.add(Name("Add"), 0);
            rodRootOffsetApplyTypeTable.add(Name("OverWrite"), 1);
        }
        Object016c7020 &baseFlagsTable = baseFlagsNames05811740();
        if (baseFlagsTable.size() == 0) {
            baseFlagsTable.set(Name("ShakeCancel"), 0, 0, 0);
            baseFlagsTable.set(Name("ValidTime"), 1, 0, 0);
            baseFlagsTable.set(Name("PointingDisable"), 2, 0, 0);
            baseFlagsTable.set(Name("UnderWater"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &baseFlagsTable, Name("Base_Flags", false), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_FovDeg", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_ValidTime", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_ActivateTime", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_FadeTime", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_CharaNearClip", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_ParamInterpIn", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_ParamInterpOut", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_SpringBasePos_Str", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringBasePos_Range", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringBasePos_Fric", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_SpringBasePosXZ_Str", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringBasePosXZ_Range", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringBasePosXZ_Fric", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_SpringBasePosY_Str", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringBasePosY_Range", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringBasePosY_Fric", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("Base_SpringFov_Str", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringFov_Range", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x5, 0x0, Name("Base_SpringFov_Fric", false), noTypeName(), 0x9c);
        fields.push(field);
        Object016c7020 &rodFlagsTable = rodFlagsNames05811868();
        if (rodFlagsTable.size() == 0) {
            rodFlagsTable.set(Name("ResetLengthExtend"), 0, 0, 0);
            rodFlagsTable.set(Name("PitchBaseBySlope"), 1, 0, 0);
            rodFlagsTable.set(Name("PitchUpAgainstCam"), 2, 0, 0);
            rodFlagsTable.set(Name("YawHardnessFade"), 3, 0, 0);
            rodFlagsTable.set(Name("YawFadeByAngle"), 4, 0, 0);
            rodFlagsTable.set(Name("ApproachHead"), 5, 0, 0);
            rodFlagsTable.set(Name("IgnoreCondorHit"), 6, 0, 0);
            rodFlagsTable.set(Name("ShortenByPitch"), 7, 0, 0);
            rodFlagsTable.set(Name("ShortenByInvisible"), 8, 0, 0);
            rodFlagsTable.set(Name("ResetCancel"), 9, 0, 0);
            rodFlagsTable.set(Name("RootOfsByPitch"), 10, 0, 0);
            rodFlagsTable.set(Name("FovByPitch"), 11, 0, 0);
            rodFlagsTable.set(Name("RefShortenSpring"), 12, 0, 0);
        }
        field.setNamed(0x1, 0x0, &rodFlagsTable, Name("Rod_Flags", false), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthBase", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthMin", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthExtend", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthExtendPitchLimitDeg", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthRestoreTime", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthCrossExtend", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthCrossExtendRangeDeg", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_LengthByPitch", false), noTypeName(), 0xd0);
        fields.push(field);
        Object016c7020 &rodLengthExtValidFlagsTable = rodLengthExtValidFlagsNames05811990();
        if (rodLengthExtValidFlagsTable.size() == 0) {
            rodLengthExtValidFlagsTable.set(Name("Volume"), 0, 0, 0);
            rodLengthExtValidFlagsTable.set(Name("IgnoreAgainst"), 1, 0, 0);
            rodLengthExtValidFlagsTable.set(Name("Immediate"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &rodLengthExtValidFlagsTable,
                       Name("Rod_LengthExtValidFlags", false), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_PitchBaseDeg", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_PitchMinDeg", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_PitchMaxDeg", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_PitchHardness", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_ShortenPitchBaseDeg", false), noTypeName(), 0xe8);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rodYawBasisTypeTable, Name("Rod_YawBasisType", false), 0xec);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_YawBaseDeg", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_YawRangeDeg", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_YawAddGazeDeg", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_YawHardness", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0xa, 0x0, Name("Rod_YawTarget", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_InertiaInterp", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x7, 0x0, Name("Rod_RootOffset", false), noTypeName(), 0x110);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rodYawBasisTypeTable, Name("Rod_RootOffsetBasisType", false),
                       0x120);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rodRootOffsetApplyTypeTable,
                       Name("Rod_RootOffsetApplyType", false), 0x124);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_RootOffsetInterp", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x7, 0x0, Name("Rod_RootOfsByPitch", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_RootOfsByPitchBorderDeg", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_FovByPitchDeg", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_FovByPitchBorderDeg", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_SpringPosXZ_Str", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringPosXZ_Range", false), noTypeName(), 0x154);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringPosXZ_Fric", false), noTypeName(), 0x15c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_SpringPosY_Str", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringPosY_Range", false), noTypeName(), 0x16c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringPosY_Fric", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_SpringLength_Str", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringLength_Range", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringLength_Fric", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_SpringShorten_Str", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringShorten_Range", false), noTypeName(), 0x19c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringShorten_Fric", false), noTypeName(), 0x1a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_SpringPitch_Str", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringPitch_Range", false), noTypeName(), 0x1b4);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringPitch_Fric", false), noTypeName(), 0x1bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Rod_SpringYaw_Str", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringYaw_Range", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x5, 0x0, Name("Rod_SpringYaw_Fric", false), noTypeName(), 0x1d4);
        fields.push(field);
        Object016c7020 &tightFlagsTable = tightFlagsNames05811ab8();
        if (tightFlagsTable.size() == 0) {
            tightFlagsTable.set(Name("Valid"), 0, 0, 0);
            tightFlagsTable.set(Name("Pitch"), 1, 0, 0);
            tightFlagsTable.set(Name("Length"), 2, 0, 0);
            tightFlagsTable.set(Name("RotVel"), 3, 0, 0);
            tightFlagsTable.set(Name("MoveDir"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &tightFlagsTable, Name("Tight_Flags", false), 0x1e0);
        fields.push(field);
        field.set(0x5, 0x0, Name("Tight_PitchDeg", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x5, 0x0, Name("Tight_Length", false), noTypeName(), 0x1ec);
        fields.push(field);
        field.set(0x5, 0x0, Name("Tight_RotVelDeg", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x5, 0x0, Name("Tight_MoveDirDeg", false), noTypeName(), 0x1fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Tight_Interp", false), noTypeName(), 0x204);
        fields.push(field);
        Object016c7020 &gazeFlagsTable = gazeFlagsNames05811be0();
        if (gazeFlagsTable.size() == 0)
            gazeFlagsTable.set(Name("FixGazeOfs"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &gazeFlagsTable, Name("Gaze_Flags", false), 0x210);
        fields.push(field);
        field.setNamed(0x0, 0x0, &gazeTargetTypeTable, Name("Gaze_TargetType", false), 0x214);
        fields.push(field);
        field.set(0xa, 0x0, Name("Gaze_TargetName", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0x4, 0x0, Name("Gaze_PitchOfsLimitDeg", false), noTypeName(), 0x21c);
        fields.push(field);
        field.set(0x7, 0x0, Name("Gaze_Offset", false), noTypeName(), 0x220);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rodYawBasisTypeTable, Name("Gaze_OffsetBasisType", false), 0x230);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rodRootOffsetApplyTypeTable, Name("Gaze_OffsetApplyType", false),
                       0x234);
        fields.push(field);
        field.set(0x4, 0x0, Name("Gaze_SpringGazePos_Str", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Gaze_SpringGazePos_Range", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x5, 0x0, Name("Gaze_SpringGazePos_Fric", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("Gaze_SpringLookPitch_Str", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x5, 0x0, Name("Gaze_SpringLookPitch_Range", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x5, 0x0, Name("Gaze_SpringLookPitch_Fric", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("Gaze_SpringLookYaw_Str", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x5, 0x0, Name("Gaze_SpringLookYaw_Range", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x5, 0x0, Name("Gaze_SpringLookYaw_Fric", false), noTypeName(), 0x278);
        fields.push(field);
        Object016c7020 &keyFlagsTable = keyFlagsNames05811d08();
        if (keyFlagsTable.size() == 0) {
            keyFlagsTable.set(Name("VolumeCancel"), 0, 0, 0);
            keyFlagsTable.set(Name("ClearValidTimer"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &keyFlagsTable, Name("Key_Flags", false), 0x280);
        fields.push(field);
        field.set(0x4, 0x0, Name("Key_AngleVelocityDeg", false), noTypeName(), 0x284);
        fields.push(field);
        field.set(0x4, 0x0, Name("Key_AngleFadeRangeDeg", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x4, 0x0, Name("Key_PitchRatio", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Key_CancelWaitTime", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x4, 0x0, Name("Key_CancelRestoreTime", false), noTypeName(), 0x294);
        fields.push(field);
        field.set(0x4, 0x0, Name("Key_InputDeniedTime", false), noTypeName(), 0x298);
        fields.push(field);
        Object016c7498 &targetTargetTypeTable = targetTargetTypeNames05811e30();
        if (targetTargetTypeTable.size() == 0) {
            targetTargetTypeTable.add(Name("Default"), 0);
            targetTargetTypeTable.add(Name("Trico"), 1);
            targetTargetTypeTable.add(Name("Arico"), 2);
            targetTargetTypeTable.add(Name("Specify"), 3);
            targetTargetTypeTable.add(Name("GameObject"), 4);
            targetTargetTypeTable.add(Name("Path"), 5);
            targetTargetTypeTable.add(Name("TrackingPoint"), 6);
            targetTargetTypeTable.add(Name("TricoMidline"), 7);
            targetTargetTypeTable.add(Name("OwnerEntity"), 8);
        }
        field.set(0xa, 0x0, Name("Target_TargetName", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.setNamed(0x0, 0x0, &targetTargetTypeTable, Name("Target_TargetType", false), 0x2a4);
        fields.push(field);
        field.set(0xa, 0x0, Name("Target_JointName", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x7, 0x0, Name("Target_Offset", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Target_HeadOfsY", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Target_QuatInterp", false), noTypeName(), 0x2c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Target_MoveQuatInterp", false), noTypeName(), 0x2c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Target_SwitchInterp", false), noTypeName(), 0x2cc);
        fields.push(field);
        Object016c7020 &moveVecFlagsTable = moveVecFlagsNames05811e98();
        if (moveVecFlagsTable.size() == 0)
            moveVecFlagsTable.set(Name("BaseFallOff"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &moveVecFlagsTable, Name("MoveVec_Flags", false), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_BaseInterp", false), noTypeName(), 0x2d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_GazeScaleXZ", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_GazeScaleY", false), noTypeName(), 0x2dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_GazeMaxDistXZ", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_GazeMinDistXZ", false), noTypeName(), 0x2e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_GazeMaxDistY", false), noTypeName(), 0x2e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("MoveVec_GazeMinDistY", false), noTypeName(), 0x2ec);
        fields.push(field);
        Object016c7020 &autoAvoidFlagsTable = autoAvoidFlagsNames05811fc0();
        if (autoAvoidFlagsTable.size() == 0) {
            autoAvoidFlagsTable.set(Name("Valid"), 0, 0, 0);
            autoAvoidFlagsTable.set(Name("ChkTerrain"), 1, 0, 0);
            autoAvoidFlagsTable.set(Name("ChkCondor"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &autoAvoidFlagsTable, Name("AutoAvoid_Flags", false), 0x2f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Terrain_WaitTime", false), noTypeName(), 0x2f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Terrain_PitchVelDeg", false), noTypeName(), 0x2f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Terrain_YawVelDeg", false), noTypeName(), 0x2fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Terrain_AccInterp", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Terrain_OutRatio", false), noTypeName(), 0x304);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Condor_WaitTime", false), noTypeName(), 0x308);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Condor_PitchVelDeg", false), noTypeName(), 0x30c);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Condor_YawVelDeg", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Condor_AccInterp", false), noTypeName(), 0x314);
        fields.push(field);
        field.set(0x4, 0x0, Name("AutoAvoid_Condor_OutRatio", false), noTypeName(), 0x318);
        fields.push(field);
        Object016c7020 &objAvoidFlagsTable = objAvoidFlagsNames058120e8();
        if (objAvoidFlagsTable.size() == 0) {
            objAvoidFlagsTable.set(Name("Valid"), 0, 0, 0);
            objAvoidFlagsTable.set(Name("IncludePlayer"), 1, 0, 0);
            objAvoidFlagsTable.set(Name("IncludeCamera"), 2, 0, 0);
            objAvoidFlagsTable.set(Name("GazeTarget"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &objAvoidFlagsTable, Name("ObjAvoid_Flags", false), 0x31c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ObjAvoid_Radius", false), noTypeName(), 0x320);
        fields.push(field);
        field.set(0x4, 0x0, Name("ObjAvoid_SpringCenterPos_Str", false), noTypeName(), 0x328);
        fields.push(field);
        field.set(0x5, 0x0, Name("ObjAvoid_SpringCenterPos_Range", false), noTypeName(), 0x32c);
        fields.push(field);
        field.set(0x5, 0x0, Name("ObjAvoid_SpringCenterPos_Fric", false), noTypeName(), 0x334);
        fields.push(field);
        field.set(0x4, 0x0, Name("ObjAvoid_SpringRodYaw_Str", false), noTypeName(), 0x340);
        fields.push(field);
        field.set(0x5, 0x0, Name("ObjAvoid_SpringRodYaw_Range", false), noTypeName(), 0x344);
        fields.push(field);
        field.set(0x5, 0x0, Name("ObjAvoid_SpringRodYaw_Fric", false), noTypeName(), 0x34c);
        fields.push(field);
        Object016c7020 &preAvoidFlagsTable = preAvoidFlagsNames05812210();
        if (preAvoidFlagsTable.size() == 0)
            preAvoidFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &preAvoidFlagsTable, Name("PreAvoid_Flags", false), 0x354);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreAvoid_Dist", false), noTypeName(), 0x358);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreAvoid_Space", false), noTypeName(), 0x35c);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreAvoid_AddPitch", false), noTypeName(), 0x360);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreAvoid_SpringPitch_Str", false), noTypeName(), 0x368);
        fields.push(field);
        field.set(0x5, 0x0, Name("PreAvoid_SpringPitch_Range", false), noTypeName(), 0x36c);
        fields.push(field);
        field.set(0x5, 0x0, Name("PreAvoid_SpringPitch_Fric", false), noTypeName(), 0x374);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreAvoid_SpringYaw_Str", false), noTypeName(), 0x380);
        fields.push(field);
        field.set(0x5, 0x0, Name("PreAvoid_SpringYaw_Range", false), noTypeName(), 0x384);
        fields.push(field);
        field.set(0x5, 0x0, Name("PreAvoid_SpringYaw_Fric", false), noTypeName(), 0x38c);
        fields.push(field);
        Object016c7020 &narrowAvoidFlagsTable = narrowAvoidFlagsNames05812338();
        if (narrowAvoidFlagsTable.size() == 0)
            narrowAvoidFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &narrowAvoidFlagsTable, Name("NarrowAvoid_Flags", false), 0x394);
        fields.push(field);
        field.set(0x4, 0x0, Name("NarrowAvoid_StartRodLen", false), noTypeName(), 0x398);
        fields.push(field);
        field.set(0x4, 0x0, Name("NarrowAvoid_EndRodLen", false), noTypeName(), 0x39c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NarrowAvoid_WaitTime", false), noTypeName(), 0x3a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("NarrowAvoid_PitchVelDeg", false), noTypeName(), 0x3a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("NarrowAvoid_YawVelDeg", false), noTypeName(), 0x3a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("NarrowAvoid_AccInterp", false), noTypeName(), 0x3ac);
        fields.push(field);
        Object016c7020 &preShortenFlagsTable = preShortenFlagsNames05812460();
        if (preShortenFlagsTable.size() == 0)
            preShortenFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &preShortenFlagsTable, Name("PreShorten_Flags", false), 0x3b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreShorten_Time", false), noTypeName(), 0x3b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreShorten_VelMinDeg", false), noTypeName(), 0x3b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreShorten_AddDist", false), noTypeName(), 0x3bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreShorten_DampingRatio", false), noTypeName(), 0x3c0);
        fields.push(field);
        field.set(0x1, 0x0, Name("PreShorten_Div", false), noTypeName(), 0x3c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("PreShorten_SpringRodLength_Str", false), noTypeName(), 0x3cc);
        fields.push(field);
        field.set(0x5, 0x0, Name("PreShorten_SpringRodLength_Range", false), noTypeName(), 0x3d0);
        fields.push(field);
        field.set(0x5, 0x0, Name("PreShorten_SpringRodLength_Fric", false), noTypeName(), 0x3d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamBackAway_Dist", false), noTypeName(), 0x3e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamBackAway_ValidMin", false), noTypeName(), 0x3e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamBackAway_RestoreMax", false), noTypeName(), 0x3e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamBackAway_RestoreTime", false), noTypeName(), 0x3ec);
        fields.push(field);
        Object016c7020 &camSurfaceFlagsTable = camSurfaceFlagsNames05812588();
        if (camSurfaceFlagsTable.size() == 0)
            camSurfaceFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &camSurfaceFlagsTable, Name("CamSurface_Flags", false), 0x3f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamSurface_Size", false), noTypeName(), 0x3f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamSurface_RestoreInterp", false), noTypeName(), 0x3f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamSurface_FeedbackInterp", false), noTypeName(), 0x3fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("CamSurface_SpringCenterPos_Str", false), noTypeName(), 0x404);
        fields.push(field);
        field.set(0x5, 0x0, Name("CamSurface_SpringCenterPos_Range", false), noTypeName(), 0x408);
        fields.push(field);
        field.set(0x5, 0x0, Name("CamSurface_SpringCenterPos_Fric", false), noTypeName(), 0x410);
        fields.push(field);
        Object016c7020 &noticeFlagsTable = noticeFlagsNames058126b0();
        if (noticeFlagsTable.size() == 0)
            noticeFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &noticeFlagsTable, Name("Notice_Flags", false), 0x418);
        fields.push(field);
        field.set(0x4, 0x0, Name("Notice_BrakeRatio", false), noTypeName(), 0x41c);
        fields.push(field);
        field.set(0xa, 0x0, Name("Notice_ParamName", false), noTypeName(), 0x420);
        fields.push(field);
        Object016c7020 &objSensorFlagsTable = objSensorFlagsNames058127d8();
        if (objSensorFlagsTable.size() == 0)
            objSensorFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &objSensorFlagsTable, Name("ObjSensor_Flags", false), 0x424);
        fields.push(field);
        Object016c7020 &nearCondorFlagsTable = nearCondorFlagsNames05812900();
        if (nearCondorFlagsTable.size() == 0)
            nearCondorFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &nearCondorFlagsTable, Name("NearCondor_Flags", false), 0x430);
        fields.push(field);
        field.set(0x7, 0x0, Name("NearCondor_RodPosOfs", false), noTypeName(), 0x440);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_MinDist", false), noTypeName(), 0x450);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_MaxDist", false), noTypeName(), 0x454);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_GazeRatio", false), noTypeName(), 0x458);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_AddRodDist", false), noTypeName(), 0x45c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_PitchDeg", false), noTypeName(), 0x460);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_AddRangePitchDeg", false), noTypeName(), 0x464);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearCondor_AddRangeYawDeg", false), noTypeName(), 0x468);
        fields.push(field);
        field.setNamed(0x1, 0x0, &nearCondorFlagsTable, Name("NearSoldier_Flags", false), 0x470);
        fields.push(field);
        field.set(0x7, 0x0, Name("NearSoldier_RodPosOfs", false), noTypeName(), 0x480);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_MinDist", false), noTypeName(), 0x490);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_MaxDist", false), noTypeName(), 0x494);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_GazeRatio", false), noTypeName(), 0x498);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_AddRodDist", false), noTypeName(), 0x49c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_PitchDeg", false), noTypeName(), 0x4a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_AddRangePitchDeg", false), noTypeName(), 0x4a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearSoldier_AddRangeYawDeg", false), noTypeName(), 0x4a8);
        fields.push(field);
        Object016c7020 &wipeFlagsTable = wipeFlagsNames05812a28();
        if (wipeFlagsTable.size() == 0)
            wipeFlagsTable.set(Name("Valid"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &wipeFlagsTable, Name("Wipe_Flags", false), 0x4b0);
        fields.push(field);
        Object016c7020 &wipeConditionTable = wipeConditionNames05812b50();
        if (wipeConditionTable.size() == 0) {
            wipeConditionTable.set(Name("InvisibleTarget"), 0, 0, 0);
            wipeConditionTable.set(Name("CamMoveDist"), 1, 0, 0);
            wipeConditionTable.set(Name("CamMoveAngle"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &wipeConditionTable, Name("Wipe_Condition", false), 0x4b4);
        fields.push(field);
        field.set(0x5, 0x0, Name("Wipe_Cond_TargetDistance", false), noTypeName(), 0x4b8);
        fields.push(field);
        field.set(0x5, 0x0, Name("Wipe_Cond_CamMoveDistance", false), noTypeName(), 0x4c0);
        fields.push(field);
        field.set(0x5, 0x0, Name("Wipe_Cond_CamMoveAngle", false), noTypeName(), 0x4c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Cond_HitDistance", false), noTypeName(), 0x4d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Cond_AfterDistance", false), noTypeName(), 0x4d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Cond_SpaceRadius", false), noTypeName(), 0x4d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Chk_PredictTime", false), noTypeName(), 0x4dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Chk_WaitTime", false), noTypeName(), 0x4e0);
        fields.push(field);
        field.set(0x1, 0x0, Name("Wipe_Chk_DivideNum", false), noTypeName(), 0x4e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Eff_GradationWidth", false), noTypeName(), 0x4e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Eff_EffectTime", false), noTypeName(), 0x4ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Eff_BlackOutTime", false), noTypeName(), 0x4f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Wipe_Eff_OutVelRatio", false), noTypeName(), 0x4f4);
        fields.push(field);
        fields.lock.unlock();
        D_5811608 = FUN_00cbb0e0(D_5945a38, gameCameraParamName(), D_5949950[0].index, 0x500,
                                 &fields, 0x100, FUN_006572b0, FUN_00657400, 0, 0);
    }
    D_16dc090 = saved;
}
