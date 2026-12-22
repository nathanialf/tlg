/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_01068970.cpp, leaf_01068ba0.cpp, leaf_010682c0.cpp, leaf_01068410.cpp, leaf_011eae30.cpp,
 * leaf_011eaf80.cpp, leaf_011e53c0.cpp, leaf_011e5510.cpp, leaf_0108eec0.cpp, leaf_0108f010.cpp,
 * leaf_0108d7b0.cpp, leaf_0108d900.cpp, leaf_011b2790.cpp, leaf_011b28e0.cpp, leaf_011b1df0.cpp,
 * leaf_011b1f40.cpp, leaf_010a7540.cpp, leaf_010a7690.cpp, leaf_010a07e0.cpp, leaf_010a0930.cpp,
 * leaf_011a74f0.cpp, leaf_011a7640.cpp, leaf_010e9700.cpp, leaf_010e9850.cpp, leaf_01124a00.cpp,
 * leaf_01124b50.cpp, leaf_010fe5b0.cpp, leaf_010fe700.cpp, leaf_010f2ce0.cpp, leaf_010f2e30.cpp,
 * leaf_011da1a0.cpp, leaf_011da2f0.cpp, leaf_011c7bd0.cpp, leaf_011c7d20.cpp, leaf_010be240.cpp,
 * leaf_010be390.cpp, leaf_010ce0f0.cpp, leaf_010ce240.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_01068970(void *, const Name &name);
void FUN_01068ba0(Object00cb65f0 *object);
Object016b9108 *FUN_010682c0(void *, const Name &name);
void FUN_01068410(Object00cb65f0 *object);
Object016b9108 *FUN_011eae30(void *, const Name &name);
void FUN_011eaf80(Object00cb65f0 *object);
Object016b9108 *FUN_011e53c0(void *, const Name &name);
void FUN_011e5510(Object00cb65f0 *object);
Object016b9108 *FUN_0108eec0(void *, const Name &name);
void FUN_0108f010(Object00cb65f0 *object);
Object016b9108 *FUN_0108d7b0(void *, const Name &name);
void FUN_0108d900(Object00cb65f0 *object);
Object016b9108 *FUN_011b2790(void *, const Name &name);
void FUN_011b28e0(Object00cb65f0 *object);
Object016b9108 *FUN_011b1df0(void *, const Name &name);
void FUN_011b1f40(Object00cb65f0 *object);
Object016b9108 *FUN_010a7540(void *, const Name &name);
void FUN_010a7690(Object00cb65f0 *object);
Object016b9108 *FUN_010a07e0(void *, const Name &name);
void FUN_010a0930(Object00cb65f0 *object);
Object016b9108 *FUN_011a74f0(void *, const Name &name);
void FUN_011a7640(Object00cb65f0 *object);
Object016b9108 *FUN_010e9700(void *, const Name &name);
void FUN_010e9850(Object00cb65f0 *object);
Object016b9108 *FUN_01124a00(void *, const Name &name);
void FUN_01124b50(Object00cb65f0 *object);
Object016b9108 *FUN_010fe5b0(void *, const Name &name);
void FUN_010fe700(Object00cb65f0 *object);
Object016b9108 *FUN_010f2ce0(void *, const Name &name);
void FUN_010f2e30(Object00cb65f0 *object);
Object016b9108 *FUN_011da1a0(void *, const Name &name);
void FUN_011da2f0(Object00cb65f0 *object);
Object016b9108 *FUN_011c7bd0(void *, const Name &name);
void FUN_011c7d20(Object00cb65f0 *object);
Object016b9108 *FUN_010be240(void *, const Name &name);
void FUN_010be390(Object00cb65f0 *object);
Object016b9108 *FUN_010ce0f0(void *, const Name &name);
void FUN_010ce240(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorA_pa, condorA_pa_Instance, condorA_whiteBoard, condorA_whiteBoard_Instance, condorA_ai_before_movementControl, condorA_ai_before_movementControl_Instance, condorA_postureSetFoot, condorA_postureSetFoot_Instance, condorA_ai_before_postureControl, condorA_ai_before_postureControl_Instance, condorA_postureControl, condorA_avoidWall, condorA_gaze, condorA_breath, condorA_breath_Instance, condorA_tailControl, condorA_revisePose, condorA_animFace, condorA_animFing */
extern Type00503fb0 *D_5ad0a50; /* derived name */
extern Type00503fb0 *D_5ad0a48; /* derived name */
extern Type00503fb0 *D_5ad7278; /* derived name */
extern Type00503fb0 *D_5ad7270; /* derived name */
extern Type00503fb0 *D_5ad10d0; /* derived name */
extern Type00503fb0 *D_5ad10c8; /* derived name */
extern Type00503fb0 *D_5ad6218; /* derived name */
extern Type00503fb0 *D_5ad6210; /* derived name */
extern Type00503fb0 *D_5ad1258; /* derived name */
extern Type00503fb0 *D_5ad1250; /* derived name */
extern Type00503fb0 *D_5ad5588; /* derived name */
extern Type00503fb0 *D_5ad1f00; /* derived name */
extern Type00503fb0 *D_5ad2af0; /* derived name */
extern Type00503fb0 *D_5ad2860; /* derived name */
extern Type00503fb0 *D_5ad2858; /* derived name */
extern Type00503fb0 *D_5ad6b10; /* derived name */
extern Type00503fb0 *D_5ad63a0; /* derived name */
extern Type00503fb0 *D_5ad13d0; /* derived name */
extern Type00503fb0 *D_5ad18f0; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ad0a88 (guard 0x5ad0a80),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad0a60
 * (guard 0x5ad0a58), 0x57fd350 (guard 0x57fd348), 0x5ad72c8 (guard 0x5ad72c0), 0x5ad7288 (guard
 * 0x5ad7280), 0x5ad1108 (guard 0x5ad1100), 0x5ad10e0 (guard 0x5ad10d8), 0x5ad6268 (guard
 * 0x5ad6260), 0x5ad6228 (guard 0x5ad6220), 0x5ad12a0 (guard 0x5ad1298), 0x5ad1268 (guard
 * 0x5ad1260), 0x5ad6058 (guard 0x5ad6050), 0x5ad2638 (guard 0x5ad2630), 0x5ad3548 (guard
 * 0x5ad3540), 0x5ad29b8 (guard 0x5ad29b0), 0x5ad2998 (guard 0x5ad2990), 0x5ad7118 (guard
 * 0x5ad7110), 0x5ad69b8 (guard 0x5ad69b0), 0x5ad17c8 (guard 0x5ad17c0), 0x5ad1dd8 (guard
 * 0x5ad1dd0)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &condorApaName() /* derived name */
{
    static Name D_5ad0a88("condorA_pa", false);
    return D_5ad0a88;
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

inline const Name &condorApaInstanceName() /* derived name */
{
    static Name D_5ad0a60("condorA_pa_Instance", false);
    return D_5ad0a60;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &condorAwhiteBoardName() /* derived name */
{
    static Name D_5ad72c8("condorA_whiteBoard", false);
    return D_5ad72c8;
}

inline const Name &condorAwhiteBoardInstanceName() /* derived name */
{
    static Name D_5ad7288("condorA_whiteBoard_Instance", false);
    return D_5ad7288;
}

inline const Name &condorAaibeforemovementControlName() /* derived name */
{
    static Name D_5ad1108("condorA_ai_before_movementControl", false);
    return D_5ad1108;
}

inline const Name &condorAaibeforemovementControlInstanceName() /* derived name */
{
    static Name D_5ad10e0("condorA_ai_before_movementControl_Instance", false);
    return D_5ad10e0;
}

inline const Name &condorApostureSetFootName() /* derived name */
{
    static Name D_5ad6268("condorA_postureSetFoot", false);
    return D_5ad6268;
}

inline const Name &condorApostureSetFootInstanceName() /* derived name */
{
    static Name D_5ad6228("condorA_postureSetFoot_Instance", false);
    return D_5ad6228;
}

inline const Name &condorAaibeforepostureControlName() /* derived name */
{
    static Name D_5ad12a0("condorA_ai_before_postureControl", false);
    return D_5ad12a0;
}

inline const Name &condorAaibeforepostureControlInstanceName() /* derived name */
{
    static Name D_5ad1268("condorA_ai_before_postureControl_Instance", false);
    return D_5ad1268;
}

inline const Name &condorApostureControlName() /* derived name */
{
    static Name D_5ad6058("condorA_postureControl", false);
    return D_5ad6058;
}

inline const Name &condorAavoidWallName() /* derived name */
{
    static Name D_5ad2638("condorA_avoidWall", false);
    return D_5ad2638;
}

inline const Name &condorAgazeName() /* derived name */
{
    static Name D_5ad3548("condorA_gaze", false);
    return D_5ad3548;
}

inline const Name &condorAbreathName() /* derived name */
{
    static Name D_5ad29b8("condorA_breath", false);
    return D_5ad29b8;
}

inline const Name &condorAbreathInstanceName() /* derived name */
{
    static Name D_5ad2998("condorA_breath_Instance", false);
    return D_5ad2998;
}

inline const Name &condorAtailControlName() /* derived name */
{
    static Name D_5ad7118("condorA_tailControl", false);
    return D_5ad7118;
}

inline const Name &condorArevisePoseName() /* derived name */
{
    static Name D_5ad69b8("condorA_revisePose", false);
    return D_5ad69b8;
}

inline const Name &condorAanimFaceName() /* derived name */
{
    static Name D_5ad17c8("condorA_animFace", false);
    return D_5ad17c8;
}

inline const Name &condorAanimFingName() /* derived name */
{
    static Name D_5ad1dd8("condorA_animFing", false);
    return D_5ad1dd8;
}

/* derived names: the named values of "dispPose": guarded static tables (0x5ad2870, guard 0x5ad2868,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &dispPoseNames05ad2870() /* derived name */
{
    static Object016c7020 D_5ad2870;
    return D_5ad2870;
}

/* derived names: the registration of the class "condorA_pa" under "BhvModuleImplementation" (0x90
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's entry
 * (0x10694b5) */
inline void registerCondorAPa()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad0a50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5ad0a50 = FUN_00cbb0e0(D_5945a38, condorApaName(), bhvModuleImplementationName().index,
                                 0x90, &fields, 0x100, FUN_01068970, FUN_01068ba0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_pa_Instance" under "BhvNodeInstance" (0x200
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at +0x198
 * (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0 (kind
 * 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0);
 * "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0x106a793) */
inline void registerCondorAPaInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad0a48) {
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
        D_5ad0a48 = FUN_00cbb0e0(D_5945a38, condorApaInstanceName(), bhvNodeInstanceName().index,
                                 0x200, &fields, 0x100, FUN_010682c0, FUN_01068410, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_whiteBoard" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x106ab65) */
inline void registerCondorAWhiteBoard()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad7278) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad7278 = FUN_00cbb0e0(D_5945a38, condorAwhiteBoardName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_011eae30, FUN_011eaf80, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_whiteBoard_Instance" under
 * "BhvNodeInstance" (0x300 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "jtId_feet" at +0x1c0 (kind 0x0, flags 0x10000);
 * then the registry's entry (0x106bf51) */
inline void registerCondorAWhiteBoardInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad7270) {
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
        field.set(0x0, 0x10000, Name("jtId_feet", false), noTypeName(), 0x1c0);
        fields.push(field);
        fields.lock.unlock();
        D_5ad7270 =
            FUN_00cbb0e0(D_5945a38, condorAwhiteBoardInstanceName(), bhvNodeInstanceName().index,
                         0x300, &fields, 0x100, FUN_011e53c0, FUN_011e5510, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_ai_before_movementControl" under "BhvNode"
 * (0x28 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the
 * registry's entry (0x106c325) */
inline void registerCondorAAiBeforeMovementControl()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad10d0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad10d0 =
            FUN_00cbb0e0(D_5945a38, condorAaibeforemovementControlName(), bhvNodeName().index, 0x28,
                         &fields, 0x100, FUN_0108eec0, FUN_0108f010, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_ai_before_movementControl_Instance" under
 * "BhvNodeInstance" (0x8f0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "_disable_path_physical_effectivity" at +0x1c0
 * (kind 0x0); "_path_physical_effective_level" at +0x1c4 (kind 0x4); then the registry's entry
 * (0x106d88f) */
inline void registerCondorAAiBeforeMovementControlInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad10c8) {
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
        field.set(0x0, 0x0, Name("_disable_path_physical_effectivity", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_path_physical_effective_level", false), noTypeName(), 0x1c4);
        fields.push(field);
        fields.lock.unlock();
        D_5ad10c8 = FUN_00cbb0e0(D_5945a38, condorAaibeforemovementControlInstanceName(),
                                 bhvNodeInstanceName().index, 0x8f0, &fields, 0x100, FUN_0108d7b0,
                                 FUN_0108d900, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_postureSetFoot" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x106dc65) */
inline void registerCondorAPostureSetFoot()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad6218) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad6218 = FUN_00cbb0e0(D_5945a38, condorApostureSetFootName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_011b2790, FUN_011b28e0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_postureSetFoot_Instance" under
 * "BhvNodeInstance" (0x2a0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "enable" at +0x1c0 (kind 0x0); "testFlag" at +0x1c4
 * (kind 0x0); "debugDisplay" at +0x1c8 (kind 0x0, flags 0x10000); "historyDisplay" at +0x1e0 (kind
 * 0x0); "beam" at +0x1e4 (kind 0x0); then the registry's entry (0x106f649) */
inline void registerCondorAPostureSetFootInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad6210) {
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
        field.set(0x0, 0x0, Name("enable", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x0, 0x0, Name("testFlag", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x0, 0x10000, Name("debugDisplay", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x0, 0x0, Name("historyDisplay", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("beam", false), noTypeName(), 0x1e4);
        fields.push(field);
        fields.lock.unlock();
        D_5ad6210 = FUN_00cbb0e0(D_5945a38, condorApostureSetFootInstanceName(),
                                 bhvNodeInstanceName().index, 0x2a0, &fields, 0x100, FUN_011b1df0,
                                 FUN_011b1f40, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_ai_before_postureControl" under "BhvNode"
 * (0x28 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the
 * registry's entry (0x106fa25) */
inline void registerCondorAAiBeforePostureControl()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad1258) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad1258 =
            FUN_00cbb0e0(D_5945a38, condorAaibeforepostureControlName(), bhvNodeName().index, 0x28,
                         &fields, 0x100, FUN_010a7540, FUN_010a7690, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_ai_before_postureControl_Instance" under
 * "BhvNodeInstance" (0x3590 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "disable_adjust_interp" at +0x1c0 (kind 0x0);
 * "jtId_pivot" at +0x1c8 (kind 0x0, flags 0x10000); "emergency_slow_care_dist" at +0x1e0 (kind
 * 0x4); "emergency_slow_avoid_hit_dist" at +0x1e4 (kind 0x4); "emergency_slow_pin3_speed" at +0x1e8
 * (kind 0x4); "emergency_slow_pin2_speed" at +0x1ec (kind 0x4); then the registry's entry
 * (0x1071587) */
inline void registerCondorAAiBeforePostureControlInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad1250) {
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
        field.set(0x0, 0x0, Name("disable_adjust_interp", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x0, 0x10000, Name("jtId_pivot", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("emergency_slow_care_dist", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("emergency_slow_avoid_hit_dist", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("emergency_slow_pin3_speed", false), noTypeName(), 0x1e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("emergency_slow_pin2_speed", false), noTypeName(), 0x1ec);
        fields.push(field);
        fields.lock.unlock();
        D_5ad1250 = FUN_00cbb0e0(D_5945a38, condorAaibeforepostureControlInstanceName(),
                                 bhvNodeInstanceName().index, 0x3590, &fields, 0x100, FUN_010a07e0,
                                 FUN_010a0930, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_postureControl" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1071955) */
inline void registerCondorAPostureControl()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad5588) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad5588 = FUN_00cbb0e0(D_5945a38, condorApostureControlName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_011a74f0, FUN_011a7640, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_avoidWall" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1071cb5) */
inline void registerCondorAAvoidWall()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad1f00) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad1f00 = FUN_00cbb0e0(D_5945a38, condorAavoidWallName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_010e9700, FUN_010e9850, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_gaze" under "BhvNode" (0x28 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1072015) */
inline void registerCondorAGaze()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad2af0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad2af0 = FUN_00cbb0e0(D_5945a38, condorAgazeName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_01124a00, FUN_01124b50, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_breath" under "BhvNode" (0x28 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1072375) */
inline void registerCondorABreath()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad2860) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad2860 = FUN_00cbb0e0(D_5945a38, condorAbreathName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_010fe5b0, FUN_010fe700, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_breath_Instance" under "BhvNodeInstance"
 * (0xbb0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "DispPose" at +0x1c0 (kind 0x1), on the table dispPoseNames05ad2870; then the registry's entry
 * (0x1073abb) */
inline void registerCondorABreathInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad2858) {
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
        Object016c7020 &dispPoseTable = dispPoseNames05ad2870();
        if (dispPoseTable.size() == 0) {
            dispPoseTable.set(Name("NeckRig"), 0, 0, 0);
            dispPoseTable.set(Name("NeckPose"), 1, 0, 0);
            dispPoseTable.set(Name("TrunkRig"), 2, 0, 0);
            dispPoseTable.set(Name("TrunkPose"), 3, 0, 0);
            dispPoseTable.set(Name("FootRig"), 4, 0, 0);
            dispPoseTable.set(Name("FootPose"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPoseTable, Name("DispPose", false), 0x1c0);
        fields.push(field);
        fields.lock.unlock();
        D_5ad2858 =
            FUN_00cbb0e0(D_5945a38, condorAbreathInstanceName(), bhvNodeInstanceName().index, 0xbb0,
                         &fields, 0x100, FUN_010f2ce0, FUN_010f2e30, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_tailControl" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1073e95) */
inline void registerCondorATailControl()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad6b10) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad6b10 = FUN_00cbb0e0(D_5945a38, condorAtailControlName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_011da1a0, FUN_011da2f0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_revisePose" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x10741f5) */
inline void registerCondorARevisePose()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad63a0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad63a0 = FUN_00cbb0e0(D_5945a38, condorArevisePoseName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_011c7bd0, FUN_011c7d20, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_animFace" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x1074555) */
inline void registerCondorAAnimFace()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad13d0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad13d0 = FUN_00cbb0e0(D_5945a38, condorAanimFaceName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_010be240, FUN_010be390, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condorA_animFing" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x10748b5) */
inline void registerCondorAAnimFing()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad18f0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad18f0 = FUN_00cbb0e0(D_5945a38, condorAanimFingName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_010ce0f0, FUN_010ce240, 0, 4);
    }
    D_16dc090 = saved;
}

/* the registrations of other files' types, called out of line between the registrations below
 * (0x106da0d, 0x1071a54, 0x1071db4, 0x1071db9, 0x1071dbe, 0x1072114, 0x1072119, 0x1073f94,
 * 0x10742f4, 0x1074654, 0x10749b1, the tail jump at 0x10749d7) */
void FUN_01181360();
void FUN_01191750();
void FUN_010d5720();
void FUN_01149e80();
void FUN_010856a0();
void FUN_011004c0();
void FUN_01161ee0();
void FUN_011ca880();
void FUN_011b8d20();
void FUN_010adae0();
void FUN_010c3ff0();
void FUN_01172060();

/* derived name: the registrations of "condorA_pa" and "condorA_pa_Instance" and "condorA_whiteBoard" and "condorA_whiteBoard_Instance" and "condorA_ai_before_movementControl" and "condorA_ai_before_movementControl_Instance" and "condorA_postureSetFoot" and "condorA_postureSetFoot_Instance" and "condorA_ai_before_postureControl" and "condorA_ai_before_postureControl_Instance" and "condorA_postureControl" and "condorA_avoidWall" and "condorA_gaze" and "condorA_breath" and "condorA_breath_Instance" and "condorA_tailControl" and "condorA_revisePose" and "condorA_animFace" and "condorA_animFing", in this order */
void FUN_01069090()
{
    registerCondorAPa();
    registerCondorAPaInstance();
    registerCondorAWhiteBoard();
    registerCondorAWhiteBoardInstance();
    registerCondorAAiBeforeMovementControl();
    registerCondorAAiBeforeMovementControlInstance();
    FUN_01181360();
    registerCondorAPostureSetFoot();
    registerCondorAPostureSetFootInstance();
    registerCondorAAiBeforePostureControl();
    registerCondorAAiBeforePostureControlInstance();
    registerCondorAPostureControl();
    FUN_01191750();
    registerCondorAAvoidWall();
    FUN_010d5720();
    FUN_01149e80();
    FUN_010856a0();
    registerCondorAGaze();
    FUN_011004c0();
    FUN_01161ee0();
    registerCondorABreath();
    registerCondorABreathInstance();
    registerCondorATailControl();
    FUN_011ca880();
    registerCondorARevisePose();
    FUN_011b8d20();
    registerCondorAAnimFace();
    FUN_010adae0();
    registerCondorAAnimFing();
    FUN_010c3ff0();
    FUN_01172060();
}
