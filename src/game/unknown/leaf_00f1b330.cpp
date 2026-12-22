/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00f1ac10.cpp, leaf_00f1ae40.cpp, leaf_00f1a560.cpp, leaf_00f1a6b0.cpp, leaf_01064ad0.cpp,
 * leaf_01064c20.cpp, leaf_01064370.cpp, leaf_010644c0.cpp, leaf_010453a0.cpp, leaf_010454f0.cpp,
 * leaf_00fd6460.cpp, leaf_00fd65b0.cpp, leaf_00f8b2f0.cpp, leaf_00f8b440.cpp, leaf_00f865c0.cpp,
 * leaf_00f86710.cpp, leaf_00f6f830.cpp, leaf_00f6f980.cpp, leaf_00f6f0c0.cpp, leaf_00f6f210.cpp,
 * leaf_00fa1a90.cpp, leaf_00fa1be0.cpp, leaf_00f642f0.cpp, leaf_00f64440.cpp, leaf_01023270.cpp,
 * leaf_010233c0.cpp, leaf_0101e860.cpp, leaf_0101e9b0.cpp, leaf_00fc5520.cpp, leaf_00fc5670.cpp,
 * leaf_00fbdd30.cpp, leaf_00fbde80.cpp, leaf_00fdf000.cpp, leaf_00fdf150.cpp, leaf_00fdb570.cpp,
 * leaf_00fdb6c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00f1ac10(void *, const Name &name);
void FUN_00f1ae40(Object00cb65f0 *object);
Object016b9108 *FUN_00f1a560(void *, const Name &name);
void FUN_00f1a6b0(Object00cb65f0 *object);
Object016b9108 *FUN_01064ad0(void *, const Name &name);
void FUN_01064c20(Object00cb65f0 *object);
Object016b9108 *FUN_01064370(void *, const Name &name);
void FUN_010644c0(Object00cb65f0 *object);
Object016b9108 *FUN_010453a0(void *, const Name &name);
void FUN_010454f0(Object00cb65f0 *object);
Object016b9108 *FUN_00fd6460(void *, const Name &name);
void FUN_00fd65b0(Object00cb65f0 *object);
Object016b9108 *FUN_00f8b2f0(void *, const Name &name);
void FUN_00f8b440(Object00cb65f0 *object);
Object016b9108 *FUN_00f865c0(void *, const Name &name);
void FUN_00f86710(Object00cb65f0 *object);
Object016b9108 *FUN_00f6f830(void *, const Name &name);
void FUN_00f6f980(Object00cb65f0 *object);
Object016b9108 *FUN_00f6f0c0(void *, const Name &name);
void FUN_00f6f210(Object00cb65f0 *object);
Object016b9108 *FUN_00fa1a90(void *, const Name &name);
void FUN_00fa1be0(Object00cb65f0 *object);
Object016b9108 *FUN_00f642f0(void *, const Name &name);
void FUN_00f64440(Object00cb65f0 *object);
Object016b9108 *FUN_01023270(void *, const Name &name);
void FUN_010233c0(Object00cb65f0 *object);
Object016b9108 *FUN_0101e860(void *, const Name &name);
void FUN_0101e9b0(Object00cb65f0 *object);
Object016b9108 *FUN_00fc5520(void *, const Name &name);
void FUN_00fc5670(Object00cb65f0 *object);
Object016b9108 *FUN_00fbdd30(void *, const Name &name);
void FUN_00fbde80(Object00cb65f0 *object);
Object016b9108 *FUN_00fdf000(void *, const Name &name);
void FUN_00fdf150(Object00cb65f0 *object);
Object016b9108 *FUN_00fdb570(void *, const Name &name);
void FUN_00fdb6c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of boyA_pa, boyA_pa_Instance, boyA_whiteBoard, boyA_whiteBoard_Instance, boyA_slopeStand, boyA_jiggle, boyA_hang, boyA_hang_Instance, boyA_grab, boyA_grab_Instance, boyA_homingHand, boyA_gaze, boyA_revisePose, boyA_revisePose_Instance, boyA_indicatorAnimFing, boyA_indicatorAnimFing_Instance, boyA_jointMiddle, boyA_jointMiddle_Instance */
extern Type00503fb0 *D_5ace520; /* derived name */
extern Type00503fb0 *D_5ace518; /* derived name */
extern Type00503fb0 *D_5ad0790; /* derived name */
extern Type00503fb0 *D_5ad0788; /* derived name */
extern Type00503fb0 *D_5ad01c0; /* derived name */
extern Type00503fb0 *D_5acf2a0; /* derived name */
extern Type00503fb0 *D_5acedc8; /* derived name */
extern Type00503fb0 *D_5acedc0; /* derived name */
extern Type00503fb0 *D_5aceab0; /* derived name */
extern Type00503fb0 *D_5aceaa8; /* derived name */
extern Type00503fb0 *D_5acef50; /* derived name */
extern Type00503fb0 *D_5ace8d8; /* derived name */
extern Type00503fb0 *D_5acfdc0; /* derived name */
extern Type00503fb0 *D_5acfdb8; /* derived name */
extern Type00503fb0 *D_5acf130; /* derived name */
extern Type00503fb0 *D_5acf128; /* derived name */
extern Type00503fb0 *D_5acf5d0; /* derived name */
extern Type00503fb0 *D_5acf5c8; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ace558 (guard 0x5ace550),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ace530
 * (guard 0x5ace528), 0x57fd350 (guard 0x57fd348), 0x5ad0910 (guard 0x5ad0908), 0x5ad08c8 (guard
 * 0x5ad08c0), 0x5ad0478 (guard 0x5ad0470), 0x5acf2e8 (guard 0x5acf2e0), 0x5acedf8 (guard
 * 0x5acedf0), 0x5acedd8 (guard 0x5acedd0), 0x5aceae8 (guard 0x5aceae0), 0x5aceac0 (guard
 * 0x5aceab8), 0x5823240 (guard 0x5823238), 0x5acefd8 (guard 0x5acefd0), 0x5823210 (guard
 * 0x5823208), 0x5ace918 (guard 0x5ace910), 0x5acfe28 (guard 0x5acfe20), 0x5acfdd0 (guard
 * 0x5acfdc8), 0x5acf168 (guard 0x5acf160), 0x5acf140 (guard 0x5acf138), 0x5acf638 (guard
 * 0x5acf630), 0x5acf5e0 (guard 0x5acf5d8)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &boyApaName() /* derived name */
{
    static Name D_5ace558("boyA_pa", false);
    return D_5ace558;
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

inline const Name &boyApaInstanceName() /* derived name */
{
    static Name D_5ace530("boyA_pa_Instance", false);
    return D_5ace530;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &boyAwhiteBoardName() /* derived name */
{
    static Name D_5ad0910("boyA_whiteBoard", false);
    return D_5ad0910;
}

inline const Name &boyAwhiteBoardInstanceName() /* derived name */
{
    static Name D_5ad08c8("boyA_whiteBoard_Instance", false);
    return D_5ad08c8;
}

inline const Name &boyAslopeStandName() /* derived name */
{
    static Name D_5ad0478("boyA_slopeStand", false);
    return D_5ad0478;
}

inline const Name &boyAjiggleName() /* derived name */
{
    static Name D_5acf2e8("boyA_jiggle", false);
    return D_5acf2e8;
}

inline const Name &boyAhangName() /* derived name */
{
    static Name D_5acedf8("boyA_hang", false);
    return D_5acedf8;
}

inline const Name &boyAhangInstanceName() /* derived name */
{
    static Name D_5acedd8("boyA_hang_Instance", false);
    return D_5acedd8;
}

inline const Name &boyAgrabName() /* derived name */
{
    static Name D_5aceae8("boyA_grab", false);
    return D_5aceae8;
}

inline const Name &boyAgrabInstanceName() /* derived name */
{
    static Name D_5aceac0("boyA_grab_Instance", false);
    return D_5aceac0;
}

inline const Name &paramhomingHandName() /* derived name */
{
    static Name D_5823240("Param_homingHand", false);
    return D_5823240;
}

inline const Name &boyAhomingHandName() /* derived name */
{
    static Name D_5acefd8("boyA_homingHand", false);
    return D_5acefd8;
}

inline const Name &paramgazeName() /* derived name */
{
    static Name D_5823210("Param_gaze", false);
    return D_5823210;
}

inline const Name &boyAgazeName() /* derived name */
{
    static Name D_5ace918("boyA_gaze", false);
    return D_5ace918;
}

inline const Name &boyArevisePoseName() /* derived name */
{
    static Name D_5acfe28("boyA_revisePose", false);
    return D_5acfe28;
}

inline const Name &boyArevisePoseInstanceName() /* derived name */
{
    static Name D_5acfdd0("boyA_revisePose_Instance", false);
    return D_5acfdd0;
}

inline const Name &boyAindicatorAnimFingName() /* derived name */
{
    static Name D_5acf168("boyA_indicatorAnimFing", false);
    return D_5acf168;
}

inline const Name &boyAindicatorAnimFingInstanceName() /* derived name */
{
    static Name D_5acf140("boyA_indicatorAnimFing_Instance", false);
    return D_5acf140;
}

inline const Name &boyAjointMiddleName() /* derived name */
{
    static Name D_5acf638("boyA_jointMiddle", false);
    return D_5acf638;
}

inline const Name &boyAjointMiddleInstanceName() /* derived name */
{
    static Name D_5acf5e0("boyA_jointMiddle_Instance", false);
    return D_5acf5e0;
}

/* derived names: the named values of "debugInfo": guarded static tables (0x5ad07a0, guard
 * 0x5ad0798, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &debugInfoNames05ad07a0() /* derived name */
{
    static Object016c7020 D_5ad07a0;
    return D_5ad07a0;
}

/* derived names: the registration of the class "boyA_pa" under "BhvModuleImplementation" (0x90
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's entry
 * (0xf1b755) */
inline void registerBoyAPa()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ace520) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5ace520 = FUN_00cbb0e0(D_5945a38, boyApaName(), bhvModuleImplementationName().index, 0x90,
                                 &fields, 0x100, FUN_00f1ac10, FUN_00f1ae40, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_pa_Instance" under "BhvNodeInstance" (0x200
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at +0x198
 * (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0 (kind
 * 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0);
 * "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0xf1ca33) */
inline void registerBoyAPaInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ace518) {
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
        D_5ace518 = FUN_00cbb0e0(D_5945a38, boyApaInstanceName(), bhvNodeInstanceName().index,
                                 0x200, &fields, 0x100, FUN_00f1a560, FUN_00f1a6b0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_whiteBoard" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf1ce05) */
inline void registerBoyAWhiteBoard()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad0790) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad0790 = FUN_00cbb0e0(D_5945a38, boyAwhiteBoardName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_01064ad0, FUN_01064c20, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_whiteBoard_Instance" under "BhvNodeInstance"
 * (0x320 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "DebugInfo" at +0x1c0 (kind 0x1), on the table debugInfoNames05ad07a0; then the registry's entry
 * (0xf1e363) */
inline void registerBoyAWhiteBoardInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad0788) {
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
        Object016c7020 &debugInfoTable = debugInfoNames05ad07a0();
        if (debugInfoTable.size() == 0) {
            debugInfoTable.set(Name("ANIMATION_INFO_3D"), 0, 0, 0);
            debugInfoTable.set(Name("ANIMATION_INFO_2D"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugInfoTable, Name("DebugInfo", false), 0x1c0);
        fields.push(field);
        fields.lock.unlock();
        D_5ad0788 =
            FUN_00cbb0e0(D_5945a38, boyAwhiteBoardInstanceName(), bhvNodeInstanceName().index,
                         0x320, &fields, 0x100, FUN_01064370, FUN_010644c0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_slopeStand" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf1e745) */
inline void registerBoyASlopeStand()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad01c0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad01c0 = FUN_00cbb0e0(D_5945a38, boyAslopeStandName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_010453a0, FUN_010454f0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_jiggle" under "BhvNode" (0x28 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf1eaa5) */
inline void registerBoyAJiggle()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acf2a0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5acf2a0 = FUN_00cbb0e0(D_5945a38, boyAjiggleName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_00fd6460, FUN_00fd65b0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_hang" under "BhvNode" (0x28 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf1ee05) */
inline void registerBoyAHang()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acedc8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5acedc8 = FUN_00cbb0e0(D_5945a38, boyAhangName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_00f8b2f0, FUN_00f8b440, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_hang_Instance" under "BhvNodeInstance" (0x2b0
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at +0x198
 * (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0 (kind
 * 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0);
 * "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "testFlag" at +0x1c0 (kind 0x0); "blendMakeSegmentStage" at +0x1c4 (kind 0x4); "blendLimbStage"
 * at +0x1c8 (kind 0x4); "showRaycastLine" at +0x1cc (kind 0x0); then the registry's entry
 * (0xf2066b) */
inline void registerBoyAHangInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acedc0) {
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
        field.set(0x4, 0x0, Name("blendMakeSegmentStage", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("blendLimbStage", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x0, 0x0, Name("showRaycastLine", false), noTypeName(), 0x1cc);
        fields.push(field);
        fields.lock.unlock();
        D_5acedc0 = FUN_00cbb0e0(D_5945a38, boyAhangInstanceName(), bhvNodeInstanceName().index,
                                 0x2b0, &fields, 0x100, FUN_00f865c0, FUN_00f86710, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_grab" under "BhvNode" (0x28 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf20a45) */
inline void registerBoyAGrab()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5aceab0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5aceab0 = FUN_00cbb0e0(D_5945a38, boyAgrabName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_00f6f830, FUN_00f6f980, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_grab_Instance" under "BhvNodeInstance" (0x240
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at +0x198
 * (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0 (kind
 * 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0);
 * "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "jtId"
 * at +0x1c0 (kind 0x0, flags 0x10000); "testFlag" at +0x1d8 (kind 0x0); "dispMainStage" at +0x1dc
 * (kind 0x0); "blendMainStage" at +0x1e0 (kind 0x4); then the registry's entry (0xf222ab) */
inline void registerBoyAGrabInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5aceaa8) {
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
        field.set(0x0, 0x0, Name("dispMainStage", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("blendMainStage", false), noTypeName(), 0x1e0);
        fields.push(field);
        fields.lock.unlock();
        D_5aceaa8 = FUN_00cbb0e0(D_5945a38, boyAgrabInstanceName(), bhvNodeInstanceName().index,
                                 0x240, &fields, 0x100, FUN_00f6f0c0, FUN_00f6f210, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_homingHand" under "BhvNode" (0x30 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Params" at +0x28 (kind 0xc); then the registry's entry (0xf22835) */
inline void registerBoyAHomingHand()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acef50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("Params", false), paramhomingHandName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5acef50 = FUN_00cbb0e0(D_5945a38, boyAhomingHandName(), bhvNodeName().index, 0x30,
                                 &fields, 0x100, FUN_00fa1a90, FUN_00fa1be0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_gaze" under "BhvNode" (0x30 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Params" at +0x28 (kind 0xc); then the registry's entry (0xf22da5) */
inline void registerBoyAGaze()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ace8d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("Params", false), paramgazeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5ace8d8 = FUN_00cbb0e0(D_5945a38, boyAgazeName(), bhvNodeName().index, 0x30, &fields,
                                 0x100, FUN_00f642f0, FUN_00f64440, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_revisePose" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf23185) */
inline void registerBoyARevisePose()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acfdc0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5acfdc0 = FUN_00cbb0e0(D_5945a38, boyArevisePoseName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_01023270, FUN_010233c0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_revisePose_Instance" under "BhvNodeInstance"
 * (0x270 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "testFlag" at +0x1c0 (kind 0x0); "blendUpdateProcessQueueStage" at +0x1c4 (kind 0x4); then the
 * registry's entry (0xf246ef) */
inline void registerBoyARevisePoseInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acfdb8) {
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
        D_5acfdb8 =
            FUN_00cbb0e0(D_5945a38, boyArevisePoseInstanceName(), bhvNodeInstanceName().index,
                         0x270, &fields, 0x100, FUN_0101e860, FUN_0101e9b0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_indicatorAnimFing" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf24ac5) */
inline void registerBoyAIndicatorAnimFing()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acf130) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5acf130 = FUN_00cbb0e0(D_5945a38, boyAindicatorAnimFingName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_00fc5520, FUN_00fc5670, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_indicatorAnimFing_Instance" under
 * "BhvNodeInstance" (0x300 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then the registry's entry (0xf25d33) */
inline void registerBoyAIndicatorAnimFingInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acf128) {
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
        D_5acf128 = FUN_00cbb0e0(D_5945a38, boyAindicatorAnimFingInstanceName(),
                                 bhvNodeInstanceName().index, 0x300, &fields, 0x100, FUN_00fbdd30,
                                 FUN_00fbde80, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_jointMiddle" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0xf26105) */
inline void registerBoyAJointMiddle()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acf5d0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5acf5d0 = FUN_00cbb0e0(D_5945a38, boyAjointMiddleName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_00fdf000, FUN_00fdf150, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_jointMiddle_Instance" under "BhvNodeInstance"
 * (0x920 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "_debug_disp_contact_ray" at +0x1c0 (kind 0x0); "_debug_disp_pin" at +0x1c4 (kind 0x0); then the
 * registry's entry (0xf2766f) */
inline void registerBoyAJointMiddleInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acf5c8) {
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
        field.set(0x0, 0x0, Name("_debug_disp_contact_ray", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("_debug_disp_pin", false), noTypeName(), 0x1c4);
        fields.push(field);
        fields.lock.unlock();
        D_5acf5c8 =
            FUN_00cbb0e0(D_5945a38, boyAjointMiddleInstanceName(), bhvNodeInstanceName().index,
                         0x920, &fields, 0x100, FUN_00fdb570, FUN_00fdb6c0, 0, 4);
    }
    D_16dc090 = saved;
}

/* the registrations of other files' types, called out of line between the registrations below
 * (0xf1e4dd, 0xf1e4e2, 0xf1e844, 0xf1eba4, 0xf2242d, 0xf22432, 0xf22437, 0xf2243c, 0xf229ad, 0xf22f1d,
 * 0xf22f22) */
void FUN_0102d160();
void FUN_0101b840();
void FUN_01030740();
void FUN_00fc7350();
void FUN_00fe6650();
void FUN_0104f500();
void FUN_00f33560();
void FUN_00f77bd0();
void FUN_00f91de0();
void FUN_00f54e40();
void FUN_0100bc30();

/* derived name: the registrations of "boyA_pa" and "boyA_pa_Instance" and "boyA_whiteBoard" and "boyA_whiteBoard_Instance" and "boyA_slopeStand" and "boyA_jiggle" and "boyA_hang" and "boyA_hang_Instance" and "boyA_grab" and "boyA_grab_Instance" and "boyA_homingHand" and "boyA_gaze" and "boyA_revisePose" and "boyA_revisePose_Instance" and "boyA_indicatorAnimFing" and "boyA_indicatorAnimFing_Instance" and "boyA_jointMiddle" and "boyA_jointMiddle_Instance", in this order */
void FUN_00f1b330()
{
    registerBoyAPa();
    registerBoyAPaInstance();
    registerBoyAWhiteBoard();
    registerBoyAWhiteBoardInstance();
    FUN_0102d160();
    FUN_0101b840();
    registerBoyASlopeStand();
    FUN_01030740();
    registerBoyAJiggle();
    FUN_00fc7350();
    registerBoyAHang();
    registerBoyAHangInstance();
    registerBoyAGrab();
    registerBoyAGrabInstance();
    FUN_00fe6650();
    FUN_0104f500();
    FUN_00f33560();
    FUN_00f77bd0();
    registerBoyAHomingHand();
    FUN_00f91de0();
    registerBoyAGaze();
    FUN_00f54e40();
    FUN_0100bc30();
    registerBoyARevisePose();
    registerBoyARevisePoseInstance();
    registerBoyAIndicatorAnimFing();
    registerBoyAIndicatorAnimFingInstance();
    registerBoyAJointMiddle();
    registerBoyAJointMiddleInstance();
}
