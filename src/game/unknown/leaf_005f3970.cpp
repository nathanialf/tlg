/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_005f3810.cpp, leaf_005f3960.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_005f3810(void *, const Name &name);
void FUN_005f3960(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CameraManager */
extern Type00503fb0 *D_580dfe0; /* derived name */

/* derived names: guarded name statics (0x580e608 (guard 0x580e600), 0x580e618 (guard 0x580e610), 0x57ca868 (guard 0x57ca860), 0x57c9dc8 (guard 0x57c9dc0), 0x57ca858 (guard 0x57ca850), 0x580e628 (guard 0x580e620), 0x57fbeb0 (guard 0x57fbea8), 0x580e638 (guard 0x580e630), 0x580e648 (guard 0x580e640), 0x57ca878 (guard 0x57ca870), 0x580e658 (guard 0x580e650), 0x57c9c48 (guard 0x57c9c40), 0x580e668 (guard 0x580e660), 0x57c93b0 (guard 0x57c93a8)), each registered with Name's destructor 0x1331800 */
inline const Name &cameraName() /* derived name */
{
    static Name D_580e608("Camera", false);
    return D_580e608;
}

inline const Name &baseCameraName() /* derived name */
{
    static Name D_580e618("BaseCamera", false);
    return D_580e618;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &sceneRootName() /* derived name */
{
    static Name D_57ca858("SceneRoot", false);
    return D_57ca858;
}

inline const Name &animationGraphName() /* derived name */
{
    static Name D_580e628("AnimationGraph", false);
    return D_580e628;
}

inline const Name &animationClipName() /* derived name */
{
    static Name D_57fbeb0("AnimationClip", false);
    return D_57fbeb0;
}

inline const Name &animationStateLinkName() /* derived name */
{
    static Name D_580e638("AnimationStateLink", false);
    return D_580e638;
}

inline const Name &soundListenerExtName() /* derived name */
{
    static Name D_580e648("SoundListenerExt", false);
    return D_580e648;
}

inline const Name &gameObjectExtName() /* derived name */
{
    static Name D_57ca878("GameObjectExt", false);
    return D_57ca878;
}

inline const Name &cameraEditorMngrName() /* derived name */
{
    static Name D_580e658("CameraEditorMngr", false);
    return D_580e658;
}

inline const Name &debugGeometryName() /* derived name */
{
    static Name D_57c9c48("DebugGeometry", false);
    return D_57c9c48;
}

inline const Name &cameraManagerName() /* derived name */
{
    static Name D_580e668("CameraManager", false);
    return D_580e668;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

/* derived names: the named values of "cameraType", "status", "command", "load", "dbgFlags", "dispFlags": guarded static tables (0x580dff0, guard 0x580dfe8, vtable 0x16cb078; 0x580e040, guard 0x580e038, vtable 0x16c7020; 0x580e168, guard 0x580e160, vtable 0x16c7020; 0x580e290, guard 0x580e288, vtable 0x16c7020; 0x580e3b8, guard 0x580e3b0, vtable 0x16c7020; 0x580e4e0, guard 0x580e4d8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &cameraTypeNames0580dff0() /* derived name */
{
    static Object016cb078 D_580dff0;
    return D_580dff0;
}

inline Object016c7020 &statusNames0580e040() /* derived name */
{
    static Object016c7020 D_580e040;
    return D_580e040;
}

inline Object016c7020 &commandNames0580e168() /* derived name */
{
    static Object016c7020 D_580e168;
    return D_580e168;
}

inline Object016c7020 &loadNames0580e290() /* derived name */
{
    static Object016c7020 D_580e290;
    return D_580e290;
}

inline Object016c7020 &dbgFlagsNames0580e3b8() /* derived name */
{
    static Object016c7020 D_580e3b8;
    return D_580e3b8;
}

inline Object016c7020 &dispFlagsNames0580e4e0() /* derived name */
{
    static Object016c7020 D_580e4e0;
    return D_580e4e0;
}

/* derived names: the registration of the class "CameraManager" under "Task" (0x1230 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "cameraType" at +0x18c (kind 0x0, flags 0x3, on the table cameraTypeNames); "status" at +0x194
 * (kind 0x1, flags 0x3, on the table statusNames); "command" at +0x198 (kind 0x1, flags 0x2, on the
 * table commandNames); "load" at +0x19c (kind 0x1, flags 0x2, on the table loadNames); "camera" at
 * +0x98 (kind 0xc, flags 0x2); "defaultCamera" at +0xa0 (kind 0xc, flags 0x2); "gameCamera" at
 * +0x1a0 (kind 0xc, flags 0x2); "followCamera" at +0x1a8 (kind 0xc, flags 0x2); "fixCamera" at
 * +0x1b0 (kind 0xc, flags 0x2); "pointingCamera" at +0x1b8 (kind 0xc, flags 0x2); "animationCamera"
 * at +0x1c0 (kind 0xc, flags 0x2); "trackingTarget" at +0x230 (kind 0xc, flags 0x2); "trackingDist"
 * at +0x260 (kind 0x4, flags 0x2); "sysDof" at +0x270 (kind 0x7, flags 0x2); "sysBop" at +0x280
 * (kind 0x7, flags 0x2); "sysBlurScale" at +0x290 (kind 0x4, flags 0x2); "animeObj" at +0x298 (kind
 * 0xc, flags 0x2); "animeGraphSingle" at +0x2a0 (kind 0xc, flags 0x2); "animeGraph" at +0x2b0 (kind
 * 0xc, flags 0x2); "animeFov" at +0x2d0 (kind 0x4, flags 0x2); "animeBop" at +0x2d4 (kind 0x4,
 * flags 0x2); "animeNoInterpolate" at +0x2d8 (kind 0x4, flags 0x2); "animeDof" at +0x2e0 (kind 0x7,
 * flags 0x2); "animeUserData" at +0x710 (kind 0xa, flags 0x2); "animeCmd" at +0x714 (kind 0xa,
 * flags 0x2); "animeClip_play" at +0x720 (kind 0xc, flags 0x20006); "animeLink_playToNext" at
 * +0x728 (kind 0xc, flags 0x20006); "animeLink_playToEnd" at +0x730 (kind 0xc, flags 0x20006);
 * "animeClip_play2" at +0x7b0 (kind 0xc, flags 0x20006); "animeLink_play2ToNext" at +0x7b8 (kind
 * 0xc, flags 0x20006); "animeLink_play2ToEnd" at +0x7c0 (kind 0xc, flags 0x20006);
 * "animeClip_play3" at +0x840 (kind 0xc, flags 0x20006); "animeLink_play3ToNext" at +0x848 (kind
 * 0xc, flags 0x20006); "animeLink_play3ToEnd" at +0x850 (kind 0xc, flags 0x20006); "animeClip_end"
 * at +0x8d0 (kind 0xc, flags 0x20006); "shakeGraphOrg" at +0x970 (kind 0xc, flags 0x2);
 * "shakeAnimeList" at +0xd98 (kind 0xc, flags 0x10002); "shakeObjs" at +0xdb0 (kind 0xc, flags
 * 0x10002); "shakePos" at +0xdd0 (kind 0x7, flags 0x2); "shakeRot" at +0xde0 (kind 0x7, flags
 * 0x22); "shakeVelocity" at +0xdf0 (kind 0x4, flags 0x2); "shakeBlurScale" at +0xdf4 (kind 0x4,
 * flags 0x2); "shakeBlurCt" at +0xdf8 (kind 0x1, flags 0x2); "soundListenerExt" at +0xff8 (kind
 * 0xc, flags 0x2); "soundVolumeExt" at +0x1000 (kind 0xc, flags 0x2); "fadeRatio" at +0x1008 (kind
 * 0x4, flags 0x2); "curves" at +0x1020 (kind 0xc, flags 0x10002); "markers" at +0x1210 (kind 0xa,
 * flags 0x10002); "scriptCmd" at +0x1050 (kind 0xa, flags 0x10002); "footRagdollList" at +0x1068
 * (kind 0xa, flags 0x10002); "Boy_normalStates" at +0x1080 (kind 0xa, flags 0x10002);
 * "Boy_additiveStates" at +0x1098 (kind 0xa, flags 0x10002); "Boy_partialStates" at +0x10b0 (kind
 * 0xa, flags 0x10002); "Trico_normalStates" at +0x10c8 (kind 0xa, flags 0x10002);
 * "Trico_additiveStates" at +0x10e0 (kind 0xa, flags 0x10002); "Trico_partialStates" at +0x10f8
 * (kind 0xa, flags 0x10002); "envCheckerPos" at +0x1150 (kind 0x7, flags 0x2); "editorMngr" at
 * +0x1118 (kind 0xc, flags 0x2); "isDebugMove" at +0x1110 (kind 0x0, flags 0x2); "dbgGeom_Z" at
 * +0x1120 (kind 0xc, flags 0x2); "dbgGeom_NoZ" at +0x1128 (kind 0xc, flags 0x2); "dbgFlags" at
 * +0x1130 (kind 0x1, flags 0x2, on the table dbgFlagsNames); "dispFlags" at +0x1134 (kind 0x1,
 * flags 0x2, on the table dispFlagsNames); "dbgInputPitch" at +0x1138 (kind 0x4, flags 0x2);
 * "dbgInputYaw" at +0x113c (kind 0x4, flags 0x2); then the registry's entry (0x5faf72) */
// NONMATCHING: module only: 6344/6347 in the wide mini with leaf_00d0c810.cpp and
// leaf_013586b0.cpp, 30626 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_005f3970()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_580dfe0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &cameraTypeTable = cameraTypeNames0580dff0();
        if (cameraTypeTable.size() == 0) {
            cameraTypeTable.add(Name("Game"), 0);
            cameraTypeTable.add(Name("Follow"), 1);
            cameraTypeTable.add(Name("Fix"), 2);
            cameraTypeTable.add(Name("Pointing"), 3);
            cameraTypeTable.add(Name("Animation"), 4);
            cameraTypeTable.add(Name("Default"), 5);
        }
        Object016c7020 &statusTable = statusNames0580e040();
        if (statusTable.size() == 0) {
            statusTable.set(Name("FirstTick"), 0, 0, 0);
            statusTable.set(Name("PlayingAnime"), 1, 0, 0);
            statusTable.set(Name("NextAnime"), 2, 0, 0);
            statusTable.set(Name("Fade"), 3, 0, 0);
            statusTable.set(Name("Shake"), 4, 0, 0);
        }
        Object016c7020 &commandTable = commandNames0580e168();
        if (commandTable.size() == 0)
            commandTable.set(Name("CancelAnime"), 0, 0, 0);
        Object016c7020 &loadTable = loadNames0580e290();
        if (loadTable.size() == 0)
            loadTable.set(Name("PostEff"), 0, 0, 0);
        Object016c7020 &dbgFlagsTable = dbgFlagsNames0580e3b8();
        if (dbgFlagsTable.size() == 0) {
            dbgFlagsTable.set(Name("DefaultView"), 0, 0, 0);
            dbgFlagsTable.set(Name("DisableAnime"), 1, 0, 0);
            dbgFlagsTable.set(Name("DisableShake"), 2, 0, 0);
            dbgFlagsTable.set(Name("EngineDeltaTime"), 3, 0, 0);
            dbgFlagsTable.set(Name("AnimeCancel"), 4, 0, 0);
            dbgFlagsTable.set(Name("RefRoot"), 5, 0, 0);
            dbgFlagsTable.set(Name("DebugPostEff"), 6, 0, 0);
            dbgFlagsTable.set(Name("FadeOff"), 7, 0, 0);
            dbgFlagsTable.set(Name("VirtualInput"), 8, 0, 0);
            dbgFlagsTable.set(Name("SuspendGameCamera"), 9, 0, 0);
            dbgFlagsTable.set(Name("SuspendApply"), 10, 0, 0);
        }
        Object016c7020 &dispFlagsTable = dispFlagsNames0580e4e0();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("VisibleRange"), 0, 0, 0);
            dispFlagsTable.set(Name("ShakeVolume"), 1, 0, 0);
            dispFlagsTable.set(Name("EnvChecker"), 2, 0, 0);
        }
        field.setNamed(0x0, 0x3, &cameraTypeTable, Name("cameraType", false), 0x18c);
        fields.push(field);
        field.setNamed(0x1, 0x3, &statusTable, Name("status", false), 0x194);
        fields.push(field);
        field.setNamed(0x1, 0x2, &commandTable, Name("command", false), 0x198);
        fields.push(field);
        field.setNamed(0x1, 0x2, &loadTable, Name("load", false), 0x19c);
        fields.push(field);
        field.set(0xc, 0x2, Name("camera", false), cameraName(), 0x98);
        fields.push(field);
        field.set(0xc, 0x2, Name("defaultCamera", false), cameraName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x2, Name("gameCamera", false), baseCameraName(), 0x1a0);
        fields.push(field);
        field.set(0xc, 0x2, Name("followCamera", false), baseCameraName(), 0x1a8);
        fields.push(field);
        field.set(0xc, 0x2, Name("fixCamera", false), baseCameraName(), 0x1b0);
        fields.push(field);
        field.set(0xc, 0x2, Name("pointingCamera", false), baseCameraName(), 0x1b8);
        fields.push(field);
        field.set(0xc, 0x2, Name("animationCamera", false), baseCameraName(), 0x1c0);
        fields.push(field);
        field.set(0xc, 0x2, Name("trackingTarget", false), entityName(), 0x230);
        fields.push(field);
        field.set(0x4, 0x2, Name("trackingDist", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x7, 0x2, Name("sysDof", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x7, 0x2, Name("sysBop", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x4, 0x2, Name("sysBlurScale", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeObj", false), sceneRootName(), 0x298);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeGraphSingle", false), animationGraphName(), 0x2a0);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeGraph", false), animationGraphName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x2, Name("animeFov", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x2, Name("animeBop", false), noTypeName(), 0x2d4);
        fields.push(field);
        field.set(0x4, 0x2, Name("animeNoInterpolate", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0x7, 0x2, Name("animeDof", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0xa, 0x2, Name("animeUserData", false), noTypeName(), 0x710);
        fields.push(field);
        field.set(0xa, 0x2, Name("animeCmd", false), noTypeName(), 0x714);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeClip_play", false), animationClipName(), 0x720);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeLink_playToNext", false), animationStateLinkName(),
                  0x728);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeLink_playToEnd", false), animationStateLinkName(),
                  0x730);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeClip_play2", false), animationClipName(), 0x7b0);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeLink_play2ToNext", false), animationStateLinkName(),
                  0x7b8);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeLink_play2ToEnd", false), animationStateLinkName(),
                  0x7c0);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeClip_play3", false), animationClipName(), 0x840);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeLink_play3ToNext", false), animationStateLinkName(),
                  0x848);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeLink_play3ToEnd", false), animationStateLinkName(),
                  0x850);
        fields.push(field);
        field.set(0xc, 0x20006, Name("animeClip_end", false), animationClipName(), 0x8d0);
        fields.push(field);
        field.set(0xc, 0x2, Name("shakeGraphOrg", false), animationGraphName(), 0x970);
        fields.push(field);
        field.set(0xc, 0x10002, Name("shakeAnimeList", false), D_5949950[0], 0xd98);
        fields.push(field);
        field.set(0xc, 0x10002, Name("shakeObjs", false), sceneRootName(), 0xdb0);
        fields.push(field);
        field.set(0x7, 0x2, Name("shakePos", false), noTypeName(), 0xdd0);
        fields.push(field);
        field.set(0x7, 0x22, Name("shakeRot", false), noTypeName(), 0xde0);
        fields.push(field);
        field.set(0x4, 0x2, Name("shakeVelocity", false), noTypeName(), 0xdf0);
        fields.push(field);
        field.set(0x4, 0x2, Name("shakeBlurScale", false), noTypeName(), 0xdf4);
        fields.push(field);
        field.set(0x1, 0x2, Name("shakeBlurCt", false), noTypeName(), 0xdf8);
        fields.push(field);
        field.set(0xc, 0x2, Name("soundListenerExt", false), soundListenerExtName(), 0xff8);
        fields.push(field);
        field.set(0xc, 0x2, Name("soundVolumeExt", false), gameObjectExtName(), 0x1000);
        fields.push(field);
        field.set(0x4, 0x2, Name("fadeRatio", false), noTypeName(), 0x1008);
        fields.push(field);
        field.set(0xc, 0x10002, Name("curves", false), D_5949950[0], 0x1020);
        fields.push(field);
        field.set(0xa, 0x10002, Name("markers", false), noTypeName(), 0x1210);
        fields.push(field);
        field.set(0xa, 0x10002, Name("scriptCmd", false), noTypeName(), 0x1050);
        fields.push(field);
        field.set(0xa, 0x10002, Name("footRagdollList", false), noTypeName(), 0x1068);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Boy_normalStates", false), noTypeName(), 0x1080);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Boy_additiveStates", false), noTypeName(), 0x1098);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Boy_partialStates", false), noTypeName(), 0x10b0);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Trico_normalStates", false), noTypeName(), 0x10c8);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Trico_additiveStates", false), noTypeName(), 0x10e0);
        fields.push(field);
        field.set(0xa, 0x10002, Name("Trico_partialStates", false), noTypeName(), 0x10f8);
        fields.push(field);
        field.set(0x7, 0x2, Name("envCheckerPos", false), noTypeName(), 0x1150);
        fields.push(field);
        field.set(0xc, 0x2, Name("editorMngr", false), cameraEditorMngrName(), 0x1118);
        fields.push(field);
        field.set(0x0, 0x2, Name("isDebugMove", false), noTypeName(), 0x1110);
        fields.push(field);
        field.set(0xc, 0x2, Name("dbgGeom_Z", false), debugGeometryName(), 0x1120);
        fields.push(field);
        field.set(0xc, 0x2, Name("dbgGeom_NoZ", false), debugGeometryName(), 0x1128);
        fields.push(field);
        field.setNamed(0x1, 0x2, &dbgFlagsTable, Name("dbgFlags", false), 0x1130);
        fields.push(field);
        field.setNamed(0x1, 0x2, &dispFlagsTable, Name("dispFlags", false), 0x1134);
        fields.push(field);
        field.set(0x4, 0x2, Name("dbgInputPitch", false), noTypeName(), 0x1138);
        fields.push(field);
        field.set(0x4, 0x2, Name("dbgInputYaw", false), noTypeName(), 0x113c);
        fields.push(field);
        fields.lock.unlock();
        D_580dfe0 = FUN_00cbb0e0(D_5945a38, cameraManagerName(), taskName().index, 0x1230, &fields,
                                 0x100, FUN_005f3810, FUN_005f3960, 0, 2);
    }
    D_16dc090 = saved;
}
