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
Object016b9108 *FUN_012cfd00(void *, const Name &name);
void FUN_012cfe50(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of condor_lw_A_animFing_Instance */
extern Type00503fb0 *D_5ad98e8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57dbf38 (guard 0x57dbf30), 0x5ad9da0 (guard 0x5ad9d98), 0x57fd350 (guard 0x57fd348)), each registered with Name's destructor 0x1331800 */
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

inline const Name &condorLwAAnimFingInstanceName() /* derived name */
{
    static Name D_5ad9da0("condor_lw_A_animFing_Instance", false);
    return D_5ad9da0;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

/* derived names: the tables of named values of the kind 1 fields, guarded statics (0x5ad9900, 0x5ad9a28, 0x5ad9b50, 0x5ad9c78; the guard 8 bytes ahead of each; vtable 0x16c7030), each registered with the destructor 0x1331ee0 */

inline Object016c7020 &disableFlagNames05ad9900() /* derived name */
{
    static Object016c7020 D_5ad9900;
    return D_5ad9900;
}

inline Object016c7020 &dispFootIdNames05ad9a28() /* derived name */
{
    static Object016c7020 D_5ad9a28;
    return D_5ad9a28;
}

inline Object016c7020 &disp2DNames05ad9b50() /* derived name */
{
    static Object016c7020 D_5ad9b50;
    return D_5ad9b50;
}

inline Object016c7020 &disp3DNames05ad9c78() /* derived name */
{
    static Object016c7020 D_5ad9c78;
    return D_5ad9c78;
}

/* derived names: the registration of the class "condor_lw_A_animFing_Instance" under "BhvNodeInstance" (0x3cb0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0): its 17 fields, each set on one record and appended to a locked local array under the array's lock, a table of named values filled first where it is empty; then the registry's entry (0x12d2487) */
void FUN_012cfe60()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5ad98e8) {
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
        Object016c7020 &disableFlag = disableFlagNames05ad9900();
        if (disableFlag.size() == 0) {
            disableFlag.set(Name("Contact"), 0, 0, 0);
            disableFlag.set(Name("Asv"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disableFlag, Name("DisableFlag", false), 0x1c0);
        fields.push(field);
        Object016c7020 &dispFootId = dispFootIdNames05ad9a28();
        if (dispFootId.size() == 0) {
            dispFootId.set(Name("FL"), 0, 0, 0);
            dispFootId.set(Name("FR"), 1, 0, 0);
            dispFootId.set(Name("HL"), 2, 0, 0);
            dispFootId.set(Name("HR"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFootId, Name("DispFootId", false), 0x1c4);
        fields.push(field);
        Object016c7020 &disp2D = disp2DNames05ad9b50();
        if (disp2D.size() == 0) {
            disp2D.set(Name("AnimInput"), 0, 0, 0);
            disp2D.set(Name("FootParam"), 1, 0, 0);
            disp2D.set(Name("FingParam"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp2D, Name("Disp2D", false), 0x1c8);
        fields.push(field);
        Object016c7020 &disp3D = disp3DNames05ad9c78();
        if (disp3D.size() == 0) {
            disp3D.set(Name("Pose"), 0, 0, 0);
            disp3D.set(Name("ContactAxis"), 1, 0, 0);
            disp3D.set(Name("PredictInput"), 2, 0, 0);
            disp3D.set(Name("RayCast"), 3, 0, 0);
            disp3D.set(Name("ContactPlane"), 4, 0, 0);
            disp3D.set(Name("FootRig"), 5, 0, 0);
            disp3D.set(Name("DetailPlane"), 6, 0, 0);
            disp3D.set(Name("RayCastAsv"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &disp3D, Name("Disp3D", false), 0x1cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("_virtual_foot_open_scale", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("_virtual_foot_close_scale_predict", false), noTypeName(), 0x1d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("_virtual_foot_close_scale_pin", false), noTypeName(), 0x1d8);
        fields.push(field);
        fields.lock.unlock();
        D_5ad98e8 =
            FUN_00cbb0e0(D_5945a38, condorLwAAnimFingInstanceName(), bhvNodeInstanceName().index,
                         0x3cb0, &fields, 0x100, FUN_012cfd00, FUN_012cfe50, 0, 4);
    }
    D_16dc090 = saved;
}
