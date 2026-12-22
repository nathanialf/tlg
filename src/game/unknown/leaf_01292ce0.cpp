/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0128f3d0.cpp, leaf_0128f520.cpp, leaf_0128eab0.cpp, leaf_0128ec00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0128f3d0(void *, const Name &name);
void FUN_0128f520(Object00cb65f0 *object);
Object016b9108 *FUN_0128eab0(void *, const Name &name);
void FUN_0128ec00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of soldierA_spearAim, soldierA_spearAim_Instance */
extern Type00503fb0 *D_5ad8410; /* derived name */
extern Type00503fb0 *D_5ad8408; /* derived name */

/* derived names: guarded name statics (0x5ad8448 (guard 0x5ad8440), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad8420 (guard 0x5ad8418), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &soldierAspearAimName() /* derived name */
{
    static Name D_5ad8448("soldierA_spearAim", false);
    return D_5ad8448;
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

inline const Name &soldierAspearAimInstanceName() /* derived name */
{
    static Name D_5ad8420("soldierA_spearAim_Instance", false);
    return D_5ad8420;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the registration of the class "soldierA_spearAim" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1292f65) */
/* derived names: the registration of the class "soldierA_spearAim_Instance" under "BhvNodeInstance"
 * (0x290 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "jtId"
 * at +0x1c0 (kind 0x0, flags 0x10000); "testFlag" at +0x1d8 (kind 0x0); "dispRotateSpineStage" at
 * +0x1dc (kind 0x0); "dispFixHandStage" at +0x1e0 (kind 0x0); "dispAimSpearStage" at +0x1e4 (kind
 * 0x0); "blendRotateSpineStage" at +0x1e8 (kind 0x4); "blendFixHandStage" at +0x1ec (kind 0x4);
 * "blendAimSpearStage" at +0x1f0 (kind 0x4); then the registry's entry (0x1294dc3) */
/* derived name: the registrations of "soldierA_spearAim", "soldierA_spearAim_Instance", in this order, each its own block */
void FUN_01292ce0()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad8410) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ad8410 = FUN_00cbb0e0(D_5945a38, soldierAspearAimName(), bhvNodeName().index, 0x28,
                                     &fields, 0x100, FUN_0128f3d0, FUN_0128f520, 0, 4);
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
        if (!D_5ad8408) {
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
            field.set(0x0, 0x0, Name("dispRotateSpineStage", false), noTypeName(), 0x1dc);
            fields.push(field);
            field.set(0x0, 0x0, Name("dispFixHandStage", false), noTypeName(), 0x1e0);
            fields.push(field);
            field.set(0x0, 0x0, Name("dispAimSpearStage", false), noTypeName(), 0x1e4);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendRotateSpineStage", false), noTypeName(), 0x1e8);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendFixHandStage", false), noTypeName(), 0x1ec);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendAimSpearStage", false), noTypeName(), 0x1f0);
            fields.push(field);
            fields.lock.unlock();
            D_5ad8408 =
                FUN_00cbb0e0(D_5945a38, soldierAspearAimInstanceName(), bhvNodeInstanceName().index,
                             0x290, &fields, 0x100, FUN_0128eab0, FUN_0128ec00, 0, 4);
        }
        D_16dc090 = saved;
    }
}
