/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00628560.cpp, leaf_006286b0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00628560(void *, const Name &name);
void FUN_006286b0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of GameCamera */
extern Type00503fb0 *D_580f6b8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x580f918 (guard 0x580f910), 0x5810370 (guard 0x5810368), 0x5810380 (guard 0x5810378), 0x57fd1b0 (guard 0x57fd1a8), 0x5810390 (guard 0x5810388), 0x58103a0 (guard 0x5810398), 0x580fb48 (guard 0x580fb40), 0x57ca868 (guard 0x57ca860), 0x5810aa0 (guard 0x5810a98), 0x580e618 (guard 0x580e610)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gameCameraCommonParamName() /* derived name */
{
    static Name D_580f918("GameCameraCommonParam", false);
    return D_580f918;
}

inline const Name &gameCameraParamName() /* derived name */
{
    static Name D_5810370("GameCameraParam", false);
    return D_5810370;
}

inline const Name &gameCameraVolumeName() /* derived name */
{
    static Name D_5810380("GameCameraVolume", false);
    return D_5810380;
}

inline const Name &objectArrayName() /* derived name */
{
    static Name D_57fd1b0("ObjectArray", false);
    return D_57fd1b0;
}

inline const Name &gcObjectVolumeName() /* derived name */
{
    static Name D_5810390("GcObjectVolume", false);
    return D_5810390;
}

inline const Name &gcPathName() /* derived name */
{
    static Name D_58103a0("GcPath", false);
    return D_58103a0;
}

inline const Name &cameraNoticeParamName() /* derived name */
{
    static Name D_580fb48("CameraNoticeParam", false);
    return D_580fb48;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &gameCameraName() /* derived name */
{
    static Name D_5810aa0("GameCamera", false);
    return D_5810aa0;
}

inline const Name &baseCameraName() /* derived name */
{
    static Name D_580e618("BaseCamera", false);
    return D_580e618;
}

/* derived names: the named values of "status", "statusRod", "statusHit", "statusWipe", "statusExt", "error", "funcFlags", "volCmd", "cancelFlags", "dispFlags", "sphereDispFlags", "rayDispFlags0", "rayDispFlags1": guarded static tables (0x580fb58, guard 0x580fb50, vtable 0x16c7020; 0x580fc80, guard 0x580fc78, vtable 0x16c7020; 0x580fda8, guard 0x580fda0, vtable 0x16c7020; 0x580fed0, guard 0x580fec8, vtable 0x16c7020; 0x580fff8, guard 0x580fff0, vtable 0x16c7020; 0x5810120, guard 0x5810118, vtable 0x16c7020; 0x5810248, guard 0x5810240, vtable 0x16c7020; 0x58103b0, guard 0x58103a8, vtable 0x16c7020; 0x58104d8, guard 0x58104d0, vtable 0x16c7020; 0x5810600, guard 0x58105f8, vtable 0x16c7020; 0x5810728, guard 0x5810720, vtable 0x16c7020; 0x5810850, guard 0x5810848, vtable 0x16c7020; 0x5810978, guard 0x5810970, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &statusNames0580fb58() /* derived name */
{
    static Object016c7020 D_580fb58;
    return D_580fb58;
}

inline Object016c7020 &statusRodNames0580fc80() /* derived name */
{
    static Object016c7020 D_580fc80;
    return D_580fc80;
}

inline Object016c7020 &statusHitNames0580fda8() /* derived name */
{
    static Object016c7020 D_580fda8;
    return D_580fda8;
}

inline Object016c7020 &statusWipeNames0580fed0() /* derived name */
{
    static Object016c7020 D_580fed0;
    return D_580fed0;
}

inline Object016c7020 &statusExtNames0580fff8() /* derived name */
{
    static Object016c7020 D_580fff8;
    return D_580fff8;
}

inline Object016c7020 &errorNames05810120() /* derived name */
{
    static Object016c7020 D_5810120;
    return D_5810120;
}

inline Object016c7020 &funcFlagsNames05810248() /* derived name */
{
    static Object016c7020 D_5810248;
    return D_5810248;
}

inline Object016c7020 &volCmdNames058103b0() /* derived name */
{
    static Object016c7020 D_58103b0;
    return D_58103b0;
}

inline Object016c7020 &cancelFlagsNames058104d8() /* derived name */
{
    static Object016c7020 D_58104d8;
    return D_58104d8;
}

inline Object016c7020 &dispFlagsNames05810600() /* derived name */
{
    static Object016c7020 D_5810600;
    return D_5810600;
}

inline Object016c7020 &sphereDispFlagsNames05810728() /* derived name */
{
    static Object016c7020 D_5810728;
    return D_5810728;
}

inline Object016c7020 &rayDispFlags0Names05810850() /* derived name */
{
    static Object016c7020 D_5810850;
    return D_5810850;
}

inline Object016c7020 &rayDispFlags1Names05810978() /* derived name */
{
    static Object016c7020 D_5810978;
    return D_5810978;
}

/* derived names: the registration of the class "GameCamera" under "BaseCamera" (0x5040 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "status" at +0x2420 (kind 0x1, flags 0x1, on the table statusNames); "statusRod" at +0x2430 (kind
 * 0x1, flags 0x1, on the table statusRodNames); "statusHit" at +0x2440 (kind 0x1, flags 0x1, on the
 * table statusHitNames); "statusWipe" at +0x2450 (kind 0x1, flags 0x1, on the table
 * statusWipeNames); "statusExt" at +0x2460 (kind 0x1, flags 0x1, on the table statusExtNames);
 * "statusLast" at +0x2424 (kind 0x1, flags 0x1, on the table statusNames); "statusRodLast" at
 * +0x2434 (kind 0x1, flags 0x1, on the table statusRodNames); "statusHitLast" at +0x2444 (kind 0x1,
 * flags 0x1, on the table statusHitNames); "statusWipeLast" at +0x2454 (kind 0x1, flags 0x1, on the
 * table statusWipeNames); "statusExtLast" at +0x2464 (kind 0x1, flags 0x1, on the table
 * statusExtNames); "statusFull" at +0x2428 (kind 0x1, flags 0x1, on the table statusNames);
 * "statusRodFull" at +0x2438 (kind 0x1, flags 0x1, on the table statusRodNames); "statusHitFull" at
 * +0x2448 (kind 0x1, flags 0x1, on the table statusHitNames); "statusWipeFull" at +0x2458 (kind
 * 0x1, flags 0x1, on the table statusWipeNames); "statusExtFull" at +0x2468 (kind 0x1, flags 0x1,
 * on the table statusExtNames); "error" at +0x2470 (kind 0x1, on the table errorNames); "forceClip"
 * at +0x21f8 (kind 0x0); "funcFlags" at +0x21fc (kind 0x1, on the table funcFlagsNames); "cmnParam"
 * at +0x60 (kind 0xc); "paramName" at +0x68 (kind 0xa); "preParamName" at +0x70 (kind 0xa, flags
 * 0x1); "subParamName" at +0x74 (kind 0xa); "activeParam" at +0x78 (kind 0xc); "lastParam" at +0x80
 * (kind 0xc); "defaultParam" at +0x88 (kind 0xc); "pathBaseParam" at +0x90 (kind 0xc); "fixedParam"
 * at +0x98 (kind 0xc); "refParam" at +0xa0 (kind 0xc); "owParam" at +0xa8 (kind 0xc);
 * "paramInterpRatio" at +0xb0 (kind 0x4); "refVolume" at +0x2170 (kind 0xc); "refVolumeName" at
 * +0x2178 (kind 0xa); "inVolumeName" at +0x217c (kind 0xa); "lastVolumeName" at +0x2180 (kind 0xa);
 * "validVolumeNum" at +0x2184 (kind 0x1); "objVolumes" at +0x2188 (kind 0xc, flags 0x4);
 * "objVolumesEx" at +0x2190 (kind 0xc, flags 0x10004); "paths" at +0x21a8 (kind 0xc, flags
 * 0x10000); "activeNoticeParam" at +0x21c8 (kind 0xa, flags 0x1); "notices" at +0x21d0 (kind 0xc,
 * flags 0x10000); "lastNoticeParamName" at +0x21e8 (kind 0xa); "fixedNoticeParam" at +0x21f0 (kind
 * 0xc); "targetObj" at +0x22e0 (kind 0xc, flags 0x2); "approachHeadRatio" at +0x2338 (kind 0x4,
 * flags 0x2); "inputDeniedTimer" at +0x241c (kind 0x4, flags 0x2); "paramModified" at +0x270c (kind
 * 0x0, flags 0x2); "itemName" at +0x4ef0 (kind 0xa, flags 0x2); "volCmd" at +0x2768 (kind 0x1,
 * flags 0x2, on the table volCmdNames); "cancelFlags" at +0x2200 (kind 0x1, flags 0x1, on the table
 * cancelFlagsNames); "dispFlags" at +0x2204 (kind 0x1, flags 0x2, on the table dispFlagsNames);
 * "sphereDispFlags" at +0x2208 (kind 0x1, flags 0x2, on the table sphereDispFlagsNames);
 * "rayDispFlags_0" at +0x38 (kind 0x1, on the table rayDispFlags0Names); "rayDispFlags_1" at +0x3c
 * (kind 0x1, on the table rayDispFlags1Names); "rodEulerDeg" at +0x4efc (kind 0x5, flags 0x1);
 * "rodLength" at +0x4f04 (kind 0x4, flags 0x1); "penetrateDist" at +0x2708 (kind 0x4, flags 0x1);
 * "dbgF32" at +0x5034 (kind 0x4); then the registry's entry (0x6337eb) */
void FUN_006286c0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580f6b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &statusTable = statusNames0580fb58();
        if (statusTable.size() == 0) {
            statusTable.set(Name("Wipe"), 0, 0, 0);
            statusTable.set(Name("Warp"), 1, 0, 0);
            statusTable.set(Name("Shake"), 2, 0, 0);
            statusTable.set(Name("Interp"), 3, 0, 0);
            statusTable.set(Name("Path"), 4, 0, 0);
            statusTable.set(Name("PathExit"), 5, 0, 0);
            statusTable.set(Name("Volume"), 6, 0, 0);
            statusTable.set(Name("VolumeCancelLock"), 7, 0, 0);
            statusTable.set(Name("ChangeVolume"), 8, 0, 0);
            statusTable.set(Name("ParamModified"), 9, 0, 0);
            statusTable.set(Name("InvisibleTarget"), 10, 0, 0);
            statusTable.set(Name("Notice"), 11, 0, 0);
            statusTable.set(Name("NoticeRotatePitch"), 12, 0, 0);
            statusTable.set(Name("NoticeRotateYaw"), 13, 0, 0);
            statusTable.set(Name("Clip"), 14, 0, 0);
            statusTable.set(Name("VisibleTrico"), 15, 0, 0);
            statusTable.set(Name("OverHang"), 16, 0, 0);
            statusTable.set(Name("SubParam"), 17, 0, 0);
            statusTable.set(Name("NoCheckColl"), 18, 0, 0);
            statusTable.set(Name("OnWater"), 19, 0, 0);
            statusTable.set(Name("InWater"), 20, 0, 0);
            statusTable.set(Name("CutIn"), 21, 0, 0);
            statusTable.set(Name("Narrow"), 22, 0, 0);
            statusTable.set(Name("NarrowFree"), 23, 0, 0);
            statusTable.set(Name("FallLong"), 24, 0, 0);
            statusTable.set(Name("NearCondor"), 25, 0, 0);
        }
        Object016c7020 &statusRodTable = statusRodNames0580fc80();
        if (statusRodTable.size() == 0) {
            statusRodTable.set(Name("KeyNeutral"), 0, 0, 0);
            statusRodTable.set(Name("KeyRotate"), 1, 0, 0);
            statusRodTable.set(Name("KeyInvalid"), 2, 0, 0);
            statusRodTable.set(Name("Pitch"), 3, 0, 0);
            statusRodTable.set(Name("Yaw"), 4, 0, 0);
            statusRodTable.set(Name("InertiaPitch"), 5, 0, 0);
            statusRodTable.set(Name("InertiaYaw"), 6, 0, 0);
            statusRodTable.set(Name("PenetrateObj"), 7, 0, 0);
            statusRodTable.set(Name("IgnoreCondor"), 8, 0, 0);
            statusRodTable.set(Name("ShortenObj"), 9, 0, 0);
            statusRodTable.set(Name("Extend_Fix"), 10, 0, 0);
            statusRodTable.set(Name("Extend_Tracking"), 11, 0, 0);
            statusRodTable.set(Name("Extend_Cross"), 12, 0, 0);
            statusRodTable.set(Name("Avoid_Obj"), 13, 0, 0);
            statusRodTable.set(Name("Avoid_Auto_Terrain"), 14, 0, 0);
            statusRodTable.set(Name("Avoid_Auto_Condor"), 15, 0, 0);
            statusRodTable.set(Name("Avoid_Auto_Suspend"), 16, 0, 0);
            statusRodTable.set(Name("Avoid_Prediction"), 17, 0, 0);
            statusRodTable.set(Name("Avoid_Narrow"), 18, 0, 0);
            statusRodTable.set(Name("PreShorten"), 19, 0, 0);
            statusRodTable.set(Name("ShortenByPitch"), 20, 0, 0);
        }
        Object016c7020 &statusHitTable = statusHitNames0580fda8();
        if (statusHitTable.size() == 0) {
            statusHitTable.set(Name("BaseRod"), 0, 0, 0);
            statusHitTable.set(Name("RodSpring"), 1, 0, 0);
            statusHitTable.set(Name("Wall"), 2, 0, 0);
            statusHitTable.set(Name("Prediction"), 3, 0, 0);
            statusHitTable.set(Name("Condor"), 4, 0, 0);
            statusHitTable.set(Name("CondorPush"), 5, 0, 0);
            statusHitTable.set(Name("CondorFoot"), 6, 0, 0);
            statusHitTable.set(Name("Soldier"), 7, 0, 0);
            statusHitTable.set(Name("BaseRodToCondor"), 8, 0, 0);
            statusHitTable.set(Name("Land"), 9, 0, 0);
            statusHitTable.set(Name("SphereTop"), 10, 0, 0);
            statusHitTable.set(Name("SphereRod"), 11, 0, 0);
            statusHitTable.set(Name("SphereCamPath"), 12, 0, 0);
            statusHitTable.set(Name("NoTrackingCamSpace"), 13, 0, 0);
            statusHitTable.set(Name("DesperateNarrowness"), 14, 0, 0);
        }
        Object016c7020 &statusWipeTable = statusWipeNames0580fed0();
        if (statusWipeTable.size() == 0) {
            statusWipeTable.set(Name("WaitTimer"), 0, 0, 0);
            statusWipeTable.set(Name("RodLength"), 1, 0, 0);
            statusWipeTable.set(Name("RodHit"), 2, 0, 0);
            statusWipeTable.set(Name("CamHit"), 3, 0, 0);
            statusWipeTable.set(Name("CamHitDist"), 4, 0, 0);
            statusWipeTable.set(Name("RodSafe"), 5, 0, 0);
            statusWipeTable.set(Name("EnoughCamSpace"), 6, 0, 0);
            statusWipeTable.set(Name("EnoughCamMoveDist"), 7, 0, 0);
            statusWipeTable.set(Name("EnoughCamMoveAngle"), 8, 0, 0);
        }
        Object016c7020 &statusExtTable = statusExtNames0580fff8();
        if (statusExtTable.size() == 0) {
            statusExtTable.set(Name("OutOfRange"), 0, 0, 0);
            statusExtTable.set(Name("OverPitch"), 1, 0, 0);
            statusExtTable.set(Name("IsYaw"), 2, 0, 0);
            statusExtTable.set(Name("IsAgainst"), 3, 0, 0);
            statusExtTable.set(Name("OnDynamic"), 4, 0, 0);
            statusExtTable.set(Name("IsChase"), 5, 0, 0);
            statusExtTable.set(Name("NgStatus"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x1, &statusTable, Name("status", false), 0x2420);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusRodTable, Name("statusRod", false), 0x2430);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusHitTable, Name("statusHit", false), 0x2440);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusWipeTable, Name("statusWipe", false), 0x2450);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusExtTable, Name("statusExt", false), 0x2460);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusTable, Name("statusLast", false), 0x2424);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusRodTable, Name("statusRodLast", false), 0x2434);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusHitTable, Name("statusHitLast", false), 0x2444);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusWipeTable, Name("statusWipeLast", false), 0x2454);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusExtTable, Name("statusExtLast", false), 0x2464);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusTable, Name("statusFull", false), 0x2428);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusRodTable, Name("statusRodFull", false), 0x2438);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusHitTable, Name("statusHitFull", false), 0x2448);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusWipeTable, Name("statusWipeFull", false), 0x2458);
        fields.push(field);
        field.setNamed(0x1, 0x1, &statusExtTable, Name("statusExtFull", false), 0x2468);
        fields.push(field);
        Object016c7020 &errorTable = errorNames05810120();
        if (errorTable.size() == 0)
            errorTable.set(Name("NotAssignedParam"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &errorTable, Name("error", false), 0x2470);
        fields.push(field);
        field.set(0x0, 0x0, Name("forceClip", false), noTypeName(), 0x21f8);
        fields.push(field);
        Object016c7020 &funcFlagsTable = funcFlagsNames05810248();
        if (funcFlagsTable.size() == 0) {
            funcFlagsTable.set(Name("ImmediateRaycast"), 0, 0, 0);
            funcFlagsTable.set(Name("InterpolateParam"), 1, 0, 0);
            funcFlagsTable.set(Name("OverwriteParam"), 2, 0, 0);
            funcFlagsTable.set(Name("RefWithoutRagdoll"), 3, 0, 0);
            funcFlagsTable.set(Name("ChkCollRodSpring"), 4, 0, 0);
            funcFlagsTable.set(Name("InfluenceTightnessToGaze"), 5, 0, 0);
            funcFlagsTable.set(Name("UseOutputCDI"), 6, 0, 0);
            funcFlagsTable.set(Name("CondorVolumeColl"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &funcFlagsTable, Name("funcFlags", false), 0x21fc);
        fields.push(field);
        field.set(0xc, 0x0, Name("cmnParam", false), gameCameraCommonParamName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0xa, 0x1, Name("preParamName", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0xa, 0x0, Name("subParamName", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0xc, 0x0, Name("activeParam", false), gameCameraParamName(), 0x78);
        fields.push(field);
        field.set(0xc, 0x0, Name("lastParam", false), gameCameraParamName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x0, Name("defaultParam", false), gameCameraParamName(), 0x88);
        fields.push(field);
        field.set(0xc, 0x0, Name("pathBaseParam", false), gameCameraParamName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x0, Name("fixedParam", false), gameCameraParamName(), 0x98);
        fields.push(field);
        field.set(0xc, 0x0, Name("refParam", false), gameCameraParamName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("owParam", false), gameCameraParamName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("paramInterpRatio", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x0, Name("refVolume", false), gameCameraVolumeName(), 0x2170);
        fields.push(field);
        field.set(0xa, 0x0, Name("refVolumeName", false), noTypeName(), 0x2178);
        fields.push(field);
        field.set(0xa, 0x0, Name("inVolumeName", false), noTypeName(), 0x217c);
        fields.push(field);
        field.set(0xa, 0x0, Name("lastVolumeName", false), noTypeName(), 0x2180);
        fields.push(field);
        field.set(0x1, 0x0, Name("validVolumeNum", false), noTypeName(), 0x2184);
        fields.push(field);
        field.set(0xc, 0x4, Name("objVolumes", false), objectArrayName(), 0x2188);
        fields.push(field);
        field.set(0xc, 0x10004, Name("objVolumesEx", false), gcObjectVolumeName(), 0x2190);
        fields.push(field);
        field.set(0xc, 0x10000, Name("paths", false), gcPathName(), 0x21a8);
        fields.push(field);
        field.set(0xa, 0x1, Name("activeNoticeParam", false), noTypeName(), 0x21c8);
        fields.push(field);
        field.set(0xc, 0x10000, Name("notices", false), cameraNoticeParamName(), 0x21d0);
        fields.push(field);
        field.set(0xa, 0x0, Name("lastNoticeParamName", false), noTypeName(), 0x21e8);
        fields.push(field);
        field.set(0xc, 0x0, Name("fixedNoticeParam", false), cameraNoticeParamName(), 0x21f0);
        fields.push(field);
        field.set(0xc, 0x2, Name("targetObj", false), entityName(), 0x22e0);
        fields.push(field);
        field.set(0x4, 0x2, Name("approachHeadRatio", false), noTypeName(), 0x2338);
        fields.push(field);
        field.set(0x4, 0x2, Name("inputDeniedTimer", false), noTypeName(), 0x241c);
        fields.push(field);
        field.set(0x0, 0x2, Name("paramModified", false), noTypeName(), 0x270c);
        fields.push(field);
        field.set(0xa, 0x2, Name("itemName", false), noTypeName(), 0x4ef0);
        fields.push(field);
        Object016c7020 &volCmdTable = volCmdNames058103b0();
        if (volCmdTable.size() == 0) {
            volCmdTable.set(Name("InvalidPulseView"), 0, 0, 0);
            volCmdTable.set(Name("DirectNarrowWarp"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &volCmdTable, Name("volCmd", false), 0x2768);
        fields.push(field);
        Object016c7020 &cancelFlagsTable = cancelFlagsNames058104d8();
        if (cancelFlagsTable.size() == 0) {
            cancelFlagsTable.set(Name("Key"), 0, 0, 0);
            cancelFlagsTable.set(Name("RodExtend"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x1, &cancelFlagsTable, Name("cancelFlags", false), 0x2200);
        fields.push(field);
        Object016c7020 &dispFlagsTable = dispFlagsNames05810600();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("Camera"), 0, 0, 0);
            dispFlagsTable.set(Name("Rod"), 1, 0, 0);
            dispFlagsTable.set(Name("MoveVec"), 2, 0, 0);
            dispFlagsTable.set(Name("Notice"), 3, 0, 0);
            dispFlagsTable.set(Name("Surface"), 4, 0, 0);
            dispFlagsTable.set(Name("PreShorten"), 5, 0, 0);
            dispFlagsTable.set(Name("ObjAvoid"), 6, 0, 0);
            dispFlagsTable.set(Name("AutoAvoid"), 7, 0, 0);
            dispFlagsTable.set(Name("ViewToWorld"), 8, 0, 0);
            dispFlagsTable.set(Name("Wipe"), 9, 0, 0);
            dispFlagsTable.set(Name("Path"), 10, 0, 0);
            dispFlagsTable.set(Name("CondorSphere"), 11, 0, 0);
            dispFlagsTable.set(Name("Cut"), 12, 0, 0);
            dispFlagsTable.set(Name("CondorVolume"), 13, 0, 0);
            dispFlagsTable.set(Name("NarrowWarp"), 14, 0, 0);
        }
        field.setNamed(0x1, 0x2, &dispFlagsTable, Name("dispFlags", false), 0x2204);
        fields.push(field);
        Object016c7020 &sphereDispFlagsTable = sphereDispFlagsNames05810728();
        if (sphereDispFlagsTable.size() == 0) {
            sphereDispFlagsTable.set(Name("RodTail"), 0, 0, 0);
            sphereDispFlagsTable.set(Name("RodToCam"), 1, 0, 0);
            sphereDispFlagsTable.set(Name("CamPath"), 2, 0, 0);
            sphereDispFlagsTable.set(Name("CamShake"), 3, 0, 0);
            sphereDispFlagsTable.set(Name("RodToCam_Condor"), 4, 0, 0);
            sphereDispFlagsTable.set(Name("CamToRod_Condor"), 5, 0, 0);
            sphereDispFlagsTable.set(Name("FarToRod_Condor"), 6, 0, 0);
            sphereDispFlagsTable.set(Name("RodToSensor_Condor"), 7, 0, 0);
            sphereDispFlagsTable.set(Name("RodToCam_Soldier"), 8, 0, 0);
            sphereDispFlagsTable.set(Name("CamToRod_Soldier"), 9, 0, 0);
            sphereDispFlagsTable.set(Name("WallToRagdoll"), 10, 0, 0);
            sphereDispFlagsTable.set(Name("AutoAvoid_Terrain"), 11, 0, 0);
            sphereDispFlagsTable.set(Name("AutoAvoid_Condor"), 12, 0, 0);
            sphereDispFlagsTable.set(Name("CondorSafeArea"), 13, 0, 0);
            sphereDispFlagsTable.set(Name("BackNarrow"), 14, 0, 0);
        }
        field.setNamed(0x1, 0x2, &sphereDispFlagsTable, Name("sphereDispFlags", false), 0x2208);
        fields.push(field);
        Object016c7020 &rayDispFlags0Table = rayDispFlags0Names05810850();
        if (rayDispFlags0Table.size() == 0) {
            rayDispFlags0Table.set(Name("ChkCollCamPath"), 0, 0, 0);
            rayDispFlags0Table.set(Name("ChkCollRodToCam"), 1, 0, 0);
            rayDispFlags0Table.set(Name("ChkCollCamToRod"), 2, 0, 0);
            rayDispFlags0Table.set(Name("ChkCollBaseRod"), 3, 0, 0);
            rayDispFlags0Table.set(Name("ChkCollToWall"), 4, 0, 0);
            rayDispFlags0Table.set(Name("ChkCollRodSpring"), 5, 0, 0);
            rayDispFlags0Table.set(Name("Surface_0"), 6, 0, 0);
            rayDispFlags0Table.set(Name("Surface_1"), 7, 0, 0);
            rayDispFlags0Table.set(Name("Surface_2"), 8, 0, 0);
            rayDispFlags0Table.set(Name("Surface_3"), 9, 0, 0);
            rayDispFlags0Table.set(Name("Surface_4"), 10, 0, 0);
            rayDispFlags0Table.set(Name("Surface_5"), 11, 0, 0);
            rayDispFlags0Table.set(Name("Surface_6"), 12, 0, 0);
            rayDispFlags0Table.set(Name("Surface_7"), 13, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_0"), 14, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_1"), 15, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_2"), 16, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_3"), 17, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_4"), 18, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_5"), 19, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_6"), 20, 0, 0);
            rayDispFlags0Table.set(Name("ShortenArc_7"), 21, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_0"), 22, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_1"), 23, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_2"), 24, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_3"), 25, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_4"), 26, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_5"), 27, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_6"), 28, 0, 0);
            rayDispFlags0Table.set(Name("ShortenChord_7"), 29, 0, 0);
            rayDispFlags0Table.set(Name("ShortenBack"), 30, 0, 0);
            rayDispFlags0Table.set(Name("MoveVec"), 31, 0, 0);
        }
        Object016c7020 &rayDispFlags1Table = rayDispFlags1Names05810978();
        if (rayDispFlags1Table.size() == 0) {
            rayDispFlags1Table.set(Name("MoveDst_0"), 0, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_1"), 1, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_2"), 2, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_3"), 3, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_4"), 4, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_5"), 5, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_6"), 6, 0, 0);
            rayDispFlags1Table.set(Name("MoveDst_7"), 7, 0, 0);
            rayDispFlags1Table.set(Name("TargetVisible"), 8, 0, 0);
            rayDispFlags1Table.set(Name("NoticeVisible"), 9, 0, 0);
            rayDispFlags1Table.set(Name("ChkFallFront"), 10, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_0"), 11, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_1"), 12, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_2"), 13, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_3"), 14, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_4"), 15, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_5"), 16, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_6"), 17, 0, 0);
            rayDispFlags1Table.set(Name("ChkFall_7"), 18, 0, 0);
            rayDispFlags1Table.set(Name("GpImmediate_0"), 19, 0, 0);
            rayDispFlags1Table.set(Name("GpImmediate_1"), 20, 0, 0);
            rayDispFlags1Table.set(Name("GpImmediate_2"), 21, 0, 0);
            rayDispFlags1Table.set(Name("GpImmediate_3"), 22, 0, 0);
            rayDispFlags1Table.set(Name("RodCondor"), 23, 0, 0);
            rayDispFlags1Table.set(Name("RodCondorRev"), 24, 0, 0);
        }
        field.setNamed(0x1, 0x0, &rayDispFlags0Table, Name("rayDispFlags_0", false), 0x38);
        fields.push(field);
        field.setNamed(0x1, 0x0, &rayDispFlags1Table, Name("rayDispFlags_1", false), 0x3c);
        fields.push(field);
        field.set(0x5, 0x1, Name("rodEulerDeg", false), noTypeName(), 0x4efc);
        fields.push(field);
        field.set(0x4, 0x1, Name("rodLength", false), noTypeName(), 0x4f04);
        fields.push(field);
        field.set(0x4, 0x1, Name("penetrateDist", false), noTypeName(), 0x2708);
        fields.push(field);
        field.set(0x4, 0x0, Name("dbgF32", false), noTypeName(), 0x5034);
        fields.push(field);
        fields.lock.unlock();
        D_580f6b8 = FUN_00cbb0e0(D_5945a38, gameCameraName(), baseCameraName().index, 0x5040,
                                 &fields, 0x100, FUN_00628560, FUN_006286b0, 0, 0);
    }
    D_16dc090 = saved;
}
