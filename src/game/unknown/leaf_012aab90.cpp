/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_012aa470.cpp, leaf_012aa6a0.cpp, leaf_012a9dc0.cpp, leaf_012a9f10.cpp, leaf_012b30b0.cpp,
 * leaf_012b3200.cpp, leaf_012ae240.cpp, leaf_012ae390.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_012aa470(void *, const Name &name);
void FUN_012aa6a0(Object00cb65f0 *object);
Object016b9108 *FUN_012a9dc0(void *, const Name &name);
void FUN_012a9f10(Object00cb65f0 *object);
Object016b9108 *FUN_012b30b0(void *, const Name &name);
void FUN_012b3200(Object00cb65f0 *object);
Object016b9108 *FUN_012ae240(void *, const Name &name);
void FUN_012ae390(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorArmorA_pa, condorArmorA_pa_Instance, condorArmorA_possession, condorArmorA_possession_Instance */
extern Type00503fb0 *D_5ad8f10; /* derived name */
extern Type00503fb0 *D_5ad8f08; /* derived name */
extern Type00503fb0 *D_5ad90b0; /* derived name */
extern Type00503fb0 *D_5ad90a8; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ad8f48 (guard 0x5ad8f40),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad8f20
 * (guard 0x5ad8f18), 0x57fd350 (guard 0x57fd348), 0x5ad90f0 (guard 0x5ad90e8), 0x5ad90c0 (guard
 * 0x5ad90b8)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &condorArmorApaName() /* derived name */
{
    static Name D_5ad8f48("condorArmorA_pa", false);
    return D_5ad8f48;
}

inline const Name &bhvModuleImplementationName() /* derived name */
{
    static Name D_5938000("BhvModuleImplementation", false);
    return D_5938000;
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

inline const Name &condorArmorApaInstanceName() /* derived name */
{
    static Name D_5ad8f20("condorArmorA_pa_Instance", false);
    return D_5ad8f20;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &condorArmorApossessionName() /* derived name */
{
    static Name D_5ad90f0("condorArmorA_possession", false);
    return D_5ad90f0;
}

inline const Name &condorArmorApossessionInstanceName() /* derived name */
{
    static Name D_5ad90c0("condorArmorA_possession_Instance", false);
    return D_5ad90c0;
}

/* derived names: the registration of the class "condorArmorA_pa" under "BhvModuleImplementation"
 * (0x90 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's
 * entry (0x12aafb5) */
/* derived names: the registration of the class "condorArmorA_pa_Instance" under "BhvNodeInstance"
 * (0x200 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0x12ac293) */
/* derived names: the registration of the class "condorArmorA_possession" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x12ac665) */
/* derived names: the registration of the class "condorArmorA_possession_Instance" under
 * "BhvNodeInstance" (0x2a0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then the registry's entry (0x12ad8d3) */
/* derived name: the registrations of "condorArmorA_pa", "condorArmorA_pa_Instance", in this order, each its own block */
inline void registerCondorArmorAPaTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad8f10) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
            fields.push(field);
            fields.lock.unlock();
            D_5ad8f10 =
                FUN_00cbb0e0(D_5945a38, condorArmorApaName(), bhvModuleImplementationName().index,
                             0x90, &fields, 0x100, FUN_012aa470, FUN_012aa6a0, 0, 4);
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
        if (!D_5ad8f08) {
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
            fields.lock.unlock();
            D_5ad8f08 =
                FUN_00cbb0e0(D_5945a38, condorArmorApaInstanceName(), bhvNodeInstanceName().index,
                             0x200, &fields, 0x100, FUN_012a9dc0, FUN_012a9f10, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "condorArmorA_possession", "condorArmorA_possession_Instance", in this order, each its own block */
inline void registerCondorArmorAPossessionTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad90b0) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ad90b0 = FUN_00cbb0e0(D_5945a38, condorArmorApossessionName(), bhvNodeName().index,
                                     0x28, &fields, 0x100, FUN_012b30b0, FUN_012b3200, 0, 4);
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
        if (!D_5ad90a8) {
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
            fields.lock.unlock();
            D_5ad90a8 = FUN_00cbb0e0(D_5945a38, condorArmorApossessionInstanceName(),
                                     bhvNodeInstanceName().index, 0x2a0, &fields, 0x100,
                                     FUN_012ae240, FUN_012ae390, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "condorArmorA_pa", "condorArmorA_pa_Instance", "condorArmorA_possession", "condorArmorA_possession_Instance", in this order */
void FUN_012aab90()
{
    registerCondorArmorAPaTypes();
    registerCondorArmorAPossessionTypes();
}
