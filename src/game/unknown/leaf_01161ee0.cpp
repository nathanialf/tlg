/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_01161690.cpp, leaf_011617e0.cpp, leaf_0114d9d0.cpp, leaf_0114db20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_01161690(void *, const Name &name);
void FUN_011617e0(Object00cb65f0 *object);
Object016b9108 *FUN_0114d9d0(void *, const Name &name);
void FUN_0114db20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorA_homingHead, condorA_homingHead_Instance */
extern Type00503fb0 *D_5ad40e0; /* derived name */
extern Type00503fb0 *D_5ad40d8; /* derived name */

/* derived names: guarded name statics (0x5ad45b8 (guard 0x5ad45b0), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad4590 (guard 0x5ad4588), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &condorAhomingHeadName() /* derived name */
{
    static Name D_5ad45b8("condorA_homingHead", false);
    return D_5ad45b8;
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

inline const Name &condorAhomingHeadInstanceName() /* derived name */
{
    static Name D_5ad4590("condorA_homingHead_Instance", false);
    return D_5ad4590;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the named values of "disableFlag", "disp2D", "dispTarget", "dispPose": guarded
 * static tables (0x5ad40f0, guard 0x5ad40e8, vtable 0x16c7020; 0x5ad4218, guard 0x5ad4210, vtable
 * 0x16c7020; 0x5ad4340, guard 0x5ad4338, vtable 0x16c7020; 0x5ad4468, guard 0x5ad4460, vtable
 * 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &disableFlagNames05ad40f0() /* derived name */
{
    static Object016c7020 D_5ad40f0;
    return D_5ad40f0;
}

inline Object016c7020 &disp2DNames05ad4218() /* derived name */
{
    static Object016c7020 D_5ad4218;
    return D_5ad4218;
}

inline Object016c7020 &dispTargetNames05ad4340() /* derived name */
{
    static Object016c7020 D_5ad4340;
    return D_5ad4340;
}

inline Object016c7020 &dispPoseNames05ad4468() /* derived name */
{
    static Object016c7020 D_5ad4468;
    return D_5ad4468;
}

/* derived names: the registration of the class "condorA_homingHead" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1162165) */
inline void registerCondorAHomingHead()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5ad40e0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad40e0 = FUN_00cbb0e0(D_5945a38, condorAhomingHeadName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_01161690, FUN_011617e0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_homingHead_Instance" under
 * "BhvNodeInstance" (0x10f0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "DisableFlag" at +0x1c0 (kind 0x1), on the table
 * disableFlagNames05ad40f0; "Disp2D" at +0x1c4 (kind 0x1), on the table disp2DNames05ad4218;
 * "DispTarget" at +0x1c8 (kind 0x1), on the table dispTargetNames05ad4340; "DispPose" at +0x1cc
 * (kind 0x1), on the table dispPoseNames05ad4468; "_overwrite_limit_raduis" at +0x1d0 (kind 0x0);
 * "_limit_rad_front" at +0x1d4 (kind 0x4); "_limit_rad_up" at +0x1d8 (kind 0x4); "_limit_rad_down"
 * at +0x1dc (kind 0x4); "_limit_rad_side" at +0x1e0 (kind 0x4); then the registry's entry
 * (0x11649e1) */

// NONMATCHING: 2364/2372 in the wide mini (r80/run80.sh): one stack slot, the first registration's
// lock wait argument at [rbp-0x50] where the base has [rbp-0x40] (0x1161fa8); the instance
// registration is written in this function's body because the base keeps it in line while a
// separate inline function costs 585 over the link's 325 after the last-call bonus; lead: the
// order of the two registrations' locals (stack colouring).
/* derived name: the registrations of "condorA_homingHead" and "condorA_homingHead_Instance", in this order */
void FUN_01161ee0()
{
    registerCondorAHomingHead();

    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5ad40d8) {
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
        Object016c7020 &disableFlagTable = disableFlagNames05ad40f0();
        if (disableFlagTable.size() == 0)
            disableFlagTable.set(Name("FitAttachPos"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &disableFlagTable, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &disp2DTable = disp2DNames05ad4218();
        if (disp2DTable.size() == 0) {
            disp2DTable.set(Name("Input"), 0, 0, 0);
            disp2DTable.set(Name("StateManager"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2DTable, Name("Disp2D", false), 0x1c4);
        fields.push(field);
        Object016c7020 &dispTargetTable = dispTargetNames05ad4340();
        if (dispTargetTable.size() == 0) {
            dispTargetTable.set(Name("Target"), 0, 0, 0);
            dispTargetTable.set(Name("LimitCone"), 1, 0, 0);
            dispTargetTable.set(Name("ThrowObjectDisp"), 2, 0, 0);
            dispTargetTable.set(Name("NeckInverseAxis"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispTargetTable, Name("DispTarget", false), 0x1c8);
        fields.push(field);
        Object016c7020 &dispPoseTable = dispPoseNames05ad4468();
        if (dispPoseTable.size() == 0) {
            dispPoseTable.set(Name("NeckRig"), 0, 0, 0);
            dispPoseTable.set(Name("NeckPose"), 1, 0, 0);
            dispPoseTable.set(Name("TrunkRig"), 2, 0, 0);
            dispPoseTable.set(Name("TrunkPose"), 3, 0, 0);
            dispPoseTable.set(Name("FootRig"), 4, 0, 0);
            dispPoseTable.set(Name("FootPose"), 5, 0, 0);
            dispPoseTable.set(Name("AttachObjectRig"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPoseTable, Name("DispPose", false), 0x1cc);
        fields.push(field);
        field.set(0x0, 0x0, Name("_overwrite_limit_raduis", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_limit_rad_front", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_limit_rad_up", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_limit_rad_down", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_limit_rad_side", false), noTypeName(), 0x1e0);
        fields.push(field);
        fields.lock.unlock();
        D_5ad40d8 =
            FUN_00cbb0e0(D_5945a38, condorAhomingHeadInstanceName(), bhvNodeInstanceName().index,
                         0x10f0, &fields, 0x100, FUN_0114d9d0, FUN_0114db20, 0, 4);
    }
    D_16dc090 = saved;
}
