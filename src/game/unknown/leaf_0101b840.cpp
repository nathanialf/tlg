/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0101aff0.cpp, leaf_0101b140.cpp, leaf_01016230.cpp, leaf_01016380.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0101aff0(void *, const Name &name);
void FUN_0101b140(Object00cb65f0 *object);
Object016b9108 *FUN_01016230(void *, const Name &name);
void FUN_01016380(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of boyA_procPose, boyA_procPose_Instance */
extern Type00503fb0 *D_5acfb30; /* derived name */
extern Type00503fb0 *D_5acfb28; /* derived name */

/* derived names: guarded name statics (0x5acfc98 (guard 0x5acfc90), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5acfc68 (guard 0x5acfc60), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &boyAprocPoseName() /* derived name */
{
    static Name D_5acfc98("boyA_procPose", false);
    return D_5acfc98;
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

inline const Name &boyAprocPoseInstanceName() /* derived name */
{
    static Name D_5acfc68("boyA_procPose_Instance", false);
    return D_5acfc68;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the named values of "debugDisp": guarded static tables (0x5acfb40, guard
 * 0x5acfb38, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &debugDispNames05acfb40() /* derived name */
{
    static Object016c7020 D_5acfb40;
    return D_5acfb40;
}

/* derived names: the registration of the class "boyA_procPose" under "BhvNode" (0x28 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x101bac5) */
inline void registerBoyAProcPose()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acfb30) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5acfb30 = FUN_00cbb0e0(D_5945a38, boyAprocPoseName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_0101aff0, FUN_0101b140, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "boyA_procPose_Instance" under "BhvNodeInstance"
 * (0x8a0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "DebugDisp" at +0x1c0 (kind 0x1), on the table debugDispNames05acfb40; "_raycast_upper_offset" at
 * +0x1c4 (kind 0x4); "_raycast_lower_offset" at +0x1c8 (kind 0x4); "_leg_stance_offset" at +0x1cc
 * (kind 0x4); "_xz_velocity_clamp_min" at +0x1d0 (kind 0x4); "_xz_velocity_clamp_max" at +0x1d4
 * (kind 0x4); "_foot_height_diff_clamp_min" at +0x1d8 (kind 0x4); "_foot_height_diff_clamp_max" at
 * +0x1dc (kind 0x4); then the registry's entry (0x101db0f) */
inline void registerBoyAProcPoseInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5acfb28) {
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
        Object016c7020 &debugDispTable = debugDispNames05acfb40();
        if (debugDispTable.size() == 0) {
            debugDispTable.set(Name("Raycast"), 0, 0, 0);
            debugDispTable.set(Name("Influence"), 1, 0, 0);
            debugDispTable.set(Name("PoseDiff"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugDispTable, Name("DebugDisp", false), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_raycast_upper_offset", false), noTypeName(), 0x1c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_raycast_lower_offset", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_leg_stance_offset", false), noTypeName(), 0x1cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_xz_velocity_clamp_min", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_xz_velocity_clamp_max", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_foot_height_diff_clamp_min", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_foot_height_diff_clamp_max", false), noTypeName(), 0x1dc);
        fields.push(field);
        fields.lock.unlock();
        D_5acfb28 = FUN_00cbb0e0(D_5945a38, boyAprocPoseInstanceName(), bhvNodeInstanceName().index,
                                 0x8a0, &fields, 0x100, FUN_01016230, FUN_01016380, 0, 4);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "boyA_procPose" and "boyA_procPose_Instance", in this order */
void FUN_0101b840()
{
    registerBoyAProcPose();
    registerBoyAProcPoseInstance();
}
