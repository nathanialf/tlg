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
Object016b9108 *FUN_011b8bc0(void *, const Name &name);
void FUN_011b8d10(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of condorA_revisePose_Instance */
extern Type00503fb0 *D_5ad6398; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad6978 (guard 0x5ad6970), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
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

inline const Name &condorARevisePoseInstanceName() /* derived name */
{
    static Name D_5ad6978("condorA_revisePose_Instance", false);
    return D_5ad6978;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the tables of named values of the kind 1 fields, guarded statics (0x5ad63b0, 0x5ad64d8, 0x5ad6600, 0x5ad6728, 0x5ad6850; the guard 8 bytes ahead of each; vtable 0x16c7030), each registered with the destructor 0x1331ee0 */

inline Object016c7020 &disableFlagNames05ad63b0() /* derived name */
{
    static Object016c7020 D_5ad63b0;
    return D_5ad63b0;
}

inline Object016c7020 &flagSideNames05ad64d8() /* derived name */
{
    static Object016c7020 D_5ad64d8;
    return D_5ad64d8;
}

inline Object016c7020 &disp2DNames05ad6600() /* derived name */
{
    static Object016c7020 D_5ad6600;
    return D_5ad6600;
}

inline Object016c7020 &dispPoseNames05ad6728() /* derived name */
{
    static Object016c7020 D_5ad6728;
    return D_5ad6728;
}

inline Object016c7020 &dispWingNames05ad6850() /* derived name */
{
    static Object016c7020 D_5ad6850;
    return D_5ad6850;
}

/* derived names: the registration of the class "condorA_revisePose_Instance" under "BhvNodeInstance" (0x10c0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 36 fields, each set on one record and appended to a locked local array under the array's lock, a table of named values filled first where it is empty; then the registry's entry (0x11bd01b) */
void FUN_011b8d20()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad6398) {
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
        Object016c7020 &disableFlag = disableFlagNames05ad63b0();
        if (disableFlag.size() == 0) {
            disableFlag.set(Name("ReviseForeFoot"), 0, 0, 0);
            disableFlag.set(Name("ReviseHindFoot"), 1, 0, 0);
            disableFlag.set(Name("ReviseWing"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlag, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &flagSide = flagSideNames05ad64d8();
        if (flagSide.size() == 0) {
            flagSide.set(Name("Left"), 0, 0, 0);
            flagSide.set(Name("Right"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagSide, Name("FlagSide", false), 0x1c4);
        fields.push(field);
        Object016c7020 &disp2D = disp2DNames05ad6600();
        if (disp2D.size() == 0) {
            disp2D.set(Name("SlotParams"), 0, 0, 0);
            disp2D.set(Name("PhysicsInterpParam"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2D, Name("Disp2D", false), 0x1c8);
        fields.push(field);
        Object016c7020 &dispPose = dispPoseNames05ad6728();
        if (dispPose.size() == 0) {
            dispPose.set(Name("NeckPose"), 0, 0, 0);
            dispPose.set(Name("ForeFootRig"), 1, 0, 0);
            dispPose.set(Name("ForeFootPose"), 2, 0, 0);
            dispPose.set(Name("ForeFootSphere"), 3, 0, 0);
            dispPose.set(Name("HindFootRig"), 4, 0, 0);
            dispPose.set(Name("HindFootPose"), 5, 0, 0);
            dispPose.set(Name("HindFootSphere"), 6, 0, 0);
            dispPose.set(Name("WingPose"), 7, 0, 0);
            dispPose.set(Name("PhysEffFallOff"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispPose, Name("DispPose", false), 0x1cc);
        fields.push(field);
        Object016c7020 &dispWing = dispWingNames05ad6850();
        if (dispWing.size() == 0) {
            dispWing.set(Name("AvoidSphere"), 0, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispWing, Name("DispWing", false), 0x1d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("_sphere_offset_FL", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_sphere_radius_FL", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("_sphere_offset_FR", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x4, 0x0, Name("_sphere_radius_FR", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x4, 0x0, Name("_fore_footbase_relax_angD_clamp", false), noTypeName(), 0x214);
        fields.push(field);
        field.set(0x4, 0x0, Name("_fore_footbase_relax_angD_max", false), noTypeName(), 0x218);
        fields.push(field);
        field.set(0x4, 0x0, Name("_fore_footbase_relax_ydown", false), noTypeName(), 0x21c);
        fields.push(field);
        field.set(0x7, 0x0, Name("_sphere_offset_HL", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x4, 0x0, Name("_sphere_radius_HL", false), noTypeName(), 0x230);
        fields.push(field);
        field.set(0x7, 0x0, Name("_sphere_offset_HR", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x4, 0x0, Name("_sphere_radius_HR", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("_hind_footbase_relax_angD_clamp", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("_hind_footbase_relax_angD_max", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("_hind_footbase_relax_ydown", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wing_test_scale", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x7, 0x0, Name("_wing_spine2_sphere_offset", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wing_spine2_sphere_radius", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("_wing_spine3_sphere_offset", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x4, 0x0, Name("_wing_spine3_sphere_radius", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("PhysEffFallOffInRad", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("PhysEffFallOffOutRad", false), noTypeName(), 0x2a8);
        fields.push(field);
        fields.lock.unlock();
        D_5ad6398 =
            FUN_00cbb0e0(D_5945a38, condorARevisePoseInstanceName(), bhvNodeInstanceName().index,
                         0x10c0, &fields, 0x100, FUN_011b8bc0, FUN_011b8d10, 0, 4);
    }
    D_16dc090 = saved;
}
