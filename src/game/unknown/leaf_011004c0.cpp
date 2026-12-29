/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c74e0.h"

/* derived names: the creator and the deleter the registration hands the registry, and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_01100360(void *, const Name &name);
void FUN_011004b0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of condorA_gaze_Instance */
extern Type00503fb0 *D_5ad2ae8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5823530 (guard 0x5823528), 0x58232d0 (guard 0x58232c8), 0x5821f20 (guard 0x5821f18), 0x5823290 (guard 0x5823288), 0x5ad3510 (guard 0x5ad3508), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &paVariableExtName() /* derived name */
{
    static Name D_57dbf38("PaVariableExt", false);
    return D_57dbf38;
}

inline const Name &birdHeadBaseParamName() /* derived name */
{
    static Name D_5823530("BirdHeadBaseParam", false);
    return D_5823530;
}

inline const Name &birdHeadPivotSetListName() /* derived name */
{
    static Name D_58232d0("BirdHeadPivotSetList", false);
    return D_58232d0;
}

inline const Name &birdHeadPivotSetName() /* derived name */
{
    static Name D_5821f20("BirdHeadPivotSet", false);
    return D_5821f20;
}

inline const Name &birdHeadPivotName() /* derived name */
{
    static Name D_5823290("BirdHeadPivot", false);
    return D_5823290;
}

inline const Name &condorAGazeInstanceName() /* derived name */
{
    static Name D_5ad3510("condorA_gaze_Instance", false);
    return D_5ad3510;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the tables of named values of the kind 1 fields, guarded statics (0x5ad2b00, 0x5ad2c28, 0x5ad2d90, 0x5ad2eb8, 0x5ad2fe0, 0x5ad3150, 0x5ad3278, 0x5ad33a0; the guard 8 bytes ahead of each; vtable 0x16c7030), each registered with the destructor 0x1331ee0 */

/* derived names: the lists of named values of the kind 0 fields, guarded statics (0x5ad2d50, Object016c73a8, 0x5ad3108, Object016c74e0, 0x5ad34c8, Object016c74e0; the guard 8 bytes ahead of each), each registered with its class's destructor */

inline Object016c7020 &disableFlagNames05ad2b00() /* derived name */
{
    static Object016c7020 D_5ad2b00;
    return D_5ad2b00;
}

inline Object016c7020 &disp2DNames05ad2c28() /* derived name */
{
    static Object016c7020 D_5ad2c28;
    return D_5ad2c28;
}

inline Object016c73a8 &dispTrace2DNames05ad2d50() /* derived name */
{
    static Object016c73a8 D_5ad2d50;
    return D_5ad2d50;
}

inline Object016c7020 &disp3DNames05ad2d90() /* derived name */
{
    static Object016c7020 D_5ad2d90;
    return D_5ad2d90;
}

inline Object016c7020 &dispTargetNames05ad2eb8() /* derived name */
{
    static Object016c7020 D_5ad2eb8;
    return D_5ad2eb8;
}

inline Object016c7020 &dispPoseNames05ad2fe0() /* derived name */
{
    static Object016c7020 D_5ad2fe0;
    return D_5ad2fe0;
}

inline Object016c74e0 &pivotOffsetTypeNames05ad3108() /* derived name */
{
    static Object016c74e0 D_5ad3108;
    return D_5ad3108;
}

inline Object016c7020 &dispFlagNames05ad3150() /* derived name */
{
    static Object016c7020 D_5ad3150;
    return D_5ad3150;
}

inline Object016c7020 &statusNames05ad3278() /* derived name */
{
    static Object016c7020 D_5ad3278;
    return D_5ad3278;
}

inline Object016c7020 &dbgFlagNames05ad33a0() /* derived name */
{
    static Object016c7020 D_5ad33a0;
    return D_5ad33a0;
}

inline Object016c74e0 &stableCtrlByMINames05ad34c8() /* derived name */
{
    static Object016c74e0 D_5ad34c8;
    return D_5ad34c8;
}

/* derived names: the registration of the class "condorA_gaze_Instance" under "BhvNodeInstance" (0x36a0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 99 fields, each set on one record and appended to a locked local array under the array's lock, a table of named values filled first where it is empty; then the registry's entry (0x110ca58) */
void FUN_011004c0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad2ae8) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("sys_debug_disp", false), noTypeName(), 0x194);
        fields.push(field);
        field.set(0x0, 0x0, Name("sys_debug_tty_out", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x0, 0x0, Name("sys_dbg_dsp_bfre_in", false), noTypeName(), 0x19c);
        fields.push(field);
        field.set(0x0, 0x0, Name("sys_dbg_dsp_bfre_out", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("sys_dbg_dsp_aftr_in", false), noTypeName(), 0x1a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("sys_dbg_dsp_aftr_out", false), noTypeName(), 0x1a8);
        fields.push(field);
        field.set(0x0, 0x0, Name("sys_dbg_bypass_slot", false), noTypeName(), 0x1ac);
        fields.push(field);
        field.set(0x0, 0x2, Name("exec_type", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x0, 0x2, Name("actvflag", false), noTypeName(), 0x1b4);
        fields.push(field);
        field.set(0xc, 0x4, Name("pa_var_ext", false), paVariableExtName(), 0x1b8);
        fields.push(field);
        Object016c7020 &disableFlag = disableFlagNames05ad2b00();
        if (disableFlag.size() == 0) {
            disableFlag.set(Name("HeadStabilize"), 0, 0, 0);
            disableFlag.set(Name("HeadPivotControl"), 1, 0, 0);
            disableFlag.set(Name("HeadPeep"), 2, 0, 0);
            disableFlag.set(Name("HeadAvoid"), 3, 0, 0);
            disableFlag.set(Name("AddMotion"), 4, 0, 0);
            disableFlag.set(Name("AddInBirdhead"), 5, 0, 0);
            disableFlag.set(Name("CtrlBlendBirdhead"), 6, 0, 0);
            disableFlag.set(Name("AddForceOff"), 7, 0, 0);
            disableFlag.set(Name("AddBySampleDiff"), 8, 0, 0);
            disableFlag.set(Name("BlendSrcPose"), 9, 0, 0);
            disableFlag.set(Name("NeckAngleByAsset"), 10, 0, 0);
            disableFlag.set(Name("PeepInterpByCDI"), 11, 0, 0);
            disableFlag.set(Name("BHBlendBaseAct"), 12, 0, 0);
            disableFlag.set(Name("BirdheadAddLimitBreak"), 13, 0, 0);
            disableFlag.set(Name("NeckTightnessScale"), 14, 0, 0);
            disableFlag.set(Name("TrunkCurveSusStable"), 15, 0, 0);
            disableFlag.set(Name("OvershootOverwrite"), 16, 0, 0);
            disableFlag.set(Name("ColumnNoiseReduce"), 17, 0, 0);
            disableFlag.set(Name("TurnStabilizeAdjust"), 18, 0, 0);
            disableFlag.set(Name("BlendByNoInterpDef"), 19, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlag, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &disp2D = disp2DNames05ad2c28();
        if (disp2D.size() == 0) {
            disp2D.set(Name("Input"), 0, 0, 0);
            disp2D.set(Name("StateManager"), 1, 0, 0);
            disp2D.set(Name("BehaviorParams"), 2, 0, 0);
            disp2D.set(Name("DirectionalScale"), 3, 0, 0);
            disp2D.set(Name("TargetManager"), 4, 0, 0);
            disp2D.set(Name("GazeNeckUnit"), 5, 0, 0);
            disp2D.set(Name("NeckTuner"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2D, Name("Disp2D", false), 0x1c4);
        fields.push(field);
        Object016c73a8 &dispTrace2D = dispTrace2DNames05ad2d50();
        if (dispTrace2D.size() == 0) {
            dispTrace2D.add(Name("Off"), 0);
            dispTrace2D.add(Name("AreaInterp"), 1);
            dispTrace2D.add(Name("SpaceSearcher"), 2);
            dispTrace2D.add(Name("NeckTuner"), 3);
        }
        field.setNamed(0x0, 0x0, &dispTrace2D, Name("DispTrace2D", false), 0x1c8);
        fields.push(field);
        Object016c7020 &disp3D = disp3DNames05ad2d90();
        if (disp3D.size() == 0) {
            disp3D.set(Name("CeilingPoint"), 0, 0, 0);
            disp3D.set(Name("LevelReferencePose"), 1, 0, 0);
            disp3D.set(Name("LevelNormalVector"), 2, 0, 0);
            disp3D.set(Name("HeadPivotControl"), 3, 0, 0);
            disp3D.set(Name("HeadAvoidCapsule"), 4, 0, 0);
            disp3D.set(Name("NeckGazeCompleteRatio"), 5, 0, 0);
            disp3D.set(Name("HeadSampling"), 6, 0, 0);
            disp3D.set(Name("TrunkCurveSusStable"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp3D, Name("Disp3D", false), 0x1cc);
        fields.push(field);
        Object016c7020 &dispTarget = dispTargetNames05ad2eb8();
        if (dispTarget.size() == 0) {
            dispTarget.set(Name("Target"), 0, 0, 0);
            dispTarget.set(Name("PoseTarget"), 1, 0, 0);
            dispTarget.set(Name("TargetAxis"), 2, 0, 0);
            dispTarget.set(Name("GapInterp"), 3, 0, 0);
            dispTarget.set(Name("AreaInterp"), 4, 0, 0);
            dispTarget.set(Name("BackArea"), 5, 0, 0);
            dispTarget.set(Name("SpaceSearcher"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispTarget, Name("DispTarget", false), 0x1d0);
        fields.push(field);
        Object016c7020 &dispPose = dispPoseNames05ad2fe0();
        if (dispPose.size() == 0) {
            dispPose.set(Name("NeckRig"), 0, 0, 0);
            dispPose.set(Name("NeckPose"), 1, 0, 0);
            dispPose.set(Name("TrunkRig"), 2, 0, 0);
            dispPose.set(Name("TrunkPose"), 3, 0, 0);
            dispPose.set(Name("FootRig"), 4, 0, 0);
            dispPose.set(Name("FootPose"), 5, 0, 0);
            dispPose.set(Name("HeadAvoidRig"), 6, 0, 0);
            dispPose.set(Name("TrunkMap"), 7, 0, 0);
            dispPose.set(Name("DiffBirdHeadAdd"), 8, 0, 0);
            dispPose.set(Name("BlendBaseAct"), 9, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPose, Name("DispPose", false), 0x1d4);
        fields.push(field);
        Object016c74e0 &pivotOffsetType = pivotOffsetTypeNames05ad3108();
        if (pivotOffsetType.size() == 0) {
            pivotOffsetType.add(Name("OffsetNone"), 0);
            pivotOffsetType.add(Name("PivotDir"), 1);
            pivotOffsetType.add(Name("TargetDir"), 2);
            pivotOffsetType.add(Name("RootDir"), 3);
            pivotOffsetType.add(Name("NoseTipFixed"), 4);
        }
        field.setNamed(0x0, 0x0, &pivotOffsetType, Name("PivotOffsetType", false), 0x1d8);
        fields.push(field);
        field.set(0x7, 0x0, Name("_head_pivot_vec_from_head", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("_gap_interp_euler_span_intensity_low", false), noTypeName(),
                  0x1f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("_gap_interp_euler_span_intensity_high", false), noTypeName(),
                  0x200);
        fields.push(field);
        field.set(0x7, 0x0, Name("_gap_interp_quat_span_intensity_low", false), noTypeName(),
                  0x210);
        fields.push(field);
        field.set(0x7, 0x0, Name("_gap_interp_quat_span_intensity_high", false), noTypeName(),
                  0x220);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_body_sphere", false), noTypeName(),
                  0x230);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_body_up", false), noTypeName(),
                  0x234);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_body_down", false), noTypeName(),
                  0x238);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_body_left", false), noTypeName(),
                  0x23c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_body_right", false), noTypeName(),
                  0x240);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_body_sphere", false), noTypeName(),
                  0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_body_up", false), noTypeName(),
                  0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_body_down", false), noTypeName(),
                  0x24c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_body_left", false), noTypeName(),
                  0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_body_right", false), noTypeName(),
                  0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_head_sphere", false), noTypeName(),
                  0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_head_up", false), noTypeName(),
                  0x25c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_head_down", false), noTypeName(),
                  0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_head_left", false), noTypeName(),
                  0x264);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_core_head_right", false), noTypeName(),
                  0x268);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_head_sphere", false), noTypeName(),
                  0x26c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_head_up", false), noTypeName(),
                  0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_head_down", false), noTypeName(),
                  0x274);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_head_left", false), noTypeName(),
                  0x278);
        fields.push(field);
        field.set(0x4, 0x0, Name("_avoid_head_capsule_rad_soft_head_right", false), noTypeName(),
                  0x27c);
        fields.push(field);
        field.set(0x0, 0x0, Name("_debug_target_overwrite", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("_debug_target_pos", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_intensity", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("_debug_reactLevel", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_headbalance", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_scale_rate", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_rotate_head", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_neck_pose_pitch", false), noTypeName(), 0x2b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_neck_pose_yaw", false), noTypeName(), 0x2bc);
        fields.push(field);
        field.set(0xc, 0x0, Name("BaseParam", false), birdHeadBaseParamName(), 0x2c0);
        fields.push(field);
        field.set(0xc, 0x0, Name("PivotSetList", false), birdHeadPivotSetListName(), 0x2c8);
        fields.push(field);
        field.set(0xc, 0x0, Name("ActivePivotSet", false), birdHeadPivotSetName(), 0x2d0);
        fields.push(field);
        field.set(0xc, 0x0, Name("InterpedPivotSet", false), birdHeadPivotSetName(), 0x2d8);
        fields.push(field);
        field.set(0xc, 0x0, Name("FixedPivotSet", false), birdHeadPivotSetName(), 0x2e0);
        fields.push(field);
        field.set(0xc, 0x0, Name("OwPivotSet", false), birdHeadPivotSetName(), 0x2e8);
        fields.push(field);
        field.set(0xc, 0x0, Name("ActivePivot", false), birdHeadPivotName(), 0x2f0);
        fields.push(field);
        Object016c7020 &dispFlag = dispFlagNames05ad3150();
        if (dispFlag.size() == 0) {
            dispFlag.set(Name("Root"), 0, 0, 0);
            dispFlag.set(Name("Peep"), 1, 0, 0);
            dispFlag.set(Name("Pivot"), 2, 0, 0);
            dispFlag.set(Name("Head"), 3, 0, 0);
            dispFlag.set(Name("AvoidWall"), 4, 0, 0);
            dispFlag.set(Name("NeckTuner"), 5, 0, 0);
            dispFlag.set(Name("NeckSupport"), 6, 0, 0);
            dispFlag.set(Name("HeadLimit"), 7, 0, 0);
            dispFlag.set(Name("Parent"), 8, 0, 0);
            dispFlag.set(Name("CtrlBlend"), 9, 0, 0);
            dispFlag.set(Name("PivotOffset"), 10, 0, 0);
            dispFlag.set(Name("Overshoot"), 11, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFlag, Name("DispFlag", false), 0x2f8);
        fields.push(field);
        Object016c7020 &status = statusNames05ad3278();
        if (status.size() == 0) {
            status.set(Name("HeadFollow"), 0, 0, 0);
            status.set(Name("LockNeck"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &status, Name("Status", false), 0x2fc);
        fields.push(field);
        field.set(0x1, 0x0, Name("LastStatus", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0x4, 0x0, Name("PivotOffetNoseDelay", false), noTypeName(), 0x304);
        fields.push(field);
        field.set(0x4, 0x0, Name("PivotOffetNoseAngle", false), noTypeName(), 0x308);
        fields.push(field);
        field.set(0x4, 0x0, Name("ColumnRotStabilizeMin", false), noTypeName(), 0x30c);
        fields.push(field);
        Object016c7020 &dbgFlag = dbgFlagNames05ad33a0();
        if (dbgFlag.size() == 0) {
            dbgFlag.set(Name("EditMode"), 0, 0, 0);
            dbgFlag.set(Name("DummyTarget"), 1, 0, 0);
            dbgFlag.set(Name("OwHeadEuler"), 2, 0, 0);
            dbgFlag.set(Name("OwOutputRatio"), 3, 0, 0);
            dbgFlag.set(Name("ForceProjTarget"), 4, 0, 0);
            dbgFlag.set(Name("DebugCtrlBlendBirdhead"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dbgFlag, Name("Dbg_Flag", false), 0x310);
        fields.push(field);
        field.set(0x1, 0x1, Name("Dbg_LastFlag", false), noTypeName(), 0x314);
        fields.push(field);
        Object016c74e0 &stableCtrlByMI = stableCtrlByMINames05ad34c8();
        if (stableCtrlByMI.size() == 0) {
            stableCtrlByMI.add(Name("None"), 0);
            stableCtrlByMI.add(Name("StableOffAtTrsZero_T"), 1);
            stableCtrlByMI.add(Name("StableOffAtTrsZero_TR"), 2);
            stableCtrlByMI.add(Name("ScaleByMI_T"), 3);
            stableCtrlByMI.add(Name("ScaleByMI_TR"), 4);
        }
        field.setNamed(0x0, 0x0, &stableCtrlByMI, Name("StableCtrlByMI", false), 0x318);
        fields.push(field);
        field.set(0xa, 0x0, Name("Dbg_SelectedPivot", false), noTypeName(), 0x31c);
        fields.push(field);
        field.set(0xa, 0x0, Name("Dbg_RefPivot", false), noTypeName(), 0x320);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_OutputRatioTrs", false), noTypeName(), 0x324);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_OutputRatioRot", false), noTypeName(), 0x328);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_LimitRatio", false), noTypeName(), 0x32c);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_NeckBoneLen", false), noTypeName(), 0x330);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_PivotRatio", false), noTypeName(), 0x334);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_NeckBrake", false), noTypeName(), 0x338);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_ParentRate", false), noTypeName(), 0x33c);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_SusByMove", false), noTypeName(), 0x340);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_SusByBend", false), noTypeName(), 0x344);
        fields.push(field);
        field.set(0x4, 0x1, Name("Dbg_SusByFreeMove", false), noTypeName(), 0x348);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_SusInterpPos", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_SusInterpRot", false), noTypeName(), 0x360);
        fields.push(field);
        field.set(0x5, 0x0, Name("Dbg_TargetEuler", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_NeckEuler", false), noTypeName(), 0x380);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_NeckHeadEuler", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_HeadEuler", false), noTypeName(), 0x3a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_HeadEulerLimited", false), noTypeName(), 0x3b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_HeadEulerResult", false), noTypeName(), 0x3c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_HeadFollowAngle", false), noTypeName(), 0x3d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("Dbg_OwHeadEuler", false), noTypeName(), 0x3e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dbg_OwOutputRatio", false), noTypeName(), 0x3f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dbg_LockDummyDist", false), noTypeName(), 0x3f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dbg_BirdheadBlend_Trs", false), noTypeName(), 0x3f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dbg_BirdheadBlend_Rot", false), noTypeName(), 0x3fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dbg_BirdheadBlend_Src", false), noTypeName(), 0x400);
        fields.push(field);
        field.set(0x4, 0x0, Name("Dbg_BirdheadBlend_BaseInterpTime", false), noTypeName(), 0x404);
        fields.push(field);
        field.set(0x0, 0x0, Name("EnableShishimaiHokan", false), noTypeName(), 0x408);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearTgtHeadToNeckAngleScale", false), noTypeName(), 0x40c);
        fields.push(field);
        field.set(0x4, 0x0, Name("NearTgtNeckVectorScale", false), noTypeName(), 0x410);
        fields.push(field);
        fields.lock.unlock();
        D_5ad2ae8 = FUN_00cbb0e0(D_5945a38, condorAGazeInstanceName(), bhvNodeInstanceName().index,
                                 0x36a0, &fields, 0x100, FUN_01100360, FUN_011004b0, 0, 4);
    }
    D_16dc090 = saved;
}
