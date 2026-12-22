/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_01180090.cpp, leaf_011801e0.cpp, leaf_01175300.cpp, leaf_01175450.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_01180090(void *, const Name &name);
void FUN_011801e0(Object00cb65f0 *object);
Object016b9108 *FUN_01175300(void *, const Name &name);
void FUN_01175450(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of condorA_movementControl, condorA_movementControl_Instance */
extern Type00503fb0 *D_5ad4c70; /* derived name */
extern Type00503fb0 *D_5ad4c68; /* derived name */

/* derived names: guarded name statics (0x5ad5398 (guard 0x5ad5390), 0x57fbff0 (guard 0x57fbfe8),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad5370 (guard 0x5ad5368), 0x57fd350
 * (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
inline const Name &condorAmovementControlName() /* derived name */
{
    static Name D_5ad5398("condorA_movementControl", false);
    return D_5ad5398;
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

inline const Name &condorAmovementControlInstanceName() /* derived name */
{
    static Name D_5ad5370("condorA_movementControl_Instance", false);
    return D_5ad5370;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the named values of "disableFlag", "dispFootId", "disp2D", "dispPath",
 * "dispFootParam", "dispPose": guarded static tables (0x5ad4c80, guard 0x5ad4c78, vtable 0x16c7020;
 * 0x5ad4da8, guard 0x5ad4da0, vtable 0x16c7020; 0x5ad4ed0, guard 0x5ad4ec8, vtable 0x16c7020;
 * 0x5ad4ff8, guard 0x5ad4ff0, vtable 0x16c7020; 0x5ad5120, guard 0x5ad5118, vtable 0x16c7020;
 * 0x5ad5248, guard 0x5ad5240, vtable 0x16c7020; each registered with its destructor through
 * __cxa_atexit) */
inline Object016c7020 &disableFlagNames05ad4c80() /* derived name */
{
    static Object016c7020 D_5ad4c80;
    return D_5ad4c80;
}

inline Object016c7020 &dispFootIdNames05ad4da8() /* derived name */
{
    static Object016c7020 D_5ad4da8;
    return D_5ad4da8;
}

inline Object016c7020 &disp2DNames05ad4ed0() /* derived name */
{
    static Object016c7020 D_5ad4ed0;
    return D_5ad4ed0;
}

inline Object016c7020 &dispPathNames05ad4ff8() /* derived name */
{
    static Object016c7020 D_5ad4ff8;
    return D_5ad4ff8;
}

inline Object016c7020 &dispFootParamNames05ad5120() /* derived name */
{
    static Object016c7020 D_5ad5120;
    return D_5ad5120;
}

inline Object016c7020 &dispPoseNames05ad5248() /* derived name */
{
    static Object016c7020 D_5ad5248;
    return D_5ad5248;
}

/* derived names: the registration of the class "condorA_movementControl" under "BhvNode" (0x28
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x11815e5) */
/* derived names: the registration of the class "condorA_movementControl_Instance" under
 * "BhvNodeInstance" (0x1cf0 bytes), once, on the heap of the table's third owner (the thread's heap
 * switched and put back in line, as FUN_00d457d0): its fields, each set on one record and appended
 * to a locked local array under the array's lock: "sys_debug_disp" at +0x194 (kind 0x0);
 * "sys_debug_tty_out" at +0x198 (kind 0x0); "sys_dbg_dsp_bfre_in" at +0x19c (kind 0x0);
 * "sys_dbg_dsp_bfre_out" at +0x1a0 (kind 0x0); "sys_dbg_dsp_aftr_in" at +0x1a4 (kind 0x0);
 * "sys_dbg_dsp_aftr_out" at +0x1a8 (kind 0x0); "sys_dbg_bypass_slot" at +0x1ac (kind 0x0);
 * "exec_type" at +0x1b0 (kind 0x0, flags 0x2); "actvflag" at +0x1b4 (kind 0x0, flags 0x2);
 * "pa_var_ext" at +0x1b8 (kind 0xc, flags 0x4); "DisableFlag" at +0x1c0 (kind 0x1), on the table
 * disableFlagNames05ad4c80; "DispFootId" at +0x1c4 (kind 0x1), on the table
 * dispFootIdNames05ad4da8; "Disp2D" at +0x1c8 (kind 0x1), on the table disp2DNames05ad4ed0;
 * "DispPath" at +0x1cc (kind 0x1), on the table dispPathNames05ad4ff8; "DispFootParam" at +0x1d0
 * (kind 0x1), on the table dispFootParamNames05ad5120; "DispPose" at +0x1d4 (kind 0x1), on the
 * table dispPoseNames05ad5248; then the registry's entry (0x1183eb7) */
/* derived name: the registrations of "condorA_movementControl", "condorA_movementControl_Instance",
 * in this order, all written in this body: the base keeps each in line, which a separate inline
 * function does not get */
void FUN_01181360()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad4c70) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5ad4c70 = FUN_00cbb0e0(D_5945a38, condorAmovementControlName(), bhvNodeName().index, 0x28,
                                 &fields, 0x100, FUN_01180090, FUN_011801e0, 0, 4);
    }
    D_16dc090 = saved;

    saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad4c68) {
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
        Object016c7020 &disableFlagTable = disableFlagNames05ad4c80();
        if (disableFlagTable.size() == 0) {
            disableFlagTable.set(Name("TransitProc"), 0, 0, 0);
            disableFlagTable.set(Name("PoseArrangeInFreemove"), 1, 0, 0);
            disableFlagTable.set(Name("AffectPathCOG"), 2, 0, 0);
            disableFlagTable.set(Name("MovmenentInertia"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlagTable, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &dispFootIdTable = dispFootIdNames05ad4da8();
        if (dispFootIdTable.size() == 0) {
            dispFootIdTable.set(Name("FL"), 0, 0, 0);
            dispFootIdTable.set(Name("FR"), 1, 0, 0);
            dispFootIdTable.set(Name("HL"), 2, 0, 0);
            dispFootIdTable.set(Name("HR"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFootIdTable, Name("DispFootId", false), 0x1c4);
        fields.push(field);
        Object016c7020 &disp2DTable = disp2DNames05ad4ed0();
        if (disp2DTable.size() == 0) {
            disp2DTable.set(Name("Internal"), 0, 0, 0);
            disp2DTable.set(Name("LocalControlPoint"), 1, 0, 0);
            disp2DTable.set(Name("TrunkTuner"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2DTable, Name("Disp2D", false), 0x1c8);
        fields.push(field);
        Object016c7020 &dispPathTable = dispPathNames05ad4ff8();
        if (dispPathTable.size() == 0) {
            dispPathTable.set(Name("Input"), 0, 0, 0);
            dispPathTable.set(Name("CenterOfGravity"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPathTable, Name("DispPath", false), 0x1cc);
        fields.push(field);
        Object016c7020 &dispFootParamTable = dispFootParamNames05ad5120();
        if (dispFootParamTable.size() == 0) {
            dispFootParamTable.set(Name("Phase"), 0, 0, 0);
            dispFootParamTable.set(Name("PredictPoint"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFootParamTable, Name("DispFootParam", false), 0x1d0);
        fields.push(field);
        Object016c7020 &dispPoseTable = dispPoseNames05ad5248();
        if (dispPoseTable.size() == 0) {
            dispPoseTable.set(Name("TrunkRig"), 0, 0, 0);
            dispPoseTable.set(Name("TrunkPose"), 1, 0, 0);
            dispPoseTable.set(Name("ForeFootRig"), 2, 0, 0);
            dispPoseTable.set(Name("ForeFootPose"), 3, 0, 0);
            dispPoseTable.set(Name("HindFootRig"), 4, 0, 0);
            dispPoseTable.set(Name("HindFootPose"), 5, 0, 0);
            dispPoseTable.set(Name("TrunkRigTrack"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPoseTable, Name("DispPose", false), 0x1d4);
        fields.push(field);
        fields.lock.unlock();
        D_5ad4c68 = FUN_00cbb0e0(D_5945a38, condorAmovementControlInstanceName(),
                                 bhvNodeInstanceName().index, 0x1cf0, &fields, 0x100, FUN_01175300,
                                 FUN_01175450, 0, 4);
    }
    D_16dc090 = saved;
}
