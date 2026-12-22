/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_011ee280.cpp, leaf_011ee4b0.cpp, leaf_011edbd0.cpp, leaf_011edd20.cpp, leaf_01299490.cpp,
 * leaf_012995e0.cpp, leaf_01295d00.cpp, leaf_01295e50.cpp, leaf_01274f20.cpp, leaf_01275070.cpp,
 * leaf_012710a0.cpp, leaf_012711f0.cpp, leaf_0124c760.cpp, leaf_0124c8b0.cpp, leaf_0124be90.cpp,
 * leaf_0124bfe0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_011ee280(void *, const Name &name);
void FUN_011ee4b0(Object00cb65f0 *object);
Object016b9108 *FUN_011edbd0(void *, const Name &name);
void FUN_011edd20(Object00cb65f0 *object);
Object016b9108 *FUN_01299490(void *, const Name &name);
void FUN_012995e0(Object00cb65f0 *object);
Object016b9108 *FUN_01295d00(void *, const Name &name);
void FUN_01295e50(Object00cb65f0 *object);
Object016b9108 *FUN_01274f20(void *, const Name &name);
void FUN_01275070(Object00cb65f0 *object);
Object016b9108 *FUN_012710a0(void *, const Name &name);
void FUN_012711f0(Object00cb65f0 *object);
Object016b9108 *FUN_0124c760(void *, const Name &name);
void FUN_0124c8b0(Object00cb65f0 *object);
Object016b9108 *FUN_0124be90(void *, const Name &name);
void FUN_0124bfe0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of soldierA_pa, soldierA_pa_Instance, soldierA_whiteBoard, soldierA_whiteBoard_Instance, soldierA_revisePose, soldierA_revisePose_Instance, soldierA_jointMiddle, soldierA_jointMiddle_Instance */
extern Type00503fb0 *D_5ad73f8; /* derived name */
extern Type00503fb0 *D_5ad73f0; /* derived name */
extern Type00503fb0 *D_5ad8580; /* derived name */
extern Type00503fb0 *D_5ad8578; /* derived name */
extern Type00503fb0 *D_5ad7ea0; /* derived name */
extern Type00503fb0 *D_5ad7e98; /* derived name */
extern Type00503fb0 *D_5ad7af8; /* derived name */
extern Type00503fb0 *D_5ad7af0; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ad7428 (guard 0x5ad7420),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad7408
 * (guard 0x5ad7400), 0x57fd350 (guard 0x57fd348), 0x5ad85d0 (guard 0x5ad85c8), 0x5ad8590 (guard
 * 0x5ad8588), 0x5ad7ed8 (guard 0x5ad7ed0), 0x5ad7eb0 (guard 0x5ad7ea8), 0x5ad7b38 (guard
 * 0x5ad7b30), 0x5ad7b08 (guard 0x5ad7b00)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &soldierApaName() /* derived name */
{
    static Name D_5ad7428("soldierA_pa", false);
    return D_5ad7428;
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

inline const Name &soldierApaInstanceName() /* derived name */
{
    static Name D_5ad7408("soldierA_pa_Instance", false);
    return D_5ad7408;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &soldierAwhiteBoardName() /* derived name */
{
    static Name D_5ad85d0("soldierA_whiteBoard", false);
    return D_5ad85d0;
}

inline const Name &soldierAwhiteBoardInstanceName() /* derived name */
{
    static Name D_5ad8590("soldierA_whiteBoard_Instance", false);
    return D_5ad8590;
}

inline const Name &soldierArevisePoseName() /* derived name */
{
    static Name D_5ad7ed8("soldierA_revisePose", false);
    return D_5ad7ed8;
}

inline const Name &soldierArevisePoseInstanceName() /* derived name */
{
    static Name D_5ad7eb0("soldierA_revisePose_Instance", false);
    return D_5ad7eb0;
}

inline const Name &soldierAjointMiddleName() /* derived name */
{
    static Name D_5ad7b38("soldierA_jointMiddle", false);
    return D_5ad7b38;
}

inline const Name &soldierAjointMiddleInstanceName() /* derived name */
{
    static Name D_5ad7b08("soldierA_jointMiddle_Instance", false);
    return D_5ad7b08;
}

/* derived names: the registration of the class "soldierA_pa" under "BhvModuleImplementation" (0x90
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's entry
 * (0x11eedc5) */
/* derived names: the registration of the class "soldierA_pa_Instance" under "BhvNodeInstance"
 * (0x200 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0x11f00a3) */
/* derived names: the registration of the class "soldierA_whiteBoard" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x11f0475) */
/* derived names: the registration of the class "soldierA_whiteBoard_Instance" under
 * "BhvNodeInstance" (0x320 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "jtId" at +0x1c0 (kind 0x0, flags 0x10000);
 * "_debug_disp_contact_ray" at +0x1d8 (kind 0x0); then the registry's entry (0x11f19df) */
/* derived names: the registration of the class "soldierA_revisePose" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x11f1dd5) */
/* derived names: the registration of the class "soldierA_revisePose_Instance" under
 * "BhvNodeInstance" (0x270 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "testFlag" at +0x1c0 (kind 0x0);
 * "blendUpdateProcessQueueStage" at +0x1c4 (kind 0x4); then the registry's entry (0x11f333f) */
/* derived names: the registration of the class "soldierA_jointMiddle" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x11f3715) */
/* derived names: the registration of the class "soldierA_jointMiddle_Instance" under
 * "BhvNodeInstance" (0x3f0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "_debug_disp_pin" at +0x1c0 (kind 0x0); then the
 * registry's entry (0x11f4b01) */
/* the registrations of other behaviour nodes, called between (FUN_0127d850, not yet written, FUN_0128a560, not yet written, leaf_01252d20.cpp, leaf_011fd750.cpp, leaf_01232a40.cpp, leaf_0121e9e0.cpp, leaf_01292ce0.cpp) */
void FUN_0127d850();
void FUN_0128a560();
void FUN_01252d20();
void FUN_011fd750();
void FUN_01232a40();
void FUN_0121e9e0();
void FUN_01292ce0();

/* derived name: the registrations of "soldierA_pa", "soldierA_pa_Instance", in this order, each its own block */
inline void registerSoldierAPaTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad73f8) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
            fields.push(field);
            fields.lock.unlock();
            D_5ad73f8 =
                FUN_00cbb0e0(D_5945a38, soldierApaName(), bhvModuleImplementationName().index, 0x90,
                             &fields, 0x100, FUN_011ee280, FUN_011ee4b0, 0, 4);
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
        if (!D_5ad73f0) {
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
            D_5ad73f0 =
                FUN_00cbb0e0(D_5945a38, soldierApaInstanceName(), bhvNodeInstanceName().index,
                             0x200, &fields, 0x100, FUN_011edbd0, FUN_011edd20, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "soldierA_whiteBoard", "soldierA_whiteBoard_Instance", in this order, each its own block */
inline void registerSoldierAWhiteBoardTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad8580) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ad8580 = FUN_00cbb0e0(D_5945a38, soldierAwhiteBoardName(), bhvNodeName().index, 0x28,
                                     &fields, 0x100, FUN_01299490, FUN_012995e0, 0, 4);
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
        if (!D_5ad8578) {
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
            field.set(0x0, 0x0, Name("_debug_disp_contact_ray", false), noTypeName(), 0x1d8);
            fields.push(field);
            fields.lock.unlock();
            D_5ad8578 = FUN_00cbb0e0(D_5945a38, soldierAwhiteBoardInstanceName(),
                                     bhvNodeInstanceName().index, 0x320, &fields, 0x100,
                                     FUN_01295d00, FUN_01295e50, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "soldierA_revisePose", "soldierA_revisePose_Instance", in this order, each its own block */
inline void registerSoldierARevisePoseTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad7ea0) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ad7ea0 = FUN_00cbb0e0(D_5945a38, soldierArevisePoseName(), bhvNodeName().index, 0x28,
                                     &fields, 0x100, FUN_01274f20, FUN_01275070, 0, 4);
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
        if (!D_5ad7e98) {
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
            field.set(0x0, 0x0, Name("testFlag", false), noTypeName(), 0x1c0);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendUpdateProcessQueueStage", false), noTypeName(), 0x1c4);
            fields.push(field);
            fields.lock.unlock();
            D_5ad7e98 = FUN_00cbb0e0(D_5945a38, soldierArevisePoseInstanceName(),
                                     bhvNodeInstanceName().index, 0x270, &fields, 0x100,
                                     FUN_012710a0, FUN_012711f0, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "soldierA_jointMiddle", "soldierA_jointMiddle_Instance", in this order, each its own block */
inline void registerSoldierAJointMiddleTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad7af8) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ad7af8 = FUN_00cbb0e0(D_5945a38, soldierAjointMiddleName(), bhvNodeName().index,
                                     0x28, &fields, 0x100, FUN_0124c760, FUN_0124c8b0, 0, 4);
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
        if (!D_5ad7af0) {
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
            field.set(0x0, 0x0, Name("_debug_disp_pin", false), noTypeName(), 0x1c0);
            fields.push(field);
            fields.lock.unlock();
            D_5ad7af0 = FUN_00cbb0e0(D_5945a38, soldierAjointMiddleInstanceName(),
                                     bhvNodeInstanceName().index, 0x3f0, &fields, 0x100,
                                     FUN_0124be90, FUN_0124bfe0, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "soldierA_pa", "soldierA_pa_Instance", "soldierA_whiteBoard", "soldierA_whiteBoard_Instance", "soldierA_revisePose", "soldierA_revisePose_Instance", "soldierA_jointMiddle", "soldierA_jointMiddle_Instance", in this order */
void FUN_011ee9a0()
{
    registerSoldierAPaTypes();
    registerSoldierAWhiteBoardTypes();
    FUN_0127d850();
    FUN_0128a560();
    FUN_01252d20();
    FUN_011fd750();
    FUN_01232a40();
    FUN_0121e9e0();
    FUN_01292ce0();
    registerSoldierARevisePoseTypes();
    registerSoldierAJointMiddleTypes();
}
