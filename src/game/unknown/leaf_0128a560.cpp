/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_01287e70.cpp, leaf_01287fc0.cpp, leaf_01280cd0.cpp, leaf_01280e20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_01287e70(void *, const Name &name);
void FUN_01287fc0(Object00cb65f0 *object);
Object016b9108 *FUN_01280cd0(void *, const Name &name);
void FUN_01280e20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of soldierA_slopeStand, soldierA_slopeStand_Instance */
extern Type00503fb0 *D_5ad82a0; /* derived name */
extern Type00503fb0 *D_5ad8298; /* derived name */

/* derived names: guarded name statics (0x5ad82e8 (guard 0x5ad82e0), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad82b0 (guard 0x5ad82a8), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &soldierAslopeStandName() /* derived name */
{
    static Name D_5ad82e8("soldierA_slopeStand", false);
    return D_5ad82e8;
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

inline const Name &soldierAslopeStandInstanceName() /* derived name */
{
    static Name D_5ad82b0("soldierA_slopeStand_Instance", false);
    return D_5ad82b0;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the registration of the class "soldierA_slopeStand" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x128a7e5) */
inline void registerSoldierASlopeStand()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad82a0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad82a0 = FUN_00cbb0e0(D_5945a38, soldierAslopeStandName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_01287e70, FUN_01287fc0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "soldierA_slopeStand_Instance" under
 * "BhvNodeInstance" (0x1000 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "_disp_param_2d" at +0x1c0 (kind 0x0);
 * "_disp_raycast" at +0x1c4 (kind 0x0); "_disp_contactPoint" at +0x1c8 (kind 0x0);
 * "_disp_footPlane" at +0x1cc (kind 0x0); "_disp_pose" at +0x1d0 (kind 0x0); "_disp_axis" at +0x1d4
 * (kind 0x0); "_ray_offs_land" at +0x1d8 (kind 0x4); "_ray_length_stand_P" at +0x1dc (kind 0x4);
 * "_ray_length_stand_M" at +0x1e0 (kind 0x4); "_ray_length_run_P" at +0x1e4 (kind 0x4);
 * "_ray_length_run_M" at +0x1e8 (kind 0x4); "_ray_length_land_P" at +0x1ec (kind 0x4);
 * "_ray_length_land_M" at +0x1f0 (kind 0x4); then the registry's entry (0x128cdb9) */
inline void registerSoldierASlopeStandInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad8298) {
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
        field.set(0x0, 0x0, Name("_disp_param_2d", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_raycast", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_contactPoint", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_footPlane", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_pose", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_axis", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_offs_land", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_stand_P", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_stand_M", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_run_P", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_run_M", false), noTypeName(), 0x1e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_land_P", false), noTypeName(), 0x1ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ray_length_land_M", false), noTypeName(), 0x1f0);
        fields.push(field);
        fields.lock.unlock();
        D_5ad8298 =
            FUN_00cbb0e0(D_5945a38, soldierAslopeStandInstanceName(), bhvNodeInstanceName().index,
                         0x1000, &fields, 0x100, FUN_01280cd0, FUN_01280e20, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "soldierA_slopeStand" and "soldierA_slopeStand_Instance", in this order */
void FUN_0128a560()
{
    registerSoldierASlopeStand();
    registerSoldierASlopeStandInstance();
}
