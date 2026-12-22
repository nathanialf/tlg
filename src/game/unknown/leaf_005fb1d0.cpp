/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00afd2c0.cpp, leaf_00afd2d0.cpp, leaf_00684a90.cpp, leaf_00684bf0.cpp, leaf_0061c420.cpp, leaf_0061c320.cpp, func_0061bfa0.cpp, leaf_0061adb0.cpp, leaf_006908d0.cpp, leaf_00690a20.cpp, func_00afd100.cpp, leaf_00afa580.cpp, leaf_00617420.cpp, leaf_006175b0.cpp, leaf_00617960.cpp, leaf_00617ae0.cpp, leaf_00617f30.cpp, leaf_006180b0.cpp, leaf_00617f10.cpp, leaf_00617f20.cpp, leaf_006187d0.cpp, leaf_00618970.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00afd2c0(void *, const Name &name);
void FUN_00afd2d0(Object00cb65f0 *object);
Object016b9108 *FUN_00684a90(void *, const Name &name);
void FUN_00684bf0(Object00cb65f0 *object);
Object016b9108 *FUN_0061c160(void *, const Name &name);
void FUN_0061c320(Object00cb65f0 *object);
Object016b9108 *FUN_0061ab50(void *, const Name &name);
void FUN_0061adb0(Object00cb65f0 *object);
Object016b9108 *FUN_006908d0(void *, const Name &name);
void FUN_00690a20(Object00cb65f0 *object);
Object016b9108 *FUN_00afa2f0(void *, const Name &name);
void FUN_00afa580(Object00cb65f0 *object);
Object016b9108 *FUN_00617420(void *, const Name &name);
void FUN_006175b0(Object00cb65f0 *object);
Object016b9108 *FUN_00617960(void *, const Name &name);
void FUN_00617ae0(Object00cb65f0 *object);
Object016b9108 *FUN_00617f30(void *, const Name &name);
void FUN_006180b0(Object00cb65f0 *object);
Object016b9108 *FUN_00617f10(void *, const Name &name);
void FUN_00617f20(Object00cb65f0 *object);
Object016b9108 *FUN_006187d0(void *, const Name &name);
void FUN_00618970(Object00cb65f0 *object);

/* derived names: registrations of other classes, called first (each calls 0xcbb0e0) */
void FUN_005f3970();
void FUN_006286c0();
void FUN_0061d140();
void FUN_00657410();
void FUN_00681d50();
void FUN_006233e0();
void FUN_006720d0();
void FUN_00685ef0();
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* the registered types of BaseCamera, GcObjectVolume, FollowCamera, FixCamera, PointingCamera, AnimationCamera, CameraShakeExt, CameraTargetExt, CameraEditorMngr, CameraEditor, GcObjVolEditor */
extern Type00503fb0 *D_5830fa8; /* derived name */
extern Type00503fb0 *D_58136c8; /* derived name */
extern Type00503fb0 *D_580f558; /* derived name */
extern Type00503fb0 *D_580f2d8; /* derived name */
extern Type00503fb0 *D_5813f50; /* derived name */
extern Type00503fb0 *D_5830d20; /* derived name */
extern Type00503fb0 *D_580e880; /* derived name */
extern Type00503fb0 *D_580ec28; /* derived name */
extern Type00503fb0 *D_580edd0; /* derived name */
extern Type00503fb0 *D_580edc8; /* derived name */
extern Type00503fb0 *D_580ef28; /* derived name */

/* derived names: guarded name statics (0x580e618 (guard 0x580e610), 0x57c9dc8 (guard 0x57c9dc0), 0x5810390 (guard 0x5810388), 0x57cae20 (guard 0x57cae18), 0x57ca868 (guard 0x57ca860), 0x580f568 (guard 0x580f560), 0x580f420 (guard 0x580f418), 0x58141b0 (guard 0x58141a8), 0x5814250 (guard 0x5814248), 0x5830e70 (guard 0x5830e68), 0x580eae0 (guard 0x580ead8), 0x57ca3b8 (guard 0x57ca3b0), 0x580ec88 (guard 0x580ec80), 0x580ede0 (guard 0x580edd8), 0x580e658 (guard 0x580e650), 0x57c9c48 (guard 0x57c9c40), 0x57fd1b0 (guard 0x57fd1a8), 0x580f188 (guard 0x580f180)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &baseCameraName() /* derived name */
{
    static Name D_580e618("BaseCamera", false);
    return D_580e618;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gcObjectVolumeName() /* derived name */
{
    static Name D_5810390("GcObjectVolume", false);
    return D_5810390;
}

inline const Name &volumeName() /* derived name */
{
    static Name D_57cae20("Volume", false);
    return D_57cae20;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &followCameraName() /* derived name */
{
    static Name D_580f568("FollowCamera", false);
    return D_580f568;
}

inline const Name &fixCameraName() /* derived name */
{
    static Name D_580f420("FixCamera", false);
    return D_580f420;
}

inline const Name &pointingCameraParamName() /* derived name */
{
    static Name D_58141b0("PointingCameraParam", false);
    return D_58141b0;
}

inline const Name &pointingCameraName() /* derived name */
{
    static Name D_5814250("PointingCamera", false);
    return D_5814250;
}

inline const Name &animationCameraName() /* derived name */
{
    static Name D_5830e70("AnimationCamera", false);
    return D_5830e70;
}

inline const Name &cameraShakeExtName() /* derived name */
{
    static Name D_580eae0("CameraShakeExt", false);
    return D_580eae0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &cameraTargetExtName() /* derived name */
{
    static Name D_580ec88("CameraTargetExt", false);
    return D_580ec88;
}

inline const Name &cameraEditorName() /* derived name */
{
    static Name D_580ede0("CameraEditor", false);
    return D_580ede0;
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

inline const Name &objectArrayName() /* derived name */
{
    static Name D_57fd1b0("ObjectArray", false);
    return D_57fd1b0;
}

inline const Name &gcObjVolEditorName() /* derived name */
{
    static Name D_580f188("GcObjVolEditor", false);
    return D_580f188;
}

/* derived names: the named values of "type", "cmnFlags", "attr", "target", "type", "status", "flags", "mode", "step", "flags", "status", "flags", "type", "dispFlags", "dispAttr": guarded static tables (0x5830fb8, guard 0x5830fb0, vtable 0x16cb078; 0x5831008, guard 0x5831000, vtable 0x16c7020; 0x5813a50, guard 0x5813a48, vtable 0x16c7020; 0x5813b78, guard 0x5813b70, vtable 0x16c7020; 0x5813ca0, guard 0x5813c98, vtable 0x16c73f0; 0x5813cd8, guard 0x5813cd0, vtable 0x16c7020; 0x580f2f8, guard 0x580f2f0, vtable 0x16c7020; 0x58141c0, guard 0x58141b8, vtable 0x16c73a8; 0x5814200, guard 0x58141f8, vtable 0x16cb078; 0x5830d48, guard 0x5830d40, vtable 0x16c7020; 0x580e890, guard 0x580e888, vtable 0x16c7020; 0x580e9b8, guard 0x580e9b0, vtable 0x16c7020; 0x580ec38, guard 0x580ec30, vtable 0x16cb078; 0x580ef38, guard 0x580ef30, vtable 0x16c7020; 0x580f060, guard 0x580f058, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &typeNames05830fb8() /* derived name */
{
    static Object016cb078 D_5830fb8;
    return D_5830fb8;
}

inline Object016c7020 &cmnFlagsNames05831008() /* derived name */
{
    static Object016c7020 D_5831008;
    return D_5831008;
}

inline Object016c7020 &attrNames05813a50() /* derived name */
{
    static Object016c7020 D_5813a50;
    return D_5813a50;
}

inline Object016c7020 &targetNames05813b78() /* derived name */
{
    static Object016c7020 D_5813b78;
    return D_5813b78;
}

inline Object016c73f0 &typeNames05813ca0() /* derived name */
{
    static Object016c73f0 D_5813ca0;
    return D_5813ca0;
}

inline Object016c7020 &statusNames05813cd8() /* derived name */
{
    static Object016c7020 D_5813cd8;
    return D_5813cd8;
}

inline Object016c7020 &flagsNames0580f2f8() /* derived name */
{
    static Object016c7020 D_580f2f8;
    return D_580f2f8;
}

inline Object016c73a8 &modeNames058141c0() /* derived name */
{
    static Object016c73a8 D_58141c0;
    return D_58141c0;
}

inline Object016cb078 &stepNames05814200() /* derived name */
{
    static Object016cb078 D_5814200;
    return D_5814200;
}

inline Object016c7020 &flagsNames05830d48() /* derived name */
{
    static Object016c7020 D_5830d48;
    return D_5830d48;
}

inline Object016c7020 &statusNames0580e890() /* derived name */
{
    static Object016c7020 D_580e890;
    return D_580e890;
}

inline Object016c7020 &flagsNames0580e9b8() /* derived name */
{
    static Object016c7020 D_580e9b8;
    return D_580e9b8;
}

inline Object016cb078 &typeNames0580ec38() /* derived name */
{
    static Object016cb078 D_580ec38;
    return D_580ec38;
}

inline Object016c7020 &dispFlagsNames0580ef38() /* derived name */
{
    static Object016c7020 D_580ef38;
    return D_580ef38;
}

inline Object016c7020 &dispAttrNames0580f060() /* derived name */
{
    static Object016c7020 D_580f060;
    return D_580f060;
}

/* derived names: the registration of the class "BaseCamera" under "Object", the first of the names at 0x5949950 (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "type" at +0x30 (kind 0x0, flags 0x4, on the table typeNames); "cmnFlags" at +0x34 (kind 0x1, flags 0x0, on the table cmnFlagsNames); then the registry's entry (0x5fbb7b) */
inline void registerBaseCamera()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5830fa8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &typeTable = typeNames05830fb8();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Game"), 0);
            typeTable.add(Name("Follow"), 1);
            typeTable.add(Name("Fix"), 2);
            typeTable.add(Name("Pointing"), 3);
            typeTable.add(Name("Animation"), 4);
            typeTable.add(Name("Default"), 5);
        }
        Object016c7020 &cmnFlagsTable = cmnFlagsNames05831008();
        if (cmnFlagsTable.size() == 0) {
            cmnFlagsTable.set(Name("NoUseRaycast"), 0, 0, 0);
            cmnFlagsTable.set(Name("DispDebug"), 1, 0, 0);
        }
        field.setNamed(0x0, 0x4, &typeTable, Name("type", false), 0x30);
        fields.push(field);
        field.setNamed(0x1, 0x0, &cmnFlagsTable, Name("cmnFlags", false), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_5830fa8 = FUN_00cbb0e0(D_5945a38, baseCameraName(), D_5949950[0].index, 0x60, &fields,
                                 0x100, FUN_00afd2c0, FUN_00afd2d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GcObjectVolume" under "Volume" (0x5b0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "radiusIn" at +0x580 (kind 0x4, flags 0x0); "radiusOut" at +0x584 (kind 0x4, flags 0x0); "skeletonName" at +0x588 (kind 0xa, flags 0x1); "boneAssetName" at +0x58c (kind 0xa, flags 0x1); "attr" at +0x590 (kind 0x1, flags 0x0, on the table attrNames); "target" at +0x594 (kind 0x1, flags 0x0, on the table targetNames); "type" at +0x598 (kind 0x0, flags 0x0, on the table typeNames); "status" at +0x5a4 (kind 0x1, flags 0x2, on the table statusNames); then the registry's entry (0x5fd35c) */
inline void registerGcObjectVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58136c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("radiusIn", false), noTypeName(), 0x580);
        fields.push(field);
        field.set(0x4, 0x0, Name("radiusOut", false), noTypeName(), 0x584);
        fields.push(field);
        field.set(0xa, 0x1, Name("skeletonName", false), noTypeName(), 0x588);
        fields.push(field);
        field.set(0xa, 0x1, Name("boneAssetName", false), noTypeName(), 0x58c);
        fields.push(field);
        Object016c7020 &attrTable = attrNames05813a50();
        if (attrTable.size() == 0) {
            attrTable.set(Name("CamColl"), 0, 0, 0);
            attrTable.set(Name("RodAvoid"), 1, 0, 0);
            attrTable.set(Name("ChkScaleY"), 2, 0, 0);
            attrTable.set(Name("CamOut"), 3, 0, 0);
            attrTable.set(Name("SafeArea"), 4, 0, 0);
            attrTable.set(Name("Original"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &attrTable, Name("attr", false), 0x590);
        fields.push(field);
        Object016c7020 &targetTable = targetNames05813b78();
        if (targetTable.size() == 0) {
            targetTable.set(Name("Boy"), 0, 0, 0);
            targetTable.set(Name("Camera"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &targetTable, Name("target", false), 0x594);
        fields.push(field);
        Object016c73f0 &typeTable = typeNames05813ca0();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Condor"), 0);
            typeTable.add(Name("Soldier"), 1);
            typeTable.add(Name("Other"), 2);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x598);
        fields.push(field);
        Object016c7020 &statusTable = statusNames05813cd8();
        if (statusTable.size() == 0) {
            statusTable.set(Name("Inside"), 0, 0, 0);
            statusTable.set(Name("Nearest"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &statusTable, Name("status", false), 0x5a4);
        fields.push(field);
        fields.lock.unlock();
        D_58136c8 = FUN_00cbb0e0(D_5945a38, gcObjectVolumeName(), volumeName().index, 0x5b0,
                                 &fields, 0x100, FUN_00684a90, FUN_00684bf0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FollowCamera" under "BaseCamera" (0xc0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "target" at +0x60 (kind 0xc, flags 0x0); "distance" at +0xa0 (kind 0x4, flags 0x0); "offsetY" at +0xa4 (kind 0x4, flags 0x0); "keyRotSpd" at +0xa8 (kind 0x4, flags 0x0); "isPitchReverse" at +0xac (kind 0x0, flags 0x0); "isYawReverse" at +0xb0 (kind 0x0, flags 0x0); then the registry's entry (0x5fe0cb) */
inline void registerFollowCamera()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580f558) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("target", false), entityName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("distance", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("offsetY", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyRotSpd", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPitchReverse", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x0, 0x0, Name("isYawReverse", false), noTypeName(), 0xb0);
        fields.push(field);
        fields.lock.unlock();
        D_580f558 = FUN_00cbb0e0(D_5945a38, followCameraName(), baseCameraName().index, 0xc0,
                                 &fields, 0x100, FUN_0061c160, FUN_0061c320, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FixCamera" under "BaseCamera" (0x160 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "pos" at +0x60 (kind 0x7, flags 0x0); "rot" at +0x70 (kind 0x7, flags 0x0); "fov" at +0x80 (kind 0x4, flags 0x0); "targetOfs" at +0x90 (kind 0x7, flags 0x0); "moveSpd0" at +0xa8 (kind 0x4, flags 0x0); "moveSpd1" at +0xac (kind 0x4, flags 0x0); "moveTime0" at +0xb0 (kind 0x4, flags 0x0); "moveTime1" at +0xb4 (kind 0x4, flags 0x0); "rotSpd" at +0xbc (kind 0x4, flags 0x0); "filterCheckRadius" at +0xc0 (kind 0x4, flags 0x0); "filter" at +0xc4 (kind 0x1, flags 0x0, on the table filterNames); "flags" at +0xc8 (kind 0x1, flags 0x0, on the table flagsNames); "controllerId" at +0xcc (kind 0x0, flags 0x0); "posOmega" at +0xd0 (kind 0x4, flags 0x0); "rotOmega" at +0xd4 (kind 0x4, flags 0x0); then the registry's entry (0x5ffd23) */
inline void registerFixCamera()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580f2d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("pos", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x7, 0x0, Name("rot", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("fov", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x0, Name("targetOfs", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveSpd0", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveSpd1", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveTime0", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveTime1", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotSpd", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("filterCheckRadius", false), noTypeName(), 0xc0);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("filter", false), 0xc4);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames0580f2f8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("WithTarget"), 0, 0, 0);
            flagsTable.set(Name("FilterCheck"), 1, 0, 0);
            flagsTable.set(Name("DebugDispNoZ"), 2, 0, 0);
            flagsTable.set(Name("PS3Move"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0xc8);
        fields.push(field);
        field.set(0x0, 0x0, Name("controllerId", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("posOmega", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotOmega", false), noTypeName(), 0xd4);
        fields.push(field);
        fields.lock.unlock();
        D_580f2d8 = FUN_00cbb0e0(D_5945a38, fixCameraName(), baseCameraName().index, 0x160, &fields,
                                 0x100, FUN_0061ab50, FUN_0061adb0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "PointingCamera" under "BaseCamera" (0xb00 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "mode" at +0x300 (kind 0x0, flags 0x1, on the table modeNames); "step" at +0x304 (kind 0x0, flags 0x1, on the table stepNames); "param" at +0x60 (kind 0xc, flags 0x0); "interpCurve" at +0x70 (kind 0xc, flags 0x0); "zoomInCurve" at +0x78 (kind 0xc, flags 0x0); "zoomOutCurve" at +0x80 (kind 0xc, flags 0x0); "isChasePulse" at +0x34c (kind 0x0, flags 0x0); "isImpactPulse" at +0x350 (kind 0x0, flags 0x0); "pulseObj" at +0x358 (kind 0xc, flags 0x0); "pvInvisibleTimer" at +0x510 (kind 0x4, flags 0x1); "pvLengthWaitTimer" at +0x514 (kind 0x4, flags 0x1); "pvBackSpace" at +0x518 (kind 0x4, flags 0x1); "pvRangeRatio" at +0x51c (kind 0x4, flags 0x1); then the registry's entry (0x60199d) */
inline void registerPointingCamera()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5813f50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &modeTable = modeNames058141c0();
        if (modeTable.size() == 0) {
            modeTable.add(Name("Pointing"), 0);
            modeTable.add(Name("PointingOnCondor"), 1);
            modeTable.add(Name("Trigger"), 2);
            modeTable.add(Name("TriggerOnCondor"), 2);
        }
        field.setNamed(0x0, 0x1, &modeTable, Name("mode", false), 0x300);
        fields.push(field);
        Object016cb078 &stepTable = stepNames05814200();
        if (stepTable.size() == 0) {
            stepTable.add(Name("Ready"), 0);
            stepTable.add(Name("Aiming"), 1);
            stepTable.add(Name("GazeTrico"), 2);
            stepTable.add(Name("ChasePulse"), 3);
            stepTable.add(Name("EyeContact"), 4);
            stepTable.add(Name("PulseView"), 5);
        }
        field.setNamed(0x0, 0x1, &stepTable, Name("step", false), 0x304);
        fields.push(field);
        field.set(0xc, 0x0, Name("param", false), pointingCameraParamName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x0, Name("interpCurve", false), D_5949950[0], 0x70);
        fields.push(field);
        field.set(0xc, 0x0, Name("zoomInCurve", false), D_5949950[0], 0x78);
        fields.push(field);
        field.set(0xc, 0x0, Name("zoomOutCurve", false), D_5949950[0], 0x80);
        fields.push(field);
        field.set(0x0, 0x0, Name("isChasePulse", false), noTypeName(), 0x34c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isImpactPulse", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0xc, 0x0, Name("pulseObj", false), entityName(), 0x358);
        fields.push(field);
        field.set(0x4, 0x1, Name("pvInvisibleTimer", false), noTypeName(), 0x510);
        fields.push(field);
        field.set(0x4, 0x1, Name("pvLengthWaitTimer", false), noTypeName(), 0x514);
        fields.push(field);
        field.set(0x4, 0x1, Name("pvBackSpace", false), noTypeName(), 0x518);
        fields.push(field);
        field.set(0x4, 0x1, Name("pvRangeRatio", false), noTypeName(), 0x51c);
        fields.push(field);
        fields.lock.unlock();
        D_5813f50 = FUN_00cbb0e0(D_5945a38, pointingCameraName(), baseCameraName().index, 0xb00,
                                 &fields, 0x100, FUN_006908d0, FUN_00690a20, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AnimationCamera" under "BaseCamera" (0x1d0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x148 (kind 0x1, flags 0x0, on the table flagsNames); "interpIn" at +0x130 (kind 0x4, flags 0x0); "interpOut" at +0x134 (kind 0x4, flags 0x0); "interpCam" at +0x138 (kind 0x4, flags 0x0); "rodPitch" at +0x140 (kind 0x4, flags 0x0); "rodYaw" at +0x144 (kind 0x4, flags 0x0); "parentName" at +0x14c (kind 0xa, flags 0x0); "callbackFunc" at +0x150 (kind 0xa, flags 0x0); "inputEuler" at +0x120 (kind 0x7, flags 0x1); then the registry's entry (0x602dc9) */
inline void registerAnimationCamera()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5830d20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05830d48();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("CutIn"), 0, 0, 0);
            flagsTable.set(Name("CutOut"), 1, 0, 0);
            flagsTable.set(Name("RodLocal"), 2, 0, 0);
            flagsTable.set(Name("Loop"), 3, 0, 0);
            flagsTable.set(Name("JointNext"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpIn", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpOut", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x4, 0x0, Name("interpCam", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodPitch", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodYaw", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0xa, 0x0, Name("parentName", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0xa, 0x0, Name("callbackFunc", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x7, 0x1, Name("inputEuler", false), noTypeName(), 0x120);
        fields.push(field);
        fields.lock.unlock();
        D_5830d20 = FUN_00cbb0e0(D_5945a38, animationCameraName(), baseCameraName().index, 0x1d0,
                                 &fields, 0x100, FUN_00afa2f0, FUN_00afa580, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CameraShakeExt" under "EntityExt" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "paramName" at +0x40 (kind 0xa, flags 0x0); "pos" at +0x50 (kind 0x7, flags 0x0); "scale" at +0x60 (kind 0x4, flags 0x0); "inRange" at +0x64 (kind 0x4, flags 0x0); "outRange" at +0x68 (kind 0x4, flags 0x0); "flags" at +0x74 (kind 0x1, flags 0x0, on the table flagsNames); "status" at +0x80 (kind 0x1, flags 0x0, on the table statusNames); then the registry's entry (0x603e83) */
inline void registerCameraShakeExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580e880) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &statusTable = statusNames0580e890();
        if (statusTable.size() == 0)
            statusTable.set(Name("Start"), 0, 0, 0);
        Object016c7020 &flagsTable = flagsNames0580e9b8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Blur"), 0, 0, 0);
            flagsTable.set(Name("Disp"), 1, 0, 0);
        }
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x0, Name("pos", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("scale", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("inRange", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("outRange", false), noTypeName(), 0x68);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x74);
        fields.push(field);
        field.setNamed(0x1, 0x0, &statusTable, Name("status", false), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_580e880 = FUN_00cbb0e0(D_5945a38, cameraShakeExtName(), entityExtName().index, 0x90,
                                 &fields, 0x100, FUN_00617420, FUN_006175b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CameraTargetExt" under "EntityExt" (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "type" at +0x34 (kind 0x0, flags 0x0, on the table typeNames); then the registry's entry (0x6046b0) */
inline void registerCameraTargetExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580ec28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &typeTable = typeNames0580ec38();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Boy"), 0);
            typeTable.add(Name("Trico"), 1);
            typeTable.add(Name("Arico"), 2);
            typeTable.add(Name("Soldier"), 3);
            typeTable.add(Name("Other"), 4);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_580ec28 = FUN_00cbb0e0(D_5945a38, cameraTargetExtName(), entityExtName().index, 0x38,
                                 &fields, 0x100, FUN_00617960, FUN_00617ae0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CameraEditorMngr" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "editors" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0x604baf) */
inline void registerCameraEditorMngr()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580edd0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("editors", false), cameraEditorName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_580edd0 = FUN_00cbb0e0(D_5945a38, cameraEditorMngrName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00617f30, FUN_006180b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CameraEditor" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "dbgGeom" at +0x28 (kind 0xc, flags 0x2); then the registry's entry (0x6050af) */
inline void registerCameraEditor()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580edc8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x2, Name("dbgGeom", false), debugGeometryName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_580edc8 = FUN_00cbb0e0(D_5945a38, cameraEditorName(), D_5949950[0].index, 0x30, &fields,
                                 0x100, FUN_00617f10, FUN_00617f20, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GcObjVolEditor" under "CameraEditor" (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "editorName" at +0x30 (kind 0xa, flags 0x0); "selectedObj" at +0x38 (kind 0xc, flags 0x0); "selectedVol" at +0x40 (kind 0xc, flags 0x0); "axisLength" at +0x48 (kind 0x4, flags 0x0); "noteLength" at +0x4c (kind 0x4, flags 0x0); "dispAttr" at +0x54 (kind 0x1, flags 0x0, on the table dispAttrNames); "dispFlags" at +0x50 (kind 0x1, flags 0x0, on the table dispFlagsNames); then the registry's entry (0x6065e9) */
inline void registerGcObjVolEditor()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580ef28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("editorName", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("selectedObj", false), entityName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("selectedVol", false), objectArrayName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("axisLength", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("noteLength", false), noTypeName(), 0x4c);
        fields.push(field);
        Object016c7020 &dispFlagsTable = dispFlagsNames0580ef38();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("Name"), 0, 0, 0);
            dispFlagsTable.set(Name("Axis"), 1, 0, 0);
            dispFlagsTable.set(Name("LocalAxis"), 2, 0, 0);
            dispFlagsTable.set(Name("Child"), 3, 0, 0);
            dispFlagsTable.set(Name("SelectedVolume"), 4, 0, 0);
            dispFlagsTable.set(Name("AllVolume"), 5, 0, 0);
        }
        Object016c7020 &dispAttrTable = dispAttrNames0580f060();
        if (dispAttrTable.size() == 0) {
            dispAttrTable.set(Name("CamColl"), 0, 0, 0);
            dispAttrTable.set(Name("RodAvoid"), 1, 0, 0);
            dispAttrTable.set(Name("ChkScaleY"), 2, 0, 0);
            dispAttrTable.set(Name("CamOut"), 3, 0, 0);
            dispAttrTable.set(Name("SafeArea"), 4, 0, 0);
            dispAttrTable.set(Name("Original"), 5, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispAttrTable, Name("dispAttr", false), 0x54);
        fields.push(field);
        field.setNamed(0x1, 0x0, &dispFlagsTable, Name("dispFlags", false), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_580ef28 = FUN_00cbb0e0(D_5945a38, gcObjVolEditorName(), cameraEditorName().index, 0x58,
                                 &fields, 0x100, FUN_006187d0, FUN_00618970, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the camera conditions' script functions (func_00640dc0.cpp) */
int FUN_00641d30(lua_State *state);
int FUN_00641e40(lua_State *state);
int FUN_00641f20(lua_State *state);

/* derived name: the registrations of "BaseCamera" and "GcObjectVolume" and "FollowCamera" and "FixCamera" and "PointingCamera" and "AnimationCamera" and "CameraShakeExt" and "CameraTargetExt" and "CameraEditorMngr" and "CameraEditor" and "GcObjVolEditor", in this order, with the camera conditions' script functions registered after FUN_006720d0 (0x5fd4df) when the registry is there */
void FUN_005fb1d0()
{
    FUN_005f3970();
    registerBaseCamera();
    FUN_006286c0();
    FUN_0061d140();
    FUN_00657410();
    FUN_00681d50();
    FUN_006233e0();
    registerGcObjectVolume();
    FUN_006720d0();
    if (Object016b89c8 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "CameraCondUpdateActiveParam", FUN_00641d30, "");
        FUN_00c87e30(functions, "CameraCondIsCameraMode", FUN_00641e40, "");
        FUN_00c87e30(functions, "CameraCondIsCameraMarker", FUN_00641f20, "");
    }
    registerFollowCamera();
    registerFixCamera();
    FUN_00685ef0();
    registerPointingCamera();
    registerAnimationCamera();
    registerCameraShakeExt();
    registerCameraTargetExt();
    registerCameraEditorMngr();
    registerCameraEditor();
    registerGcObjVolEditor();
}
