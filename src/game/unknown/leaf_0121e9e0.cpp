/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0121df20.cpp, leaf_0121e070.cpp, leaf_012159b0.cpp, leaf_01215b00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0121df20(void *, const Name &name);
void FUN_0121e070(Object00cb65f0 *object);
Object016b9108 *FUN_012159b0(void *, const Name &name);
void FUN_01215b00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of soldierA_gaze, soldierA_gaze_Instance */
extern Type00503fb0 *D_5ad7760; /* derived name */
extern Type00503fb0 *D_5ad7758; /* derived name */

/* derived names: guarded name statics (0x5823210 (guard 0x5823208), 0x5ad77a0 (guard 0x5ad7798),
 * 0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad7770
 * (guard 0x5ad7768), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800
 * */
inline const Name &paramgazeName() /* derived name */
{
    static Name D_5823210("Param_gaze", false);
    return D_5823210;
}

inline const Name &soldierAgazeName() /* derived name */
{
    static Name D_5ad77a0("soldierA_gaze", false);
    return D_5ad77a0;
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

inline const Name &soldierAgazeInstanceName() /* derived name */
{
    static Name D_5ad7770("soldierA_gaze_Instance", false);
    return D_5ad7770;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the registration of the class "soldierA_gaze" under "BhvNode" (0x30 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Params" at +0x28 (kind 0xc); then the registry's entry (0x121ee05) */
/* derived names: the registration of the class "soldierA_gaze_Instance" under "BhvNodeInstance"
 * (0x7a0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "jtId"
 * at +0x1c0 (kind 0x0, flags 0x10000); "testFlag" at +0x1d8 (kind 0x0); "blendCancelMotionStage" at
 * +0x1dc (kind 0x4); "blendUpdateRootStage" at +0x1e0 (kind 0x4); "blendUpdateSpineRootStage" at
 * +0x1e4 (kind 0x4); "blendUpdateSpineStage" at +0x1e8 (kind 0x4); "blendTouchHandRtStage" at
 * +0x1ec (kind 0x4); "blendTouchHandLfStage" at +0x1f0 (kind 0x4); "blendTouchFootRtStage" at
 * +0x1f4 (kind 0x4); "blendTouchFootLfStage" at +0x1f8 (kind 0x4); "blendUpdateNeckStage" at +0x1fc
 * (kind 0x4); "blendUpdateHeadStage" at +0x200 (kind 0x4); "blendFinalizeStage" at +0x204 (kind
 * 0x4); "RootRotation" at +0x210 (kind 0x7); "SpineRootRotation" at +0x220 (kind 0x7);
 * "SpineRotation" at +0x230 (kind 0x7); "NeckRotation" at +0x240 (kind 0x7); "HeadRotation" at
 * +0x250 (kind 0x7); "loadLimitFromRagdoll" at +0x260 (kind 0x0); then the registry's entry
 * (0x1221d4d) */
/* derived name: the registrations of "soldierA_gaze", "soldierA_gaze_Instance", in this order, each its own block */
void FUN_0121e9e0()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad7760) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x0, Name("Params", false), paramgazeName(), 0x28);
            fields.push(field);
            fields.lock.unlock();
            D_5ad7760 = FUN_00cbb0e0(D_5945a38, soldierAgazeName(), bhvNodeName().index, 0x30,
                                     &fields, 0x100, FUN_0121df20, FUN_0121e070, 0, 4);
        }
        D_16dc090 = saved;
    }
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad7758) {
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
            field.set(0x0, 0x10000, Name("jtId", false), noTypeName(), 0x1c0);
            fields.push(field);
            field.set(0x0, 0x0, Name("testFlag", false), noTypeName(), 0x1d8);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendCancelMotionStage", false), noTypeName(), 0x1dc);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendUpdateRootStage", false), noTypeName(), 0x1e0);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendUpdateSpineRootStage", false), noTypeName(), 0x1e4);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendUpdateSpineStage", false), noTypeName(), 0x1e8);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendTouchHandRtStage", false), noTypeName(), 0x1ec);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendTouchHandLfStage", false), noTypeName(), 0x1f0);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendTouchFootRtStage", false), noTypeName(), 0x1f4);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendTouchFootLfStage", false), noTypeName(), 0x1f8);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendUpdateNeckStage", false), noTypeName(), 0x1fc);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendUpdateHeadStage", false), noTypeName(), 0x200);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendFinalizeStage", false), noTypeName(), 0x204);
            fields.push(field);
            field.set(0x7, 0x0, Name("RootRotation", false), noTypeName(), 0x210);
            fields.push(field);
            field.set(0x7, 0x0, Name("SpineRootRotation", false), noTypeName(), 0x220);
            fields.push(field);
            field.set(0x7, 0x0, Name("SpineRotation", false), noTypeName(), 0x230);
            fields.push(field);
            field.set(0x7, 0x0, Name("NeckRotation", false), noTypeName(), 0x240);
            fields.push(field);
            field.set(0x7, 0x0, Name("HeadRotation", false), noTypeName(), 0x250);
            fields.push(field);
            field.set(0x0, 0x0, Name("loadLimitFromRagdoll", false), noTypeName(), 0x260);
            fields.push(field);
            fields.lock.unlock();
            D_5ad7758 =
                FUN_00cbb0e0(D_5945a38, soldierAgazeInstanceName(), bhvNodeInstanceName().index,
                             0x7a0, &fields, 0x100, FUN_012159b0, FUN_01215b00, 0, 4);
        }
        D_16dc090 = saved;
    }
}
