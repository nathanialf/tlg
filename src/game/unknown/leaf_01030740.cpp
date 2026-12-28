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
Object016b9108 *FUN_010305e0(void *, const Name &name);
void FUN_01030730(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of boyA_slopeStand_Instance */
extern Type00503fb0 *D_5ad01b8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad0420 (guard 0x5ad0418), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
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

inline const Name &boyASlopeStandInstanceName() /* derived name */
{
    static Name D_5ad0420("boyA_slopeStand_Instance", false);
    return D_5ad0420;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the tables of named values of the kind 1 fields, guarded statics (0x5ad01d0, 0x5ad02f8; the guard 8 bytes ahead of each; vtable 0x16c7030), each registered with the destructor 0x1331ee0 */

inline Object016c7020 &debugFlagNames05ad01d0() /* derived name */
{
    static Object016c7020 D_5ad01d0;
    return D_5ad01d0;
}

inline Object016c7020 &disableFlagNames05ad02f8() /* derived name */
{
    static Object016c7020 D_5ad02f8;
    return D_5ad02f8;
}

/* derived names: the registration of the class "boyA_slopeStand_Instance" under "BhvNodeInstance" (0x1820 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 33 fields, each set on one record and appended to a locked local array under the array's lock, a table of named values filled first where it is empty; then the registry's entry (0x10344c5) */
void FUN_01030740()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad01b8) {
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
        Object016c7020 &debugFlag = debugFlagNames05ad01d0();
        if (debugFlag.size() == 0) {
            debugFlag.set(Name("DispParam2d"), 0, 0, 0);
            debugFlag.set(Name("DispRaycast"), 1, 0, 0);
            debugFlag.set(Name("DispContactPoint"), 2, 0, 0);
            debugFlag.set(Name("DispFootPlane"), 3, 0, 0);
            debugFlag.set(Name("DispPose"), 4, 0, 0);
            debugFlag.set(Name("DispAxis"), 5, 0, 0);
            debugFlag.set(Name("DispTrackAxis"), 6, 0, 0);
            debugFlag.set(Name("DispPredictPlane"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugFlag, Name("DebugFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &disableFlag = disableFlagNames05ad02f8();
        if (disableFlag.size() == 0) {
            disableFlag.set(Name("AfterDeform"), 0, 0, 0);
            disableFlag.set(Name("SquatDeform"), 1, 0, 0);
            disableFlag.set(Name("SloperunDeform"), 2, 0, 0);
            disableFlag.set(Name("AdjustRopemove"), 3, 0, 0);
            disableFlag.set(Name("BeforeCondorCheck"), 4, 0, 0);
            disableFlag.set(Name("PredictHeightBefore"), 5, 0, 0);
            disableFlag.set(Name("PredictHeightAfter"), 6, 0, 0);
            disableFlag.set(Name("Raycast3Lines"), 7, 0, 0);
            disableFlag.set(Name("CheckContactHeight"), 8, 0, 0);
            disableFlag.set(Name("CheckObjectOnWalk"), 9, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlag, Name("DisableFlag", false), 0x1c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_3rays_velo_threshold", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_sloperunDeform_rate", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pred_up_delay", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pred_down_delay", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pred_pos_dist_scale", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pred_plane_check_angle", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_inside_cage_body_coef", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pred_after_threshold", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_offs_land", false), noTypeName(), 0x1e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_diff_P", false), noTypeName(), 0x1ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_diff_M", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_stand_P", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_stand_M", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_run_P", false), noTypeName(), 0x1fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_run_M", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_land_P", false), noTypeName(), 0x204);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_land_M", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_edge_P", false), noTypeName(), 0x20c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_edge_M", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_cage_P", false), noTypeName(), 0x214);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_squat_P", false), noTypeName(), 0x218);
        fields.push(field);
        fields.lock.unlock();
        D_5ad01b8 =
            FUN_00cbb0e0(D_5945a38, boyASlopeStandInstanceName(), bhvNodeInstanceName().index,
                         0x1820, &fields, 0x100, FUN_010305e0, FUN_01030730, 0, 4);
    }
    D_16dc090 = saved;
}
