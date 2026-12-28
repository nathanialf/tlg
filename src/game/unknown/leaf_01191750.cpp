/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the registry, and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_011915f0(void *, const Name &name);
void FUN_01191740(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of condorA_postureControl_Instance */
extern Type00503fb0 *D_5ad5580; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad6000 (guard 0x5ad5ff8), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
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

inline const Name &condorAPostureControlInstanceName() /* derived name */
{
    static Name D_5ad6000("condorA_postureControl_Instance", false);
    return D_5ad6000;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the tables of named values of the kind 1 fields, guarded statics (0x5ad5598, 0x5ad56c0, 0x5ad57e8, 0x5ad5910, 0x5ad5a38, 0x5ad5b60, 0x5ad5c88, 0x5ad5db0, 0x5ad5ed8; the guard 8 bytes ahead of each; vtable 0x16c7030), each registered with the destructor 0x1331ee0 */

inline Object016c7020 &disableFlagNames05ad5598() /* derived name */
{
    static Object016c7020 D_5ad5598;
    return D_5ad5598;
}

inline Object016c7020 &dispFootIdNames05ad56c0() /* derived name */
{
    static Object016c7020 D_5ad56c0;
    return D_5ad56c0;
}

inline Object016c7020 &disp2DNames05ad57e8() /* derived name */
{
    static Object016c7020 D_5ad57e8;
    return D_5ad57e8;
}

inline Object016c7020 &dispPredictNames05ad5910() /* derived name */
{
    static Object016c7020 D_5ad5910;
    return D_5ad5910;
}

inline Object016c7020 &dispContactLineNames05ad5a38() /* derived name */
{
    static Object016c7020 D_5ad5a38;
    return D_5ad5a38;
}

inline Object016c7020 &dispBankSearcherNames05ad5b60() /* derived name */
{
    static Object016c7020 D_5ad5b60;
    return D_5ad5b60;
}

inline Object016c7020 &dispContactFloorNames05ad5c88() /* derived name */
{
    static Object016c7020 D_5ad5c88;
    return D_5ad5c88;
}

inline Object016c7020 &dispContactFloorTypeNames05ad5db0() /* derived name */
{
    static Object016c7020 D_5ad5db0;
    return D_5ad5db0;
}

inline Object016c7020 &dispPoseNames05ad5ed8() /* derived name */
{
    static Object016c7020 D_5ad5ed8;
    return D_5ad5ed8;
}

/* derived names: the registration of the class "condorA_postureControl_Instance" under "BhvNodeInstance" (0x1d30 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 34 fields, each set on one record and appended to a locked local array under the array's lock, a table of named values filled first where it is empty; then the registry's entry (0x1196441) */
void FUN_01191750()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad5580) {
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
        Object016c7020 &disableFlag = disableFlagNames05ad5598();
        if (disableFlag.size() == 0) {
            disableFlag.set(Name("CheckPredict"), 0, 0, 0);
            disableFlag.set(Name("CheckPose"), 1, 0, 0);
            disableFlag.set(Name("AvoidPlayer"), 2, 0, 0);
            disableFlag.set(Name("FitToFloor"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlag, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &dispFootId = dispFootIdNames05ad56c0();
        if (dispFootId.size() == 0) {
            dispFootId.set(Name("FL"), 0, 0, 0);
            dispFootId.set(Name("FR"), 1, 0, 0);
            dispFootId.set(Name("HL"), 2, 0, 0);
            dispFootId.set(Name("HR"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFootId, Name("DispFootId", false), 0x1c4);
        fields.push(field);
        Object016c7020 &disp2D = disp2DNames05ad57e8();
        if (disp2D.size() == 0) {
            disp2D.set(Name("Internal"), 0, 0, 0);
            disp2D.set(Name("CoordiTransfer"), 1, 0, 0);
            disp2D.set(Name("TrunkTuner"), 2, 0, 0);
            disp2D.set(Name("FootParam"), 3, 0, 0);
            disp2D.set(Name("BodyContact"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2D, Name("Disp2D", false), 0x1c8);
        fields.push(field);
        Object016c7020 &dispPredict = dispPredictNames05ad5910();
        if (dispPredict.size() == 0) {
            dispPredict.set(Name("PredictPoint"), 0, 0, 0);
            dispPredict.set(Name("PredictLine"), 1, 0, 0);
            dispPredict.set(Name("AvoidPlayer"), 2, 0, 0);
            dispPredict.set(Name("NormalLimit"), 3, 0, 0);
            dispPredict.set(Name("FootAxis"), 4, 0, 0);
            dispPredict.set(Name("CharaAxis"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPredict, Name("DispPredict", false), 0x1cc);
        fields.push(field);
        Object016c7020 &dispContactLine = dispContactLineNames05ad5a38();
        if (dispContactLine.size() == 0) {
            dispContactLine.set(Name("SegmentPoint"), 0, 0, 0);
            dispContactLine.set(Name("RayCast"), 1, 0, 0);
            dispContactLine.set(Name("SamplingPoint"), 2, 0, 0);
            dispContactLine.set(Name("BodyControlPoint"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispContactLine, Name("DispContactLine", false), 0x1d0);
        fields.push(field);
        Object016c7020 &dispBankSearcher = dispBankSearcherNames05ad5b60();
        if (dispBankSearcher.size() == 0) {
            dispBankSearcher.set(Name("RayCast"), 0, 0, 0);
            dispBankSearcher.set(Name("SourceBankAngle"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispBankSearcher, Name("DispBankSearcher", false), 0x1d4);
        fields.push(field);
        Object016c7020 &dispContactFloor = dispContactFloorNames05ad5c88();
        if (dispContactFloor.size() == 0) {
            dispContactFloor.set(Name("State"), 0, 0, 0);
            dispContactFloor.set(Name("DispFloor"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispContactFloor, Name("DispContactFloor", false), 0x1d8);
        fields.push(field);
        Object016c7020 &dispContactFloorType = dispContactFloorTypeNames05ad5db0();
        if (dispContactFloorType.size() == 0) {
            dispContactFloorType.set(Name("Source"), 0, 0, 0);
            dispContactFloorType.set(Name("FixedXDirection"), 1, 0, 0);
            dispContactFloorType.set(Name("FixedZDirection"), 2, 0, 0);
            dispContactFloorType.set(Name("Fixed"), 3, 0, 0);
            dispContactFloorType.set(Name("Smooth"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispContactFloorType, Name("DispContactFloorType", false), 0x1dc);
        fields.push(field);
        Object016c7020 &dispPose = dispPoseNames05ad5ed8();
        if (dispPose.size() == 0) {
            dispPose.set(Name("TrunkRig"), 0, 0, 0);
            dispPose.set(Name("TrunkPose"), 1, 0, 0);
            dispPose.set(Name("ForeFootRig"), 2, 0, 0);
            dispPose.set(Name("ForeFootPose"), 3, 0, 0);
            dispPose.set(Name("HindFootRig"), 4, 0, 0);
            dispPose.set(Name("HindFootPose"), 5, 0, 0);
            dispPose.set(Name("FrontAxis"), 6, 0, 0);
            dispPose.set(Name("TrunkAvoidSinkSphere"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPose, Name("DispPose", false), 0x1e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_pos_offs_def_pitch_up", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_pos_offs_def_pitch_down", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_rot_offs_def_pitch_up", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_rot_offs_def_pitch_down", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_pos_offs_sit_pitch_up", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_pos_offs_sit_pitch_down", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_rot_offs_sit_pitch_up", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_rot_offs_sit_pitch_down", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_pos_offs_liedown_pitch_up", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_pos_offs_liedown_pitch_down", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_rot_offs_liedown_pitch_up", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x7, 0x0, Name("_base_rot_offs_liedown_pitch_down", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_base_pos_y_offs_bank", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_base_pos_z_offs_bank", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x0, 0x0, Name("_pose_stock_test", false), noTypeName(), 0x2b8);
        fields.push(field);
        fields.lock.unlock();
        D_5ad5580 = FUN_00cbb0e0(D_5945a38, condorAPostureControlInstanceName(),
                                 bhvNodeInstanceName().index, 0x1d30, &fields, 0x100, FUN_011915f0,
                                 FUN_01191740, 0, 4);
    }
    D_16dc090 = saved;
}
