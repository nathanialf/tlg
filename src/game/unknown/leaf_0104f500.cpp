/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0104c7a0.cpp, leaf_0104c8f0.cpp, leaf_01047c50.cpp, leaf_01047da0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0104c7a0(void *, const Name &name);
void FUN_0104c8f0(Object00cb65f0 *object);
Object016b9108 *FUN_01047c50(void *, const Name &name);
void FUN_01047da0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of boyA_touchWall, boyA_touchWall_Instance */
extern Type00503fb0 *D_5ad05e0; /* derived name */
extern Type00503fb0 *D_5ad05d8; /* derived name */

/* derived names: guarded name statics (0x5823270 (guard 0x5823268), 0x5ad0618 (guard 0x5ad0610),
 * 0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad05f0
 * (guard 0x5ad05e8), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800
 * */
inline const Name &paramtouchWallName() /* derived name */
{
    static Name D_5823270("Param_touchWall", false);
    return D_5823270;
}

inline const Name &boyAtouchWallName() /* derived name */
{
    static Name D_5ad0618("boyA_touchWall", false);
    return D_5ad0618;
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

inline const Name &boyAtouchWallInstanceName() /* derived name */
{
    static Name D_5ad05f0("boyA_touchWall_Instance", false);
    return D_5ad05f0;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the registration of the class "boyA_touchWall" under "BhvNode" (0x30 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Params" at +0x28 (kind 0xc); then the registry's entry (0x104f925) */
/* derived names: the registration of the class "boyA_touchWall_Instance" under "BhvNodeInstance"
 * (0x2c0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "testFlag" at +0x1c0 (kind 0x0); "blendTouchWallBeforeStage" at +0x1c4 (kind 0x4);
 * "blendTouchWallStage" at +0x1c8 (kind 0x4); "ASVScale" at +0x1d0 (kind 0x7); "predictionClipRt"
 * at +0x1e0 (kind 0xa); "predictionClipLf" at +0x1e4 (kind 0xa); "predictionClipWalkRt" at +0x1e8
 * (kind 0xa); "predictionClipWalkLf" at +0x1ec (kind 0xa); "test" at +0x1f0 (kind 0x0);
 * "drawCollisionLine" at +0x1f4 (kind 0x0); "drawSegmentLine" at +0x1f8 (kind 0x0); then the
 * registry's entry (0x1051c7d) */
/* derived name: the registrations of "boyA_touchWall", "boyA_touchWall_Instance", in this order, each its own block */
void FUN_0104f500()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad05e0) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x0, Name("Params", false), paramtouchWallName(), 0x28);
            fields.push(field);
            fields.lock.unlock();
            D_5ad05e0 = FUN_00cbb0e0(D_5945a38, boyAtouchWallName(), bhvNodeName().index, 0x30,
                                     &fields, 0x100, FUN_0104c7a0, FUN_0104c8f0, 0, 4);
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
        if (!D_5ad05d8) {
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
            field.set(0x4, 0x0, Name("blendTouchWallBeforeStage", false), noTypeName(), 0x1c4);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendTouchWallStage", false), noTypeName(), 0x1c8);
            fields.push(field);
            field.set(0x7, 0x0, Name("ASVScale", false), noTypeName(), 0x1d0);
            fields.push(field);
            field.set(0xa, 0x0, Name("predictionClipRt", false), noTypeName(), 0x1e0);
            fields.push(field);
            field.set(0xa, 0x0, Name("predictionClipLf", false), noTypeName(), 0x1e4);
            fields.push(field);
            field.set(0xa, 0x0, Name("predictionClipWalkRt", false), noTypeName(), 0x1e8);
            fields.push(field);
            field.set(0xa, 0x0, Name("predictionClipWalkLf", false), noTypeName(), 0x1ec);
            fields.push(field);
            field.set(0x0, 0x0, Name("test", false), noTypeName(), 0x1f0);
            fields.push(field);
            field.set(0x0, 0x0, Name("drawCollisionLine", false), noTypeName(), 0x1f4);
            fields.push(field);
            field.set(0x0, 0x0, Name("drawSegmentLine", false), noTypeName(), 0x1f8);
            fields.push(field);
            fields.lock.unlock();
            D_5ad05d8 =
                FUN_00cbb0e0(D_5945a38, boyAtouchWallInstanceName(), bhvNodeInstanceName().index,
                             0x2c0, &fields, 0x100, FUN_01047c50, FUN_01047da0, 0, 4);
        }
        D_16dc090 = saved;
    }
}
