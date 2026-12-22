/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0129a790.cpp, leaf_0129a9c0.cpp, leaf_0129a0e0.cpp, leaf_0129a230.cpp, leaf_012a8080.cpp,
 * leaf_012a81d0.cpp, leaf_012a79b0.cpp, leaf_012a7b00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0129a790(void *, const Name &name);
void FUN_0129a9c0(Object00cb65f0 *object);
Object016b9108 *FUN_0129a0e0(void *, const Name &name);
void FUN_0129a230(Object00cb65f0 *object);
Object016b9108 *FUN_012a8080(void *, const Name &name);
void FUN_012a81d0(Object00cb65f0 *object);
Object016b9108 *FUN_012a79b0(void *, const Name &name);
void FUN_012a7b00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorATail_pa, condorATail_pa_Instance, condorATail_whiteBoard, condorATail_whiteBoard_Instance */
extern Type00503fb0 *D_5ad8710; /* derived name */
extern Type00503fb0 *D_5ad8708; /* derived name */
extern Type00503fb0 *D_5ad8da8; /* derived name */
extern Type00503fb0 *D_5ad8da0; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ad8748 (guard 0x5ad8740),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad8720
 * (guard 0x5ad8718), 0x57fd350 (guard 0x57fd348), 0x5ad8dd8 (guard 0x5ad8dd0), 0x5ad8db8 (guard
 * 0x5ad8db0)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &condorATailpaName() /* derived name */
{
    static Name D_5ad8748("condorATail_pa", false);
    return D_5ad8748;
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

inline const Name &condorATailpaInstanceName() /* derived name */
{
    static Name D_5ad8720("condorATail_pa_Instance", false);
    return D_5ad8720;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &condorATailwhiteBoardName() /* derived name */
{
    static Name D_5ad8dd8("condorATail_whiteBoard", false);
    return D_5ad8dd8;
}

inline const Name &condorATailwhiteBoardInstanceName() /* derived name */
{
    static Name D_5ad8db8("condorATail_whiteBoard_Instance", false);
    return D_5ad8db8;
}

/* derived names: the registration of the class "condorATail_pa" under "BhvModuleImplementation"
 * (0x90 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's
 * entry (0x129b2d5) */
/* derived names: the registration of the class "condorATail_pa_Instance" under "BhvNodeInstance"
 * (0x200 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0x129c5b3) */
/* derived names: the registration of the class "condorATail_whiteBoard" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x129c985) */
/* derived names: the registration of the class "condorATail_whiteBoard_Instance" under
 * "BhvNodeInstance" (0x210 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then the registry's entry (0x129dbf3) */
/* derived name: the registrations of "condorATail_pa", "condorATail_pa_Instance", in this order, each its own block */
inline void registerCondorATailPaTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad8710) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
            fields.push(field);
            fields.lock.unlock();
            D_5ad8710 =
                FUN_00cbb0e0(D_5945a38, condorATailpaName(), bhvModuleImplementationName().index,
                             0x90, &fields, 0x100, FUN_0129a790, FUN_0129a9c0, 0, 4);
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
        if (!D_5ad8708) {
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
            D_5ad8708 =
                FUN_00cbb0e0(D_5945a38, condorATailpaInstanceName(), bhvNodeInstanceName().index,
                             0x200, &fields, 0x100, FUN_0129a0e0, FUN_0129a230, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* derived name: the registrations of "condorATail_whiteBoard", "condorATail_whiteBoard_Instance", in this order, each its own block */
inline void registerCondorATailWhiteBoardTypes()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad8da8) {
            Array01343a80<Record002033c0> fields;
            fields.lock.lock();
            fields.lock.unlock();
            D_5ad8da8 = FUN_00cbb0e0(D_5945a38, condorATailwhiteBoardName(), bhvNodeName().index,
                                     0x28, &fields, 0x100, FUN_012a8080, FUN_012a81d0, 0, 4);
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
        if (!D_5ad8da0) {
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
            D_5ad8da0 = FUN_00cbb0e0(D_5945a38, condorATailwhiteBoardInstanceName(),
                                     bhvNodeInstanceName().index, 0x210, &fields, 0x100,
                                     FUN_012a79b0, FUN_012a7b00, 0, 4);
        }
        D_16dc090 = saved;
    }
}

/* the registrations that follow (FUN_012a51f0, not yet written: the base's tail jump) */
void FUN_012a51f0();

/* derived name: the registrations of "condorATail_pa", "condorATail_pa_Instance", "condorATail_whiteBoard", "condorATail_whiteBoard_Instance", in this order, then FUN_012a51f0's */
void FUN_0129aeb0()
{
    registerCondorATailPaTypes();
    registerCondorATailWhiteBoardTypes();
    FUN_012a51f0();
}
