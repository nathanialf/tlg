/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_012b4700.cpp, leaf_012b4930.cpp, leaf_012b4050.cpp, leaf_012b41a0.cpp, leaf_012f1e30.cpp,
 * leaf_012f1f80.cpp, leaf_012ec000.cpp, leaf_012ec150.cpp, leaf_012ca0b0.cpp, leaf_012ca200.cpp,
 * leaf_012d9f60.cpp, leaf_012da0b0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_012b4700(void *, const Name &name);
void FUN_012b4930(Object00cb65f0 *object);
Object016b9108 *FUN_012b4050(void *, const Name &name);
void FUN_012b41a0(Object00cb65f0 *object);
Object016b9108 *FUN_012f1e30(void *, const Name &name);
void FUN_012f1f80(Object00cb65f0 *object);
Object016b9108 *FUN_012ec000(void *, const Name &name);
void FUN_012ec150(Object00cb65f0 *object);
Object016b9108 *FUN_012ca0b0(void *, const Name &name);
void FUN_012ca200(Object00cb65f0 *object);
Object016b9108 *FUN_012d9f60(void *, const Name &name);
void FUN_012da0b0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condor_lw_A_pa, condor_lw_A_pa_Instance, condor_lw_A_whiteBoard, condor_lw_A_whiteBoard_Instance, condor_lw_A_animFace, condor_lw_A_animFing */
extern Type00503fb0 *D_5ad9238; /* derived name */
extern Type00503fb0 *D_5ad9230; /* derived name */
extern Type00503fb0 *D_5ada3f0; /* derived name */
extern Type00503fb0 *D_5ada3e8; /* derived name */
extern Type00503fb0 *D_5ad93d0; /* derived name */
extern Type00503fb0 *D_5ad98f0; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5ad9268 (guard 0x5ad9260),
 * 0x5938000 (guard 0x5937ff8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad9248
 * (guard 0x5ad9240), 0x57fd350 (guard 0x57fd348), 0x5ada438 (guard 0x5ada430), 0x5ada400 (guard
 * 0x5ada3f8), 0x5ad97c8 (guard 0x5ad97c0), 0x5ad9dd8 (guard 0x5ad9dd0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &condorlwApaName() /* derived name */
{
    static Name D_5ad9268("condor_lw_A_pa", false);
    return D_5ad9268;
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

inline const Name &condorlwApaInstanceName() /* derived name */
{
    static Name D_5ad9248("condor_lw_A_pa_Instance", false);
    return D_5ad9248;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &condorlwAwhiteBoardName() /* derived name */
{
    static Name D_5ada438("condor_lw_A_whiteBoard", false);
    return D_5ada438;
}

inline const Name &condorlwAwhiteBoardInstanceName() /* derived name */
{
    static Name D_5ada400("condor_lw_A_whiteBoard_Instance", false);
    return D_5ada400;
}

inline const Name &condorlwAanimFaceName() /* derived name */
{
    static Name D_5ad97c8("condor_lw_A_animFace", false);
    return D_5ad97c8;
}

inline const Name &condorlwAanimFingName() /* derived name */
{
    static Name D_5ad9dd8("condor_lw_A_animFing", false);
    return D_5ad9dd8;
}

/* derived names: the registration of the class "condor_lw_A_pa" under "BhvModuleImplementation"
 * (0x90 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "slot_objs" at +0x30 (kind 0xc, flags 0x10002); then the registry's
 * entry (0x12b5245) */
inline void registerCondorLwAPa()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad9238) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10002, Name("slot_objs", false), bhvNodeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5ad9238 = FUN_00cbb0e0(D_5945a38, condorlwApaName(), bhvModuleImplementationName().index,
                                 0x90, &fields, 0x100, FUN_012b4700, FUN_012b4930, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condor_lw_A_pa_Instance" under "BhvNodeInstance"
 * (0x200 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then
 * the registry's entry (0x12b6523) */
inline void registerCondorLwAPaInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad9230) {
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
        D_5ad9230 = FUN_00cbb0e0(D_5945a38, condorlwApaInstanceName(), bhvNodeInstanceName().index,
                                 0x200, &fields, 0x100, FUN_012b4050, FUN_012b41a0, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condor_lw_A_whiteBoard" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x12b68f5) */
inline void registerCondorLwAWhiteBoard()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ada3f0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ada3f0 = FUN_00cbb0e0(D_5945a38, condorlwAwhiteBoardName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_012f1e30, FUN_012f1f80, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condor_lw_A_whiteBoard_Instance" under
 * "BhvNodeInstance" (0x13f0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); then the registry's entry (0x12b7b63) */
inline void registerCondorLwAWhiteBoardInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ada3e8) {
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
        D_5ada3e8 =
            FUN_00cbb0e0(D_5945a38, condorlwAwhiteBoardInstanceName(), bhvNodeInstanceName().index,
                         0x13f0, &fields, 0x100, FUN_012ec000, FUN_012ec150, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condor_lw_A_animFace" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x12b7f35) */
inline void registerCondorLwAAnimFace()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad93d0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad93d0 = FUN_00cbb0e0(D_5945a38, condorlwAanimFaceName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_012ca0b0, FUN_012ca200, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "condor_lw_A_animFing" under "BhvNode" (0x28 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x12b8295) */
inline void registerCondorLwAAnimFing()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad98f0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad98f0 = FUN_00cbb0e0(D_5945a38, condorlwAanimFingName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_012d9f60, FUN_012da0b0, 0, 4);
    }
    D_16dc090 = saved;
}

/* the registrations of "condor_lw_A_homingForeFoot" (0x12e84b0) and of other files' types
 * (0x12b9950, 0x12cfe60), called out of line between and after the registrations below
 * (0x12b7cdd, 0x12b8034, the tail jump at 0x12b83b2) */
void FUN_012e84b0();
void FUN_012b9950();
void FUN_012cfe60();

/* derived name: the registrations of "condor_lw_A_pa" and "condor_lw_A_pa_Instance" and "condor_lw_A_whiteBoard" and "condor_lw_A_whiteBoard_Instance" and "condor_lw_A_animFace" and "condor_lw_A_animFing", in this order */
void FUN_012b4e20()
{
    registerCondorLwAPa();
    registerCondorLwAPaInstance();
    registerCondorLwAWhiteBoard();
    registerCondorLwAWhiteBoardInstance();
    FUN_012e84b0();
    registerCondorLwAAnimFace();
    FUN_012b9950();
    registerCondorLwAAnimFing();
    FUN_012cfe60();
}
