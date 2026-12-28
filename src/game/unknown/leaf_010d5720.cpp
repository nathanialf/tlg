/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the registry, and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_010d55c0(void *, const Name &name);
void FUN_010d5710(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of condorA_avoidWall_Instance */
extern Type00503fb0 *D_5ad1ef8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad2600 (guard 0x5ad25f8), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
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

inline const Name &condorAAvoidWallInstanceName() /* derived name */
{
    static Name D_5ad2600("condorA_avoidWall_Instance", false);
    return D_5ad2600;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the tables of named values of the kind 1 fields, guarded statics (0x5ad1f10, 0x5ad2038, 0x5ad2160, 0x5ad2288, 0x5ad23b0, 0x5ad24d8; the guard 8 bytes ahead of each; vtable 0x16c7030), each registered with the destructor 0x1331ee0 */

inline Object016c7020 &disableFlagNames05ad1f10() /* derived name */
{
    static Object016c7020 D_5ad1f10;
    return D_5ad1f10;
}

inline Object016c7020 &disp2DNames05ad2038() /* derived name */
{
    static Object016c7020 D_5ad2038;
    return D_5ad2038;
}

inline Object016c7020 &dispStoopNames05ad2160() /* derived name */
{
    static Object016c7020 D_5ad2160;
    return D_5ad2160;
}

inline Object016c7020 &dispAvoidNeckSensorNames05ad2288() /* derived name */
{
    static Object016c7020 D_5ad2288;
    return D_5ad2288;
}

inline Object016c7020 &dispPointOnHeadNames05ad23b0() /* derived name */
{
    static Object016c7020 D_5ad23b0;
    return D_5ad23b0;
}

inline Object016c7020 &dispPoseNames05ad24d8() /* derived name */
{
    static Object016c7020 D_5ad24d8;
    return D_5ad24d8;
}

/* derived names: the registration of the class "condorA_avoidWall_Instance" under "BhvNodeInstance" (0x6040 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 30 fields, each set on one record and appended to a locked local array under the array's lock, a table of named values filled first where it is empty; then the registry's entry (0x10d9579) */
void FUN_010d5720()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad1ef8) {
        RecordList002033c0 fields;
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
        Object016c7020 &disableFlag = disableFlagNames05ad1f10();
        if (disableFlag.size() == 0) {
            disableFlag.set(Name("Stoop"), 0, 0, 0);
            disableFlag.set(Name("AvoidWall"), 1, 0, 0);
            disableFlag.set(Name("PointOnHead"), 2, 0, 0);
            disableFlag.set(Name("DispColliWarning"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlag, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &disp2D = disp2DNames05ad2038();
        if (disp2D.size() == 0) {
            disp2D.set(Name("InternalParam"), 0, 0, 0);
            disp2D.set(Name("AvoidNeckMap"), 1, 0, 0);
            disp2D.set(Name("AvoidParam"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2D, Name("Disp2D", false), 0x1c4);
        fields.push(field);
        Object016c7020 &dispStoop = dispStoopNames05ad2160();
        if (dispStoop.size() == 0) {
            dispStoop.set(Name("HeightGuide"), 0, 0, 0);
            dispStoop.set(Name("SearchSphere"), 1, 0, 0);
            dispStoop.set(Name("SearchResult"), 2, 0, 0);
            dispStoop.set(Name("ColliSphere"), 3, 0, 0);
            dispStoop.set(Name("ControlPoint"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispStoop, Name("DispStoop", false), 0x1c8);
        fields.push(field);
        Object016c7020 &dispAvoidNeckSensor = dispAvoidNeckSensorNames05ad2288();
        if (dispAvoidNeckSensor.size() == 0) {
            dispAvoidNeckSensor.set(Name("Sensor"), 0, 0, 0);
            dispAvoidNeckSensor.set(Name("SubSensor"), 1, 0, 0);
            dispAvoidNeckSensor.set(Name("ClampGauge"), 2, 0, 0);
            dispAvoidNeckSensor.set(Name("ClampVolume"), 3, 0, 0);
            dispAvoidNeckSensor.set(Name("SearchVolume"), 4, 0, 0);
            dispAvoidNeckSensor.set(Name("NeckSupport"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispAvoidNeckSensor, Name("DispAvoidNeckSensor", false), 0x1cc);
        fields.push(field);
        Object016c7020 &dispPointOnHead = dispPointOnHeadNames05ad23b0();
        if (dispPointOnHead.size() == 0) {
            dispPointOnHead.set(Name("SearchAround"), 0, 0, 0);
            dispPointOnHead.set(Name("Axis"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPointOnHead, Name("DispPointOnHead", false), 0x1d0);
        fields.push(field);
        Object016c7020 &dispPose = dispPoseNames05ad24d8();
        if (dispPose.size() == 0) {
            dispPose.set(Name("NeckRig"), 0, 0, 0);
            dispPose.set(Name("NeckPose"), 1, 0, 0);
            dispPose.set(Name("TrunkRig"), 2, 0, 0);
            dispPose.set(Name("FootRig"), 3, 0, 0);
            dispPose.set(Name("FootPose"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPose, Name("DispPose", false), 0x1d4);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_avoid_neck_clamp_vol_u", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("_disp_avoid_neck_clamp_vol_v", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_ceiling_margin", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pose_offset_pitch_up", false), noTypeName(), 0x1e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_pose_offset_pitch_down", false), noTypeName(), 0x1e8);
        fields.push(field);
        field.set(0x0, 0x0, Name("_overwrite_avoid_clamp_len", false), noTypeName(), 0x1ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_front_min", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_front_max", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_side_min", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_side_max", false), noTypeName(), 0x1fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_up_min", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_up_max", false), noTypeName(), 0x204);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_down_min", false), noTypeName(), 0x208);
        fields.push(field);
        field.set(0x4, 0x0, Name("_debug_avoid_down_max", false), noTypeName(), 0x20c);
        fields.push(field);
        fields.lock.unlock();
        D_5ad1ef8 =
            FUN_00cbb0e0(D_5945a38, condorAAvoidWallInstanceName(), bhvNodeInstanceName().index,
                         0x6040, &fields, 0x100, FUN_010d55c0, FUN_010d5710, 0, 4);
    }
    D_16dc090 = saved;
}
