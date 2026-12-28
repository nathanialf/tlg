/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the registry, and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00fc71f0(void *, const Name &name);
void FUN_00fc7340(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of boyA_jiggle_Instance */
extern Type00503fb0 *D_5acf298; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5acf2b0 (guard 0x5acf2a8), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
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

inline const Name &boyAJiggleInstanceName() /* derived name */
{
    static Name D_5acf2b0("boyA_jiggle_Instance", false);
    return D_5acf2b0;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the registration of the class "boyA_jiggle_Instance" under "BhvNodeInstance" (0xeb0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 52 fields, each set on one record and appended to a locked local array under the array's lock; then the registry's entry (0xfcc39f) */
void FUN_00fc7350()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acf298) {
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
        field.set(0x0, 0x10000, Name("jtId_arm_L", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x0, 0x10000, Name("jtId_arm_R", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_move_velo_input_soft", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_move_velo_input_clamp", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_move_accel_input_soft", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_move_accel_input_clamp", false), noTypeName(), 0x1fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_velo_stif", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_velo_damp", false), noTypeName(), 0x204);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_velo_limit", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_accel_stif", false), noTypeName(), 0x20c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_accel_damp", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_accel_limit", false), noTypeName(), 0x214);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_factor_blend", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pose_rot_AtoV_ratio", false), noTypeName(), 0x21c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pose_rot_accel_scale", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pose_rot_velo_scale", false), noTypeName(), 0x224);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_root_stiffness", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_xz_active_time", false), noTypeName(), 0x22c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_xz_active_interp", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_accel_threshold", false), noTypeName(), 0x234);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_accel_threshold_on_rope", false), noTypeName(), 0x238);
        fields.push(field);
        field.set(0x4, 0x0, Name("_jig_rot_scale_on_rope", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wind_force_threshold_on_rope", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wind_force_scale", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wind_force_active_time", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wind_force_active_interp", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wind_force_pitch_offset_min", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("_edge_jiggle_scale", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("_edge_force_active_time", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("_edge_force_active_interp", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x0, 0x0, Name("_enable_reviseroot_by_posdelta", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_state_2d", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_velo_input_2d", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_edge_input", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_pose", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x0, 0x0, Name("_keep_xz_active", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pelvis", false), noTypeName(), 0x278);
        fields.push(field);
        field.set(0x4, 0x0, Name("_root", false), noTypeName(), 0x27c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_spine", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x4, 0x0, Name("_spine1", false), noTypeName(), 0x284);
        fields.push(field);
        field.set(0x4, 0x0, Name("_spine2", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x4, 0x0, Name("_spine3", false), noTypeName(), 0x28c);
        fields.push(field);
        fields.lock.unlock();
        D_5acf298 = FUN_00cbb0e0(D_5945a38, boyAJiggleInstanceName(), bhvNodeInstanceName().index,
                                 0xeb0, &fields, 0x100, FUN_00fc71f0, FUN_00fc7340, 0, 4);
    }
    D_16dc090 = saved;
}
