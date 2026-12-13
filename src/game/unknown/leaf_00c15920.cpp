/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00c15900.cpp, leaf_00c15910.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c15900(void *, const Name &name);
void FUN_00c15910(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of BaseEditor */
extern Type00503fb0 *D_5937538; /* derived name */

/* derived names: tables defined elsewhere (D_5937540 func_00c18b70.cpp; D_5945e00, a pointer to
 * a table, set by FUN_00cd66d0 at 0xcd6ae7, read at 0xc1800c) */
extern Object016c7020 D_5937540;
extern Object016c7020 *D_5945e00;

/* derived names: guarded name statics (0x5937a50 (guard 0x5937a48)), each registered with Name's destructor 0x1331800 */
inline const Name &baseEditorName() /* derived name */
{
    static Name D_5937a50("BaseEditor", false);
    return D_5937a50;
}

/* derived names: the named values of "flags", "flags2", "editFlags", "drawMode", "profileOpener": guarded static tables (0x5937668, guard 0x5937660, vtable 0x16c7020; 0x5937790, guard 0x5937788, vtable 0x16c7020; 0x59378b8, guard 0x59378b0, vtable 0x16c7020; 0x59379e0, guard 0x59379d8, vtable 0x16c73a8; 0x5937a20, guard 0x5937a18, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames() /* derived name */
{
    static Object016c7020 D_5937668;
    return D_5937668;
}

inline Object016c7020 &flags2Names() /* derived name */
{
    static Object016c7020 D_5937790;
    return D_5937790;
}

inline Object016c7020 &editFlagsNames() /* derived name */
{
    static Object016c7020 D_59378b8;
    return D_59378b8;
}

inline Object016c73a8 &drawModeNames() /* derived name */
{
    static Object016c73a8 D_59379e0;
    return D_59379e0;
}

inline Object016c72e0 &profileOpenerNames() /* derived name */
{
    static Object016c72e0 D_5937a20;
    return D_5937a20;
}

/* derived names: the registration of the class "BaseEditor" under "Object" (0x58 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x30 (kind 0x1, on the table flagsNames); "flags2" at +0x34 (kind 0x1, on the table
 * flags2Names); "iconFlags" at +0x38 (kind 0x1, on the table D_5937540); "editFlags" at +0x3c (kind
 * 0x1, on the table editFlagsNames); "editLedgeFlags" at +0x40 (kind 0x1, on the table D_5945e00);
 * "drawMode" at +0x44 (kind 0x0, on the table drawModeNames); "profileOpener" at +0x48 (kind 0x0,
 * on the table profileOpenerNames); "userdata" at +0x50 (kind 0xc); then the registry's entry
 * (0xc189c8) */
// NONMATCHING: module only: 2793/2796 in the wide mini with leaf_00d0c810.cpp, leaf_0134ae30.cpp
// and leaf_0134a310.cpp, 12866 bytes as the base: the family's post-RA residual (the record's
// names zero store after `mov r13d, 1`)
void FUN_00c15920(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5937538) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("ShowOverlay"), 0, 0, 0);
            flagsTable.set(Name("OutputFrameCounter"), 1, 0, 0);
            flagsTable.set(Name("ShowLightVolumes"), 2, 0, 0);
            flagsTable.set(Name("ShowSelectedLightVolume"), 3, 0, 0);
            flagsTable.set(Name("ShowBoundingBoxes"), 4, 0, 0);
            flagsTable.set(Name("ShowSelectedBoundingBox"), 5, 0, 0);
            flagsTable.set(Name("ShowSkeletons"), 6, 0, 0);
            flagsTable.set(Name("SelectBase"), 7, 0, 0);
            flagsTable.set(Name("ShowGroundPlane"), 8, 0, 0);
            flagsTable.set(Name("DisableSkybox"), 9, 0, 0);
            flagsTable.set(Name("NoCulling"), 10, 2, 0);
            flagsTable.set(Name("FixCulling"), 11, 2, 0);
            flagsTable.set(Name("DisableEditor"), 12, 0, 0);
            flagsTable.set(Name("DisableLuaErrorDialog"), 13, 2, 0);
            flagsTable.set(Name("DumpAllEvents"), 14, 2, 0);
            flagsTable.set(Name("RecursePhysicsObjects"), 15, 0, 0);
            flagsTable.set(Name("ShowRigidBodies"), 16, 0, 0);
            flagsTable.set(Name("ShowSensors"), 17, 0, 0);
            flagsTable.set(Name("ShowCharacterProxies"), 18, 0, 0);
            flagsTable.set(Name("Force30FPS"), 19, 0, 0);
            flagsTable.set(Name("ShowRaycasts"), 20, 0, 0);
            flagsTable.set(Name("ShowConstraints"), 21, 0, 0);
            flagsTable.set(Name("ShowAnimationInfo"), 22, 0, 0);
            flagsTable.set(Name("DisableParticle"), 23, 0, 0);
            flagsTable.set(Name("DisableVSync"), 24, 0, 0);
            flagsTable.set(Name("PhysicsDebugger"), 25, 0, 0);
            flagsTable.set(Name("ShowDecalDebug"), 26, 0, 0);
            flagsTable.set(Name("ShowEnvironment"), 27, 0, 0);
            flagsTable.set(Name("ClampTo20FPS"), 28, 0, 0);
            flagsTable.set(Name("ShowSceneStats"), 29, 0, 0);
            flagsTable.set(Name("ShowSelectedCameraVolume"), 30, 0, 0);
            flagsTable.set(Name("EnableCascadeTest"), 31, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x30);
        fields.push(field);
        Object016c7020 &flags2Table = flags2Names();
        if (flags2Table.size() == 0) {
            flags2Table.set(Name("ShowWarningLog"), 0, 0, 0);
            flags2Table.set(Name("ShowContacts"), 1, 0, 0);
            flags2Table.set(Name("ShowImpulses"), 2, 0, 0);
            flags2Table.set(Name("ShowRagdollSkeletons"), 3, 0, 0);
            flags2Table.set(Name("ShowOccluders"), 4, 0, 0);
            flags2Table.set(Name("ShowLightProbes"), 5, 0, 0);
            flags2Table.set(Name("NoPreloadAllClip"), 6, 0, 0);
            flags2Table.set(Name("NonPreloadBhvExtern"), 7, 0, 0);
            flags2Table.set(Name("ShowConvexShape"), 8, 0, 0);
            flags2Table.set(Name("InstancedMask"), 9, 0, 0);
            flags2Table.set(Name("NoPhysicsDrawOnSelection"), 10, 2, 0);
            flags2Table.set(Name("FullWorldSimulation"), 11, 2, 0);
            flags2Table.set(Name("DisableHotSwap"), 12, 2, 0);
            flags2Table.set(Name("ShowGraphicalFrameCounter"), 13, 0, 0);
            flags2Table.set(Name("PromptResourceConflict"), 14, 2, 0);
            flags2Table.set(Name("EnableTempShishimaiHokan"), 15, 2, 0);
            flags2Table.set(Name("DisableRigidBodySleep"), 16, 2, 0);
            flags2Table.set(Name("EnableJumpAndEntitySelect"), 17, 0, 0);
            flags2Table.set(Name("DisableTextureLoad"), 18, 0, 0);
            flags2Table.set(Name("DrawGuideDebugInfo"), 19, 0, 0);
            flags2Table.set(Name("LuaTickBehindPhysics"), 20, 2, 0);
            flags2Table.set(Name("UsePackedAnimation"), 21, 0, 0);
            flags2Table.set(Name("LogWorldChanges"), 22, 0, 0);
            flags2Table.set(Name("LogWorldChangeCallbacks"), 23, 0, 0);
            flags2Table.set(Name("NoCreateLedgeLink"), 24, 0, 0);
            flags2Table.set(Name("ShowVibrationCurves"), 25, 0, 0);
            flags2Table.set(Name("NewPhysicsStepping_Hard"), 30, 2, 0);
            flags2Table.set(Name("NewPhysicsStepping_Off"), 31, 2, 0);
        }
        field.setNamed(0x1, 0x0, &flags2Table, Name("flags2", false), 0x34);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5937540, Name("iconFlags", false), 0x38);
        fields.push(field);
        Object016c7020 &editFlagsTable = editFlagsNames();
        if (editFlagsTable.size() == 0) {
            editFlagsTable.set(Name("EditLedge"), 0, 0, 0);
            editFlagsTable.set(Name("EditDecal"), 1, 0, 0);
            editFlagsTable.set(Name("EditInstance"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &editFlagsTable, Name("editFlags", false), 0x3c);
        fields.push(field);
        field.setNamed(0x1, 0x0, D_5945e00, Name("editLedgeFlags", false), 0x40);
        fields.push(field);
        Object016c73a8 &drawModeTable = drawModeNames();
        if (drawModeTable.size() == 0) {
            drawModeTable.add(Name("Normal"), 0);
            drawModeTable.add(Name("FilterIcons"), 1);
            drawModeTable.add(Name("WidgetOnly"), 2);
            drawModeTable.add(Name("DisableAll"), 3);
        }
        field.setNamed(0x0, 0x0, &drawModeTable, Name("drawMode", false), 0x44);
        fields.push(field);
        Object016c72e0 &profileOpenerTable = profileOpenerNames();
        if (profileOpenerTable.size() == 0) {
            profileOpenerTable.add(Name("VisualStudio"), 0);
            profileOpenerTable.add(Name("ProgrammersNotepad"), 1);
        }
        field.setNamed(0x0, 0x0, &profileOpenerTable, Name("profileOpener", false), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("userdata", false), D_5949950[0], 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5937538 =
            FUN_00cbb0e0(D_5945a38, baseEditorName(), D_5949950[0].index, 0x58, &fields, flags,
                         create ? create : FUN_00c15900, destroy ? destroy : FUN_00c15910, 0, 2);
    }
    D_16dc090 = saved;
}
