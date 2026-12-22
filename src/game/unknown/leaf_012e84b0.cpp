/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_012e7c60.cpp, leaf_012e7db0.cpp, leaf_012e1150.cpp, leaf_012e12a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_012e7c60(void *, const Name &name);
void FUN_012e7db0(Object00cb65f0 *object);
Object016b9108 *FUN_012e1150(void *, const Name &name);
void FUN_012e12a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condor_lw_A_homingForeFoot, condor_lw_A_homingForeFoot_Instance */
extern Type00503fb0 *D_5ad9f00; /* derived name */
extern Type00503fb0 *D_5ad9ef8; /* derived name */

/* derived names: guarded name statics (0x5ada2a8 (guard 0x5ada2a0), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ada288 (guard 0x5ada280), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &condorlwAhomingForeFootName() /* derived name */
{
    static Name D_5ada2a8("condor_lw_A_homingForeFoot", false);
    return D_5ada2a8;
}

inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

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

inline const Name &condorlwAhomingForeFootInstanceName() /* derived name */
{
    static Name D_5ada288("condor_lw_A_homingForeFoot_Instance", false);
    return D_5ada288;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the named values of "disp2D", "disp3D", "dispPose": guarded static tables
 * (0x5ad9f10, guard 0x5ad9f08, vtable 0x16c7020; 0x5ada038, guard 0x5ada030, vtable 0x16c7020;
 * 0x5ada160, guard 0x5ada158, vtable 0x16c7020; each registered with its destructor through
 * __cxa_atexit) */
inline Object016c7020 &disp2DNames05ad9f10() /* derived name */
{
    static Object016c7020 D_5ad9f10;
    return D_5ad9f10;
}

inline Object016c7020 &disp3DNames05ada038() /* derived name */
{
    static Object016c7020 D_5ada038;
    return D_5ada038;
}

inline Object016c7020 &dispPoseNames05ada160() /* derived name */
{
    static Object016c7020 D_5ada160;
    return D_5ada160;
}

/* derived names: the registration of the class "condor_lw_A_homingForeFoot" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x12e8735) */
/* derived names: the registration of the class "condor_lw_A_homingForeFoot_Instance" under
 * "BhvNodeInstance" (0x9e0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "Disp2D" at +0x1c0 (kind 0x1), on the table
 * disp2DNames05ad9f10; "Disp3D" at +0x1c4 (kind 0x1), on the table disp3DNames05ada038; "DispPose"
 * at +0x1c8 (kind 0x1), on the table dispPoseNames05ada160; "_target_aim_const_angle_soft" at
 * +0x1cc (kind 0x4); "_target_aim_const_angle_max" at +0x1d0 (kind 0x4);
 * "_target_aim_const_distance_soft_scale" at +0x1d4 (kind 0x4);
 * "_target_aim_const_distance_max_scale" at +0x1d8 (kind 0x4); "_contact_search_offset_s" at +0x1dc
 * (kind 0x4); "_contact_search_offset_e" at +0x1e0 (kind 0x4); "_contact_search_radius" at +0x1e4
 * (kind 0x4); "_contact_normal_limit_angD_soft" at +0x1e8 (kind 0x4);
 * "_contact_normal_limit_angD_max" at +0x1ec (kind 0x4); then the registry's entry (0x12eb14b) */
/* derived name: the registrations of "condor_lw_A_homingForeFoot",
 * "condor_lw_A_homingForeFoot_Instance", in this order, all written in this body: the base keeps
 * each in line, which a separate inline function does not get */
void FUN_012e84b0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad9f00) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad9f00 = FUN_00cbb0e0(D_5945a38, condorlwAhomingForeFootName(), bhvNodeName().index,
                                 0x28, &fields, 0x100, FUN_012e7c60, FUN_012e7db0, 0, 4);
    }
    D_16dc090 = saved;

    saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad9ef8) {
        Array01343a80<Record002033c0> fields;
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
        Object016c7020 &disp2DTable = disp2DNames05ad9f10();
        if (disp2DTable.size() == 0)
            disp2DTable.set(Name("DataInput"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &disp2DTable, Name("Disp2D", false), 0x1c0);
        fields.push(field);
        Object016c7020 &disp3DTable = disp3DNames05ada038();
        if (disp3DTable.size() == 0) {
            disp3DTable.set(Name("CharaTable"), 0, 0, 0);
            disp3DTable.set(Name("Target"), 1, 0, 0);
            disp3DTable.set(Name("SourceAxis"), 2, 0, 0);
            disp3DTable.set(Name("LimitTargetPQ"), 3, 0, 0);
            disp3DTable.set(Name("ContactPlane"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp3DTable, Name("Disp3D", false), 0x1c4);
        fields.push(field);
        Object016c7020 &dispPoseTable = dispPoseNames05ada160();
        if (dispPoseTable.size() == 0) {
            dispPoseTable.set(Name("FootRig"), 0, 0, 0);
            dispPoseTable.set(Name("FootInverseRig"), 1, 0, 0);
            dispPoseTable.set(Name("FootPose"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPoseTable, Name("DispPose", false), 0x1c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_target_aim_const_angle_soft", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_target_aim_const_angle_max", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_target_aim_const_distance_soft_scale", false), noTypeName(),
                  0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_target_aim_const_distance_max_scale", false), noTypeName(),
                  0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_contact_search_offset_s", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_contact_search_offset_e", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_contact_search_radius", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_contact_normal_limit_angD_soft", false), noTypeName(), 0x1e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_contact_normal_limit_angD_max", false), noTypeName(), 0x1ec);
        fields.push(field);
        fields.lock.unlock();
        D_5ad9ef8 = FUN_00cbb0e0(D_5945a38, condorlwAhomingForeFootInstanceName(),
                                 bhvNodeInstanceName().index, 0x9e0, &fields, 0x100, FUN_012e1150,
                                 FUN_012e12a0, 0, 4);
    }
    D_16dc090 = saved;
}
