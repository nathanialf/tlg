/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_012f5f90.cpp, leaf_012f61c0.cpp, leaf_012f58e0.cpp, leaf_012f5a30.cpp, leaf_012fa430.cpp,
 * leaf_012fa580.cpp, leaf_012f9d60.cpp, leaf_012f9eb0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_012f5f90(void *, const Name &name);
void FUN_012f61c0(Object00cb65f0 *object);
Object016b9108 *FUN_012f58e0(void *, const Name &name);
void FUN_012f5a30(Object00cb65f0 *object);
Object016b9108 *FUN_012fa430(void *, const Name &name);
void FUN_012fa580(Object00cb65f0 *object);
Object016b9108 *FUN_012f9d60(void *, const Name &name);
void FUN_012f9eb0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorEndingA_pa, condorEndingA_pa_Instance, condorEndingA_stream, condorEndingA_stream_Instance */
extern Type00503fb0 *D_5ada600; /* derived name */
extern Type00503fb0 *D_5ada5f8; /* derived name */
extern Type00503fb0 *D_5ada7a0; /* derived name */
extern Type00503fb0 *D_5ada798; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ada638 (guard 0x5ada630),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ada610
 * (guard 0x5ada608), 0x57fd350 (guard 0x57fd348), 0x5ada7d8 (guard 0x5ada7d0), 0x5ada7b0 (guard
 * 0x5ada7a8)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &condorEndingApaName() /* derived name */
{
    static Name D_5ada638("condorEndingA_pa", false);
    return D_5ada638;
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

inline const Name &condorEndingApaInstanceName() /* derived name */
{
    static Name D_5ada610("condorEndingA_pa_Instance", false);
    return D_5ada610;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &condorEndingAstreamName() /* derived name */
{
    static Name D_5ada7d8("condorEndingA_stream", false);
    return D_5ada7d8;
}

inline const Name &condorEndingAstreamInstanceName() /* derived name */
{
    static Name D_5ada7b0("condorEndingA_stream_Instance", false);
    return D_5ada7b0;
}

/* derived names: the registration of the class "condorEndingA_pa" under "BhvModuleImplementation"
 * (0x90 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's
 * entry (0x12f6ad5) */
/* derived names: the registration of the class "condorEndingA_pa_Instance" under "BhvNodeInstance"
 * (0x200 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0x12f7db3) */
/* derived names: the registration of the class "condorEndingA_stream" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x12f8185) */
/* derived names: the registration of the class "condorEndingA_stream_Instance" under
 * "BhvNodeInstance" (0x210 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then the registry's entry (0x12f93f3) */
/* derived name: the registrations of "condorEndingA_pa", "condorEndingA_pa_Instance", in this order, each its own block */
inline void registerCondorEndingAPaTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ada600) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
            fields.push(field);
            fields.lock.unlock();
            D_5ada600 =
                FUN_00cbb0e0(D_5945a38, condorEndingApaName(), bhvModuleImplementationName().index,
                             0x90, &fields, 0x100, FUN_012f5f90, FUN_012f61c0, 0, 4);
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
        if (!D_5ada5f8) {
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
            D_5ada5f8 =
                FUN_00cbb0e0(D_5945a38, condorEndingApaInstanceName(), bhvNodeInstanceName().index,
                             0x200, &fields, 0x100, FUN_012f58e0, FUN_012f5a30, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "condorEndingA_stream", "condorEndingA_stream_Instance", in this order, each its own block */
inline void registerCondorEndingAStreamTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ada7a0) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ada7a0 = FUN_00cbb0e0(D_5945a38, condorEndingAstreamName(), bhvNodeName().index,
                                     0x28, &fields, 0x100, FUN_012fa430, FUN_012fa580, 0, 4);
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
        if (!D_5ada798) {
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
            D_5ada798 = FUN_00cbb0e0(D_5945a38, condorEndingAstreamInstanceName(),
                                     bhvNodeInstanceName().index, 0x210, &fields, 0x100,
                                     FUN_012f9d60, FUN_012f9eb0, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "condorEndingA_pa", "condorEndingA_pa_Instance", "condorEndingA_stream", "condorEndingA_stream_Instance", in this order */
void FUN_012f66b0()
{
    registerCondorEndingAPaTypes();
    registerCondorEndingAStreamTypes();
}
