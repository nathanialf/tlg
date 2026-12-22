/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_011fc1c0.cpp, leaf_011fc310.cpp, leaf_011f72a0.cpp, leaf_011f73f0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_011fc1c0(void *, const Name &name);
void FUN_011fc310(Object00cb65f0 *object);
Object016b9108 *FUN_011f72a0(void *, const Name &name);
void FUN_011f73f0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of soldierA_choice, soldierA_choice_Instance */
extern Type00503fb0 *D_5ad7590; /* derived name */
extern Type00503fb0 *D_5ad7588; /* derived name */

/* derived names: guarded name statics (0x5823280 (guard 0x5823278), 0x5ad75c8 (guard 0x5ad75c0),
 * 0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad75a0
 * (guard 0x5ad7598), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800
 * */
inline const Name &paramchoiceName() /* derived name */
{
    static Name D_5823280("Param_choice", false);
    return D_5823280;
}

inline const Name &soldierAchoiceName() /* derived name */
{
    static Name D_5ad75c8("soldierA_choice", false);
    return D_5ad75c8;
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

inline const Name &soldierAchoiceInstanceName() /* derived name */
{
    static Name D_5ad75a0("soldierA_choice_Instance", false);
    return D_5ad75a0;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the registration of the class "soldierA_choice" under "BhvNode" (0x30 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Params" at +0x28 (kind 0xc); then the registry's entry (0x11fdb75) */
/* derived names: the registration of the class "soldierA_choice_Instance" under "BhvNodeInstance"
 * (0x300 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local
 * array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0); "sys_debug_tty_out" at
 * +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0); "sys_dbg_dsp_bfre_out" at +0x1a0
 * (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0); "sys_dbg_dsp_aftr_out" at +0x1a8 (kind
 * 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0); "exec_type" at +0x1b0 (kind 0x0, flags 0x2);
 * "actvflag" at +0x1b4 (kind 0x0, flags 0x2); "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4);
 * "testFlag" at +0x1c0 (kind 0x0); "dispCollisionMeshR" at +0x1c4 (kind 0x0); "dispCollisionMeshL"
 * at +0x1c8 (kind 0x0); "blendChoiceStage" at +0x1cc (kind 0x4); "blendChoiceBeforeStage" at +0x1d0
 * (kind 0x4); "enableBeforePhysicsReachHand" at +0x1d4 (kind 0x0);
 * "enableBeforePhysicsReachHandInfluence" at +0x1d8 (kind 0x0); "beforePhysicsRootRotationRatio" at
 * +0x1dc (kind 0x4); "beforePhysicsSpineRotationRatio" at +0x1e0 (kind 0x4);
 * "beforePhysicsSpine1RotationRatio" at +0x1e4 (kind 0x4); "beforePhysicsSpine2RotationRatio" at
 * +0x1e8 (kind 0x4); "beforePhysicsSpine3RotationRatio" at +0x1ec (kind 0x4);
 * "strokeHandNearestSearchAngle" at +0x1f0 (kind 0x4); "strokeHandAttrDebugDisp" at +0x1f4 (kind
 * 0x0); "standEdgeSimulation" at +0x1f8 (kind 0x0); "standEdgeDrawCollision" at +0x1fc (kind 0x0);
 * "standEdgeDrawSegment" at +0x200 (kind 0x0); "handrailDrawCollision" at +0x204 (kind 0x0);
 * "touchWallTest" at +0x208 (kind 0x0); "touchWallForceDebugDisp" at +0x20c (kind 0x0);
 * "capturePredictionClip" at +0x210 (kind 0xa); "capturePredictionFrame" at +0x214 (kind 0x0); then
 * the registry's entry (0x1200f37) */
/* derived name: the registrations of "soldierA_choice", "soldierA_choice_Instance", in this order, each its own block */
void FUN_011fd750()
{
    {
        Owner05943280 *saved = D_16dc090;
        if (!saved) {
            saved = D_5943280[0].get();
            D_16dc090 = saved;
        }
        D_16dc090 = D_5943280[2].get();
        if (!D_5ad7590) {
            Array01343a80<Record002033c0> fields;
            Record002033c0 field;
            fields.lock.lock();
            field.set(0xc, 0x0, Name("Params", false), paramchoiceName(), 0x28);
            fields.push(field);
            fields.lock.unlock();
            D_5ad7590 = FUN_00cbb0e0(D_5945a38, soldierAchoiceName(), bhvNodeName().index, 0x30,
                                     &fields, 0x100, FUN_011fc1c0, FUN_011fc310, 0, 4);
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
        if (!D_5ad7588) {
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
            field.set(0x0, 0x0, Name("dispCollisionMeshR", false), noTypeName(), 0x1c4);
            fields.push(field);
            field.set(0x0, 0x0, Name("dispCollisionMeshL", false), noTypeName(), 0x1c8);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendChoiceStage", false), noTypeName(), 0x1cc);
            fields.push(field);
            field.set(0x4, 0x0, Name("blendChoiceBeforeStage", false), noTypeName(), 0x1d0);
            fields.push(field);
            field.set(0x0, 0x0, Name("enableBeforePhysicsReachHand", false), noTypeName(), 0x1d4);
            fields.push(field);
            field.set(0x0, 0x0, Name("enableBeforePhysicsReachHandInfluence", false), noTypeName(),
                      0x1d8);
            fields.push(field);
            field.set(0x4, 0x0, Name("beforePhysicsRootRotationRatio", false), noTypeName(), 0x1dc);
            fields.push(field);
            field.set(0x4, 0x0, Name("beforePhysicsSpineRotationRatio", false), noTypeName(),
                      0x1e0);
            fields.push(field);
            field.set(0x4, 0x0, Name("beforePhysicsSpine1RotationRatio", false), noTypeName(),
                      0x1e4);
            fields.push(field);
            field.set(0x4, 0x0, Name("beforePhysicsSpine2RotationRatio", false), noTypeName(),
                      0x1e8);
            fields.push(field);
            field.set(0x4, 0x0, Name("beforePhysicsSpine3RotationRatio", false), noTypeName(),
                      0x1ec);
            fields.push(field);
            field.set(0x4, 0x0, Name("strokeHandNearestSearchAngle", false), noTypeName(), 0x1f0);
            fields.push(field);
            field.set(0x0, 0x0, Name("strokeHandAttrDebugDisp", false), noTypeName(), 0x1f4);
            fields.push(field);
            field.set(0x0, 0x0, Name("standEdgeSimulation", false), noTypeName(), 0x1f8);
            fields.push(field);
            field.set(0x0, 0x0, Name("standEdgeDrawCollision", false), noTypeName(), 0x1fc);
            fields.push(field);
            field.set(0x0, 0x0, Name("standEdgeDrawSegment", false), noTypeName(), 0x200);
            fields.push(field);
            field.set(0x0, 0x0, Name("handrailDrawCollision", false), noTypeName(), 0x204);
            fields.push(field);
            field.set(0x0, 0x0, Name("touchWallTest", false), noTypeName(), 0x208);
            fields.push(field);
            field.set(0x0, 0x0, Name("touchWallForceDebugDisp", false), noTypeName(), 0x20c);
            fields.push(field);
            field.set(0xa, 0x0, Name("capturePredictionClip", false), noTypeName(), 0x210);
            fields.push(field);
            field.set(0x0, 0x0, Name("capturePredictionFrame", false), noTypeName(), 0x214);
            fields.push(field);
            fields.lock.unlock();
            D_5ad7588 =
                FUN_00cbb0e0(D_5945a38, soldierAchoiceInstanceName(), bhvNodeInstanceName().index,
                             0x300, &fields, 0x100, FUN_011f72a0, FUN_011f73f0, 0, 4);
        }
        D_16dc090 = saved;
    }
}
