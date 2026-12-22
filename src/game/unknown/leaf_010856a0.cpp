/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_01084e50.cpp, leaf_01084fa0.cpp, leaf_01078c90.cpp, leaf_01078de0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_01084e50(void *, const Name &name);
void FUN_01084fa0(Object00cb65f0 *object);
Object016b9108 *FUN_01078c90(void *, const Name &name);
void FUN_01078de0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorA_addAuxiliary, condorA_addAuxiliary_Instance */
extern Type00503fb0 *D_5ad0bf0; /* derived name */
extern Type00503fb0 *D_5ad0be8; /* derived name */

/* derived names: guarded name statics (0x5ad0fa8 (guard 0x5ad0fa0), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad0f78 (guard 0x5ad0f70), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &condorAaddAuxiliaryName() /* derived name */
{
    static Name D_5ad0fa8("condorA_addAuxiliary", false);
    return D_5ad0fa8;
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

inline const Name &condorAaddAuxiliaryInstanceName() /* derived name */
{
    static Name D_5ad0f78("condorA_addAuxiliary_Instance", false);
    return D_5ad0f78;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the named values of "disableFlag", "disp2D", "dispPose": guarded static tables
 * (0x5ad0c00, guard 0x5ad0bf8, vtable 0x16c7020; 0x5ad0d28, guard 0x5ad0d20, vtable 0x16c7020;
 * 0x5ad0e50, guard 0x5ad0e48, vtable 0x16c7020; each registered with its destructor through
 * __cxa_atexit) */
inline Object016c7020 &disableFlagNames05ad0c00() /* derived name */
{
    static Object016c7020 D_5ad0c00;
    return D_5ad0c00;
}

inline Object016c7020 &disp2DNames05ad0d28() /* derived name */
{
    static Object016c7020 D_5ad0d28;
    return D_5ad0d28;
}

inline Object016c7020 &dispPoseNames05ad0e50() /* derived name */
{
    static Object016c7020 D_5ad0e50;
    return D_5ad0e50;
}

/* derived names: the registration of the class "condorA_addAuxiliary" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1085925) */
inline void registerCondorAAddAuxiliary()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad0bf0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad0bf0 = FUN_00cbb0e0(D_5945a38, condorAaddAuxiliaryName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_01084e50, FUN_01084fa0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_addAuxiliary_Instance" under
 * "BhvNodeInstance" (0x1600 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "DisableFlag" at +0x1c0 (kind 0x1), on the table
 * disableFlagNames05ad0c00; "Disp2D" at +0x1c4 (kind 0x1), on the table disp2DNames05ad0d28;
 * "DispPose" at +0x1c8 (kind 0x1), on the table dispPoseNames05ad0e50; "_body_revise_angle_soft" at
 * +0x1cc (kind 0x4); "_body_revise_angle_limit" at +0x1d0 (kind 0x4); "_affect_fk_scl_pos" at
 * +0x1d4 (kind 0x4); "_affect_fk_scl_rot" at +0x1d8 (kind 0x4); then the registry's entry
 * (0x1087c3f) */
inline void registerCondorAAddAuxiliaryInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad0be8) {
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
        Object016c7020 &disableFlagTable = disableFlagNames05ad0c00();
        if (disableFlagTable.size() == 0)
            disableFlagTable.set(Name("WingPartial"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &disableFlagTable, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &disp2DTable = disp2DNames05ad0d28();
        if (disp2DTable.size() == 0) {
            disp2DTable.set(Name("InternalParam"), 0, 0, 0);
            disp2DTable.set(Name("FootParam"), 1, 0, 0);
            disp2DTable.set(Name("NeckDefaultParam"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2DTable, Name("Disp2D", false), 0x1c4);
        fields.push(field);
        Object016c7020 &dispPoseTable = dispPoseNames05ad0e50();
        if (dispPoseTable.size() == 0) {
            dispPoseTable.set(Name("TrunkRig"), 0, 0, 0);
            dispPoseTable.set(Name("TrunkPose"), 1, 0, 0);
            dispPoseTable.set(Name("FootRig"), 2, 0, 0);
            dispPoseTable.set(Name("FootPose"), 3, 0, 0);
            dispPoseTable.set(Name("NeckDefaultPose"), 4, 0, 0);
            dispPoseTable.set(Name("NeckResultPose"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPoseTable, Name("DispPose", false), 0x1c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_body_revise_angle_soft", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_body_revise_angle_limit", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_affect_fk_scl_pos", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_affect_fk_scl_rot", false), noTypeName(), 0x1d8);
        fields.push(field);
        fields.lock.unlock();
        D_5ad0be8 =
            FUN_00cbb0e0(D_5945a38, condorAaddAuxiliaryInstanceName(), bhvNodeInstanceName().index,
                         0x1600, &fields, 0x100, FUN_01078c90, FUN_01078de0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "condorA_addAuxiliary" and "condorA_addAuxiliary_Instance", in this order */
void FUN_010856a0()
{
    registerCondorAAddAuxiliary();
    registerCondorAAddAuxiliaryInstance();
}
