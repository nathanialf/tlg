/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object016cac70.h"
#include "tlg_game_object016cb0c0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00537c70.cpp, leaf_00537dc0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00537c70(void *, const Name &name);
void FUN_00537dc0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorPaVariableExt */
extern Type00503fb0 *D_57db6d8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cc6e8 (guard 0x57cc6e0), 0x57dbc48 (guard 0x57dbc40), 0x57dbe10 (guard 0x57dbe08), 0x57dbe20 (guard 0x57dbe18), 0x57dbf28 (guard 0x57dbf20), 0x57dbf38 (guard 0x57dbf30)), each registered with Name's destructor 0x1331800 */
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

inline const Name &pACondorFreemoveParamName() /* derived name */
{
    static Name D_57dbc48("PACondorFreemoveParam", false);
    return D_57dbc48;
}

inline const Name &pACondorNeckSupportName() /* derived name */
{
    static Name D_57dbe10("PACondorNeckSupport", false);
    return D_57dbe10;
}

inline const Name &pACondorWrinkleMapCtrlName() /* derived name */
{
    static Name D_57dbe20("PACondorWrinkleMapCtrl", false);
    return D_57dbe20;
}

inline const Name &condorPaVariableExtName() /* derived name */
{
    static Name D_57dbf28("CondorPaVariableExt", false);
    return D_57dbf28;
}

inline const Name &paVariableExtName() /* derived name */
{
    static Name D_57dbf38("PaVariableExt", false);
    return D_57dbf38;
}

/* derived names: the named values of "charaType", "bodyInclinationFlag", "turnType", "jumpType", "actTargetType", "gazeTargetType", "holdingTargetType", "tailFittingState", "tailPulseState", "tailPulseMode", "tailSupportState": guarded static tables (0x57dbc00, guard 0x57dbbf8, vtable 0x16c74e0; 0x57dbc58, guard 0x57dbc50, vtable 0x16c73a8; 0x57dbc98, guard 0x57dbc90, vtable 0x16c73f0; 0x57dbcd0, guard 0x57dbcc8, vtable 0x16cac70; 0x57dbd40, guard 0x57dbd38, vtable 0x16c74e0; 0x57dbd88, guard 0x57dbd80, vtable 0x16cb0c0; 0x57dbde0, guard 0x57dbdd8, vtable 0x16c72e0; 0x57dbe30, guard 0x57dbe28, vtable 0x16c74e0; 0x57dbe78, guard 0x57dbe70, vtable 0x16c73f0; 0x57dbeb0, guard 0x57dbea8, vtable 0x16c72e0; 0x57dbee0, guard 0x57dbed8, vtable 0x16c74e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c74e0 &charaTypeNames057dbc00() /* derived name */
{
    static Object016c74e0 D_57dbc00;
    return D_57dbc00;
}

inline Object016c73a8 &bodyInclinationFlagNames057dbc58() /* derived name */
{
    static Object016c73a8 D_57dbc58;
    return D_57dbc58;
}

inline Object016c73f0 &turnTypeNames057dbc98() /* derived name */
{
    static Object016c73f0 D_57dbc98;
    return D_57dbc98;
}

inline Object016cac70 &jumpTypeNames057dbcd0() /* derived name */
{
    static Object016cac70 D_57dbcd0;
    return D_57dbcd0;
}

inline Object016c74e0 &actTargetTypeNames057dbd40() /* derived name */
{
    static Object016c74e0 D_57dbd40;
    return D_57dbd40;
}

inline Object016cb0c0 &gazeTargetTypeNames057dbd88() /* derived name */
{
    static Object016cb0c0 D_57dbd88;
    return D_57dbd88;
}

inline Object016c72e0 &holdingTargetTypeNames057dbde0() /* derived name */
{
    static Object016c72e0 D_57dbde0;
    return D_57dbde0;
}

inline Object016c74e0 &tailFittingStateNames057dbe30() /* derived name */
{
    static Object016c74e0 D_57dbe30;
    return D_57dbe30;
}

inline Object016c73f0 &tailPulseStateNames057dbe78() /* derived name */
{
    static Object016c73f0 D_57dbe78;
    return D_57dbe78;
}

inline Object016c72e0 &tailPulseModeNames057dbeb0() /* derived name */
{
    static Object016c72e0 D_57dbeb0;
    return D_57dbeb0;
}

inline Object016c74e0 &tailSupportStateNames057dbee0() /* derived name */
{
    static Object016c74e0 D_57dbee0;
    return D_57dbee0;
}

/* derived names: the registration of the class "CondorPaVariableExt" under "PaVariableExt" (0x5f0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "CharaType" at +0x1e8 (kind 0x0, on the table charaTypeNames); "exist_ai" at +0x1ec (kind 0x0);
 * "install_head_armor" at +0x1f0 (kind 0x0); "install_body_armor" at +0x1f4 (kind 0x0);
 * "IsAttachCollar" at +0x1f8 (kind 0x0); "IsPartsChanged" at +0x1fc (kind 0x0);
 * "WingPartialChannelId" at +0x200 (kind 0x0); "TailEndJointName" at +0x204 (kind 0xa);
 * "TailEndRagdollName" at +0x208 (kind 0xa); "IsApproachEnd" at +0x20c (kind 0x0);
 * "RequestBaseStateSpeedFlag" at +0x210 (kind 0x0); "RequestBaseStateSpeed" at +0x214 (kind 0x4);
 * "BaseStateSpeed" at +0x218 (kind 0x4); "BreathStateSpeed" at +0x21c (kind 0x4);
 * "TailAuxStateSpeed" at +0x220 (kind 0x4); "SlideBlendRatio" at +0x224 (kind 0x4);
 * "PAPoseProcRatio" at +0x228 (kind 0x4); "PAPoseProcInverseRatio" at +0x22c (kind 0x4);
 * "RequestNSAnimSpeedFlag" at +0x230 (kind 0x0); "RequestNSAnimSpeed" at +0x234 (kind 0x4);
 * "DP_default" at +0x238 (kind 0xc); "DP_slide" at +0x240 (kind 0xc); "DP_turn" at +0x248 (kind
 * 0xc); "DP_fmv_foot_front" at +0x250 (kind 0xc); "DP_fmv_foot_hind" at +0x258 (kind 0xc);
 * "DP_manual_progression_flag" at +0x260 (kind 0x0); "DP_update_flag" at +0x264 (kind 0x0);
 * "_fmv_tgt_angle" at +0x268 (kind 0x4); "FreemoveParams" at +0x270 (kind 0xc, flags 0x10000);
 * "freemove_mot_kill_ratio" at +0x288 (kind 0x4); "walk_stop_short_switch" at +0x28c (kind 0x0);
 * "walk_stop_short_switch_set_flag" at +0x290 (kind 0x0); "MotionBendFlag" at +0x294 (kind 0x0);
 * "BodyInclinationFlag" at +0x298 (kind 0x0, on the table bodyInclinationFlagNames);
 * "FootstepNavmeshDynamicControl" at +0x29c (kind 0x0); "FootstepNavmeshAabbMin" at +0x2a0 (kind
 * 0x7); "FootstepNavmeshAabbMax" at +0x2b0 (kind 0x7); "postureSetFoot__outPos" at +0x2c0 (kind
 * 0x7, flags 0x10000); "FootPinCount" at +0x2d8 (kind 0x0); "ForceStopMotionTunnelId" at +0x2dc
 * (kind 0x0); "FootContact_pin" at +0x2e0 (kind 0x0, flags 0x10000); "FootContact_flag" at +0x2f8
 * (kind 0x0, flags 0x10000); "FootContact_pos" at +0x310 (kind 0x7, flags 0x10000);
 * "FootContact_velo" at +0x328 (kind 0x7, flags 0x10000); "FootContact_speed" at +0x340 (kind 0x4,
 * flags 0x10000); "FootContact_average_speed" at +0x358 (kind 0x4, flags 0x10000);
 * "FootContact_target" at +0x370 (kind 0xa, flags 0x10000); "FootContact_eff_pos_is_valid" at
 * +0x388 (kind 0x0); "FootContact_eff_pos" at +0x390 (kind 0x7, flags 0x10000); "FootEffect_speed"
 * at +0x3a8 (kind 0x4, flags 0x10000); "FootStepAvoidRagdollPlayer" at +0x3c0 (kind 0x0);
 * "FootStepAvoidPlayerSlow" at +0x3c4 (kind 0x0); "TurnType" at +0x3c8 (kind 0x0, on the table
 * turnTypeNames); "_JumpType" at +0x3cc (kind 0x0, on the table jumpTypeNames); "_JumpHeight" at
 * +0x3d0 (kind 0x4); "_JumpDistance" at +0x3d4 (kind 0x4); "_JumpBlendReqChannelId" at +0x3d8 (kind
 * 0x0); "_JumpBlendExecChannelId" at +0x3dc (kind 0x0); "_JumpBlendAreaId" at +0x3e0 (kind 0x0);
 * "_JumpBlendRatioA" at +0x3e4 (kind 0x4); "_JumpBlendRatioB" at +0x3e8 (kind 0x4); "_PaAxis_p" at
 * +0x3f0 (kind 0x7); "_PaAxis_q" at +0x400 (kind 0x7, flags 0x20); "PlayerParentAttr" at +0x410
 * (kind 0x0); "ActTarget_Name" at +0x414 (kind 0xa); "ActTarget_Type" at +0x418 (kind 0x0, on the
 * table actTargetTypeNames); "ActTargetAreaInfo_Name" at +0x41c (kind 0xa); "ThrownObject_Name" at
 * +0x420 (kind 0xa); "FloorHeightObject_Name" at +0x424 (kind 0xa); "HomingHead_IsActive" at +0x428
 * (kind 0x0); "HomingHead_TargetPos" at +0x430 (kind 0x7); "HomingHead_TargetIsNear" at +0x440
 * (kind 0x0); "HomingHead_TargetIsFar" at +0x444 (kind 0x0); "HomingForeFoot_RequestCancel" at
 * +0x448 (kind 0x0); "HomingForeFootLf_IsActive" at +0x44c (kind 0x0); "HomingForeFootLf_TargetPos"
 * at +0x450 (kind 0x7); "HomingForeFootRt_IsActive" at +0x460 (kind 0x0);
 * "HomingForeFootRt_TargetPos" at +0x470 (kind 0x7); "HomingForeFootLf_isTouch" at +0x480 (kind
 * 0x0); "HomingForeFootRt_isTouch" at +0x484 (kind 0x0); "GazeTarget_Name" at +0x488 (kind 0xa);
 * "GazeLastTarget_Name" at +0x48c (kind 0xa); "GazeTarget_Type" at +0x490 (kind 0x0, on the table
 * gazeTargetTypeNames); "GazeTarget_Level" at +0x494 (kind 0x4); "GazeTarget_Switch" at +0x498
 * (kind 0x0); "GazeTarget_Parent" at +0x49c (kind 0x0); "GazeWait" at +0x4a0 (kind 0x0);
 * "GazeForceSwitchRequest" at +0x4a4 (kind 0x0); "GazeIsRoughComplete" at +0x4a8 (kind 0x0);
 * "GazeIsComplete" at +0x4ac (kind 0x0); "GazeNeckSide" at +0x4b0 (kind 0x0); "HoldingTarget_Name"
 * at +0x4b4 (kind 0xa); "HoldingTarget_Type" at +0x4b8 (kind 0x0, on the table
 * holdingTargetTypeNames); "AssistTarget_Names" at +0x4c0 (kind 0xa, flags 0x10000); "NeckSupport"
 * at +0x4d8 (kind 0xc); "WrinkleMapCtrl" at +0x4e0 (kind 0xc); "EyeGaze_active" at +0x4e8 (kind
 * 0x0); "EyeGazeTarget_Name" at +0x4ec (kind 0xa); "EyeGaze_isComplete" at +0x4f0 (kind 0x0);
 * "EyePuple_ExciteRate" at +0x4f4 (kind 0x4); "Listen_active" at +0x4f8 (kind 0x0);
 * "EarGazeTarget_Name" at +0x4fc (kind 0xa); "Listen_intensity" at +0x500 (kind 0x4);
 * "Signal_isAvoiding" at +0x504 (kind 0x0); "TailFitting_State" at +0x508 (kind 0x0, on the table
 * tailFittingStateNames); "TailFitting_IsOutOfView" at +0x50c (kind 0x0); "TailPulse_State" at
 * +0x510 (kind 0x0, on the table tailPulseStateNames); "TailPulse_Mode" at +0x514 (kind 0x0, on the
 * table tailPulseModeNames); "TailPulse_TgtPos" at +0x520 (kind 0x7); "TailPulse_FixPos" at +0x530
 * (kind 0x7); "TailPulse_IsAimComplete" at +0x540 (kind 0x0); "TailPulse_AimCompleteRatio" at
 * +0x544 (kind 0x4); "TailPulse_CurTipPos" at +0x550 (kind 0x7); "TailPulse_CurTipRot" at +0x560
 * (kind 0x7, flags 0x20); "TailSupport_IsExecReq" at +0x570 (kind 0x0); "TailSupport_State" at
 * +0x574 (kind 0x0, on the table tailSupportStateNames); "TailSupport_PaActive" at +0x578 (kind
 * 0x0); "TailSupport_EncounterRestTime" at +0x57c (kind 0x4); "TailSupport_IsFailed" at +0x580
 * (kind 0x0); "FurAnim" at +0x588 (kind 0x4, flags 0x10000); "WingFurScaleLeft" at +0x5a0 (kind
 * 0x4); "WingFurScaleRight" at +0x5a4 (kind 0x4); "BaseHasFacialAnim" at +0x5a8 (kind 0x0);
 * "EyelidLf_shutRate" at +0x5ac (kind 0x4); "EyelidRt_shutRate" at +0x5b0 (kind 0x4);
 * "PupilLf_URate" at +0x5b4 (kind 0x4); "PupilLf_VRate" at +0x5b8 (kind 0x4); "PupilRt_URate" at
 * +0x5bc (kind 0x4); "PupilRt_VRate" at +0x5c0 (kind 0x4); "EarLf_IsUpdateByPhysics" at +0x5c4
 * (kind 0x0); "EarRt_IsUpdateByPhysics" at +0x5c8 (kind 0x0); "EarLf_UpdateRatioByPhysics" at
 * +0x5cc (kind 0x4); "EarRt_UpdateRatioByPhysics" at +0x5d0 (kind 0x4); "simple_slide_rot_cur" at
 * +0x5d4 (kind 0x4); "simple_slide_rot_tgt_ofs" at +0x5d8 (kind 0x4); "debug_force_reset" at +0x5dc
 * (kind 0x0); "debug_disable_foot_step_prediction" at +0x5e0 (kind 0x0); "debug_disp_pin" at +0x5e4
 * (kind 0x0); "debug_dummy_perf" at +0x5e8 (kind 0x1); then the registry's entry (0x546e6a) */
void FUN_00537dd0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57db6d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c74e0 &charaTypeTable = charaTypeNames057dbc00();
        if (charaTypeTable.size() == 0) {
            charaTypeTable.add(Name("Trico"), 0);
            charaTypeTable.add(Name("Arico"), 1);
            charaTypeTable.add(Name("EnemyCondor"), 2);
            charaTypeTable.add(Name("DemoCondor"), 3);
            charaTypeTable.add(Name("EnemyCondorLightWeight"), 4);
        }
        field.setNamed(0x0, 0x0, &charaTypeTable, Name("CharaType", false), 0x1e8);
        fields.push(field);
        field.set(0x0, 0x0, Name("exist_ai", false), noTypeName(), 0x1ec);
        fields.push(field);
        field.set(0x0, 0x0, Name("install_head_armor", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("install_body_armor", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsAttachCollar", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsPartsChanged", false), noTypeName(), 0x1fc);
        fields.push(field);
        field.set(0x0, 0x0, Name("WingPartialChannelId", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0xa, 0x0, Name("TailEndJointName", false), noTypeName(), 0x204);
        fields.push(field);
        field.set(0xa, 0x0, Name("TailEndRagdollName", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x0, 0x0, Name("IsApproachEnd", false), noTypeName(), 0x20c);
        fields.push(field);
        field.set(0x0, 0x0, Name("RequestBaseStateSpeedFlag", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x4, 0x0, Name("RequestBaseStateSpeed", false), noTypeName(), 0x214);
        fields.push(field);
        field.set(0x4, 0x0, Name("BaseStateSpeed", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0x4, 0x0, Name("BreathStateSpeed", false), noTypeName(), 0x21c);
        fields.push(field);
        field.set(0x4, 0x0, Name("TailAuxStateSpeed", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x4, 0x0, Name("SlideBlendRatio", false), noTypeName(), 0x224);
        fields.push(field);
        field.set(0x4, 0x0, Name("PAPoseProcRatio", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0x4, 0x0, Name("PAPoseProcInverseRatio", false), noTypeName(), 0x22c);
        fields.push(field);
        field.set(0x0, 0x0, Name("RequestNSAnimSpeedFlag", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x4, 0x0, Name("RequestNSAnimSpeed", false), noTypeName(), 0x234);
        fields.push(field);
        field.set(0xc, 0x0, Name("DP_default", false), detailPathName(), 0x238);
        fields.push(field);
        field.set(0xc, 0x0, Name("DP_slide", false), detailPathName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x0, Name("DP_turn", false), detailPathName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x0, Name("DP_fmv_foot_front", false), detailPathName(), 0x250);
        fields.push(field);
        field.set(0xc, 0x0, Name("DP_fmv_foot_hind", false), detailPathName(), 0x258);
        fields.push(field);
        field.set(0x0, 0x0, Name("DP_manual_progression_flag", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x0, 0x0, Name("DP_update_flag", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x4, 0x0, Name("_fmv_tgt_angle", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0xc, 0x10000, Name("FreemoveParams", false), pACondorFreemoveParamName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("freemove_mot_kill_ratio", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x0, 0x0, Name("walk_stop_short_switch", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0x0, 0x0, Name("walk_stop_short_switch_set_flag", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x0, 0x0, Name("MotionBendFlag", false), noTypeName(), 0x294);
        fields.push(field);
        Object016c73a8 &bodyInclinationFlagTable = bodyInclinationFlagNames057dbc58();
        if (bodyInclinationFlagTable.size() == 0) {
            bodyInclinationFlagTable.add(Name("Unmanaged"), 0);
            bodyInclinationFlagTable.add(Name("Flat"), 1);
            bodyInclinationFlagTable.add(Name("Up"), 2);
            bodyInclinationFlagTable.add(Name("Down"), 3);
        }
        field.setNamed(0x0, 0x0, &bodyInclinationFlagTable, Name("BodyInclinationFlag", false),
                       0x298);
        fields.push(field);
        field.set(0x0, 0x0, Name("FootstepNavmeshDynamicControl", false), noTypeName(), 0x29c);
        fields.push(field);
        field.set(0x7, 0x0, Name("FootstepNavmeshAabbMin", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("FootstepNavmeshAabbMax", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x7, 0x10000, Name("postureSetFoot__outPos", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("FootPinCount", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("ForceStopMotionTunnelId", false), noTypeName(), 0x2dc);
        fields.push(field);
        field.set(0x0, 0x10000, Name("FootContact_pin", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x0, 0x10000, Name("FootContact_flag", false), noTypeName(), 0x2f8);
        fields.push(field);
        field.set(0x7, 0x10000, Name("FootContact_pos", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x7, 0x10000, Name("FootContact_velo", false), noTypeName(), 0x328);
        fields.push(field);
        field.set(0x4, 0x10000, Name("FootContact_speed", false), noTypeName(), 0x340);
        fields.push(field);
        field.set(0x4, 0x10000, Name("FootContact_average_speed", false), noTypeName(), 0x358);
        fields.push(field);
        field.set(0xa, 0x10000, Name("FootContact_target", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x0, 0x0, Name("FootContact_eff_pos_is_valid", false), noTypeName(), 0x388);
        fields.push(field);
        field.set(0x7, 0x10000, Name("FootContact_eff_pos", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0x4, 0x10000, Name("FootEffect_speed", false), noTypeName(), 0x3a8);
        fields.push(field);
        field.set(0x0, 0x0, Name("FootStepAvoidRagdollPlayer", false), noTypeName(), 0x3c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("FootStepAvoidPlayerSlow", false), noTypeName(), 0x3c4);
        fields.push(field);
        Object016c73f0 &turnTypeTable = turnTypeNames057dbc98();
        if (turnTypeTable.size() == 0) {
            turnTypeTable.add(Name("None"), 0);
            turnTypeTable.add(Name("Left"), 1);
            turnTypeTable.add(Name("Right"), 2);
        }
        field.setNamed(0x0, 0x0, &turnTypeTable, Name("TurnType", false), 0x3c8);
        fields.push(field);
        Object016cac70 &jumpTypeTable = jumpTypeNames057dbcd0();
        if (jumpTypeTable.size() == 0) {
            jumpTypeTable.add(Name("Jump_StoS"), 0);
            jumpTypeTable.add(Name("Jump_StoC"), 1);
            jumpTypeTable.add(Name("Jump_CtoS"), 2);
            jumpTypeTable.add(Name("Jump_CtoC"), 3);
            jumpTypeTable.add(Name("Step_StoS"), 4);
            jumpTypeTable.add(Name("Step_StoC"), 5);
            jumpTypeTable.add(Name("Step_CtoS"), 6);
            jumpTypeTable.add(Name("Step_CtoC"), 7);
            jumpTypeTable.add(Name("Jump_StoClimb"), 8);
            jumpTypeTable.add(Name("Jump_CtoClimb"), 9);
        }
        field.setNamed(0x0, 0x0, &jumpTypeTable, Name("_JumpType", false), 0x3cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_JumpHeight", false), noTypeName(), 0x3d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_JumpDistance", false), noTypeName(), 0x3d4);
        fields.push(field);
        field.set(0x0, 0x0, Name("_JumpBlendReqChannelId", false), noTypeName(), 0x3d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("_JumpBlendExecChannelId", false), noTypeName(), 0x3dc);
        fields.push(field);
        field.set(0x0, 0x0, Name("_JumpBlendAreaId", false), noTypeName(), 0x3e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_JumpBlendRatioA", false), noTypeName(), 0x3e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_JumpBlendRatioB", false), noTypeName(), 0x3e8);
        fields.push(field);
        field.set(0x7, 0x0, Name("_PaAxis_p", false), noTypeName(), 0x3f0);
        fields.push(field);
        field.set(0x7, 0x20, Name("_PaAxis_q", false), noTypeName(), 0x400);
        fields.push(field);
        field.set(0x0, 0x0, Name("PlayerParentAttr", false), noTypeName(), 0x410);
        fields.push(field);
        field.set(0xa, 0x0, Name("ActTarget_Name", false), noTypeName(), 0x414);
        fields.push(field);
        Object016c74e0 &actTargetTypeTable = actTargetTypeNames057dbd40();
        if (actTargetTypeTable.size() == 0) {
            actTargetTypeTable.add(Name("Default"), 0);
            actTargetTypeTable.add(Name("Player"), 1);
            actTargetTypeTable.add(Name("Soldier"), 2);
            actTargetTypeTable.add(Name("Idling"), 3);
            actTargetTypeTable.add(Name("PlayerCage"), 4);
        }
        field.setNamed(0x0, 0x0, &actTargetTypeTable, Name("ActTarget_Type", false), 0x418);
        fields.push(field);
        field.set(0xa, 0x0, Name("ActTargetAreaInfo_Name", false), noTypeName(), 0x41c);
        fields.push(field);
        field.set(0xa, 0x0, Name("ThrownObject_Name", false), noTypeName(), 0x420);
        fields.push(field);
        field.set(0xa, 0x0, Name("FloorHeightObject_Name", false), noTypeName(), 0x424);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingHead_IsActive", false), noTypeName(), 0x428);
        fields.push(field);
        field.set(0x7, 0x0, Name("HomingHead_TargetPos", false), noTypeName(), 0x430);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingHead_TargetIsNear", false), noTypeName(), 0x440);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingHead_TargetIsFar", false), noTypeName(), 0x444);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingForeFoot_RequestCancel", false), noTypeName(), 0x448);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingForeFootLf_IsActive", false), noTypeName(), 0x44c);
        fields.push(field);
        field.set(0x7, 0x0, Name("HomingForeFootLf_TargetPos", false), noTypeName(), 0x450);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingForeFootRt_IsActive", false), noTypeName(), 0x460);
        fields.push(field);
        field.set(0x7, 0x0, Name("HomingForeFootRt_TargetPos", false), noTypeName(), 0x470);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingForeFootLf_isTouch", false), noTypeName(), 0x480);
        fields.push(field);
        field.set(0x0, 0x0, Name("HomingForeFootRt_isTouch", false), noTypeName(), 0x484);
        fields.push(field);
        field.set(0xa, 0x0, Name("GazeTarget_Name", false), noTypeName(), 0x488);
        fields.push(field);
        field.set(0xa, 0x0, Name("GazeLastTarget_Name", false), noTypeName(), 0x48c);
        fields.push(field);
        Object016cb0c0 &gazeTargetTypeTable = gazeTargetTypeNames057dbd88();
        if (gazeTargetTypeTable.size() == 0) {
            gazeTargetTypeTable.add(Name("Default"), 0);
            gazeTargetTypeTable.add(Name("Player"), 1);
            gazeTargetTypeTable.add(Name("Soldier"), 2);
            gazeTargetTypeTable.add(Name("Idling"), 3);
            gazeTargetTypeTable.add(Name("PlayerCage"), 4);
            gazeTargetTypeTable.add(Name("EyeContact"), 5);
            gazeTargetTypeTable.add(Name("TricoBed"), 6);
        }
        field.setNamed(0x0, 0x0, &gazeTargetTypeTable, Name("GazeTarget_Type", false), 0x490);
        fields.push(field);
        field.set(0x4, 0x0, Name("GazeTarget_Level", false), noTypeName(), 0x494);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeTarget_Switch", false), noTypeName(), 0x498);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeTarget_Parent", false), noTypeName(), 0x49c);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeWait", false), noTypeName(), 0x4a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeForceSwitchRequest", false), noTypeName(), 0x4a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeIsRoughComplete", false), noTypeName(), 0x4a8);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeIsComplete", false), noTypeName(), 0x4ac);
        fields.push(field);
        field.set(0x0, 0x0, Name("GazeNeckSide", false), noTypeName(), 0x4b0);
        fields.push(field);
        field.set(0xa, 0x0, Name("HoldingTarget_Name", false), noTypeName(), 0x4b4);
        fields.push(field);
        Object016c72e0 &holdingTargetTypeTable = holdingTargetTypeNames057dbde0();
        if (holdingTargetTypeTable.size() == 0) {
            holdingTargetTypeTable.add(Name("None"), 0);
            holdingTargetTypeTable.add(Name("Player"), 1);
        }
        field.setNamed(0x0, 0x0, &holdingTargetTypeTable, Name("HoldingTarget_Type", false), 0x4b8);
        fields.push(field);
        field.set(0xa, 0x10000, Name("AssistTarget_Names", false), noTypeName(), 0x4c0);
        fields.push(field);
        field.set(0xc, 0x0, Name("NeckSupport", false), pACondorNeckSupportName(), 0x4d8);
        fields.push(field);
        field.set(0xc, 0x0, Name("WrinkleMapCtrl", false), pACondorWrinkleMapCtrlName(), 0x4e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("EyeGaze_active", false), noTypeName(), 0x4e8);
        fields.push(field);
        field.set(0xa, 0x0, Name("EyeGazeTarget_Name", false), noTypeName(), 0x4ec);
        fields.push(field);
        field.set(0x0, 0x0, Name("EyeGaze_isComplete", false), noTypeName(), 0x4f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyePuple_ExciteRate", false), noTypeName(), 0x4f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("Listen_active", false), noTypeName(), 0x4f8);
        fields.push(field);
        field.set(0xa, 0x0, Name("EarGazeTarget_Name", false), noTypeName(), 0x4fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Listen_intensity", false), noTypeName(), 0x500);
        fields.push(field);
        field.set(0x0, 0x0, Name("Signal_isAvoiding", false), noTypeName(), 0x504);
        fields.push(field);
        Object016c74e0 &tailFittingStateTable = tailFittingStateNames057dbe30();
        if (tailFittingStateTable.size() == 0) {
            tailFittingStateTable.add(Name("Sleep"), 0);
            tailFittingStateTable.add(Name("Boot"), 1);
            tailFittingStateTable.add(Name("Active"), 2);
            tailFittingStateTable.add(Name("ToSleep"), 3);
            tailFittingStateTable.add(Name("ReBoot"), 4);
        }
        field.setNamed(0x0, 0x0, &tailFittingStateTable, Name("TailFitting_State", false), 0x508);
        fields.push(field);
        field.set(0x0, 0x0, Name("TailFitting_IsOutOfView", false), noTypeName(), 0x50c);
        fields.push(field);
        Object016c73f0 &tailPulseStateTable = tailPulseStateNames057dbe78();
        if (tailPulseStateTable.size() == 0) {
            tailPulseStateTable.add(Name("Inactive"), 0);
            tailPulseStateTable.add(Name("Active"), 1);
            tailPulseStateTable.add(Name("Switching"), 2);
        }
        field.setNamed(0x0, 0x0, &tailPulseStateTable, Name("TailPulse_State", false), 0x510);
        fields.push(field);
        Object016c72e0 &tailPulseModeTable = tailPulseModeNames057dbeb0();
        if (tailPulseModeTable.size() == 0) {
            tailPulseModeTable.add(Name("Electricity"), 0);
            tailPulseModeTable.add(Name("Bullet"), 1);
        }
        field.setNamed(0x0, 0x0, &tailPulseModeTable, Name("TailPulse_Mode", false), 0x514);
        fields.push(field);
        field.set(0x7, 0x0, Name("TailPulse_TgtPos", false), noTypeName(), 0x520);
        fields.push(field);
        field.set(0x7, 0x0, Name("TailPulse_FixPos", false), noTypeName(), 0x530);
        fields.push(field);
        field.set(0x0, 0x0, Name("TailPulse_IsAimComplete", false), noTypeName(), 0x540);
        fields.push(field);
        field.set(0x4, 0x0, Name("TailPulse_AimCompleteRatio", false), noTypeName(), 0x544);
        fields.push(field);
        field.set(0x7, 0x0, Name("TailPulse_CurTipPos", false), noTypeName(), 0x550);
        fields.push(field);
        field.set(0x7, 0x20, Name("TailPulse_CurTipRot", false), noTypeName(), 0x560);
        fields.push(field);
        field.set(0x0, 0x0, Name("TailSupport_IsExecReq", false), noTypeName(), 0x570);
        fields.push(field);
        Object016c74e0 &tailSupportStateTable = tailSupportStateNames057dbee0();
        if (tailSupportStateTable.size() == 0) {
            tailSupportStateTable.add(Name("Inactive"), 0);
            tailSupportStateTable.add(Name("Boot"), 1);
            tailSupportStateTable.add(Name("Active"), 2);
            tailSupportStateTable.add(Name("EndStart"), 3);
            tailSupportStateTable.add(Name("Cancel"), 4);
        }
        field.setNamed(0x0, 0x0, &tailSupportStateTable, Name("TailSupport_State", false), 0x574);
        fields.push(field);
        field.set(0x0, 0x0, Name("TailSupport_PaActive", false), noTypeName(), 0x578);
        fields.push(field);
        field.set(0x4, 0x0, Name("TailSupport_EncounterRestTime", false), noTypeName(), 0x57c);
        fields.push(field);
        field.set(0x0, 0x0, Name("TailSupport_IsFailed", false), noTypeName(), 0x580);
        fields.push(field);
        field.set(0x4, 0x10000, Name("FurAnim", false), noTypeName(), 0x588);
        fields.push(field);
        field.set(0x4, 0x0, Name("WingFurScaleLeft", false), noTypeName(), 0x5a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("WingFurScaleRight", false), noTypeName(), 0x5a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("BaseHasFacialAnim", false), noTypeName(), 0x5a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyelidLf_shutRate", false), noTypeName(), 0x5ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("EyelidRt_shutRate", false), noTypeName(), 0x5b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("PupilLf_URate", false), noTypeName(), 0x5b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("PupilLf_VRate", false), noTypeName(), 0x5b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("PupilRt_URate", false), noTypeName(), 0x5bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("PupilRt_VRate", false), noTypeName(), 0x5c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("EarLf_IsUpdateByPhysics", false), noTypeName(), 0x5c4);
        fields.push(field);
        field.set(0x0, 0x0, Name("EarRt_IsUpdateByPhysics", false), noTypeName(), 0x5c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("EarLf_UpdateRatioByPhysics", false), noTypeName(), 0x5cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("EarRt_UpdateRatioByPhysics", false), noTypeName(), 0x5d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("simple_slide_rot_cur", false), noTypeName(), 0x5d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("simple_slide_rot_tgt_ofs", false), noTypeName(), 0x5d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("debug_force_reset", false), noTypeName(), 0x5dc);
        fields.push(field);
        field.set(0x0, 0x0, Name("debug_disable_foot_step_prediction", false), noTypeName(), 0x5e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("debug_disp_pin", false), noTypeName(), 0x5e4);
        fields.push(field);
        field.set(0x1, 0x0, Name("debug_dummy_perf", false), noTypeName(), 0x5e8);
        fields.push(field);
        fields.lock.unlock();
        D_57db6d8 = FUN_00cbb0e0(D_5945a38, condorPaVariableExtName(), paVariableExtName().index,
                                 0x5f0, &fields, 0x100, FUN_00537c70, FUN_00537dc0, 0, 0);
    }
    D_16dc090 = saved;
}
