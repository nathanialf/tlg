/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00623110.cpp, leaf_006233d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00623110(void *, const Name &name);
void FUN_006233d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CameraNoticeParam */
extern Type00503fb0 *D_580f6b0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x580fb48 (guard 0x580fb40)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &cameraNoticeParamName() /* derived name */
{
    static Name D_580fb48("CameraNoticeParam", false);
    return D_580fb48;
}

/* derived names: the named values of "flags", "targetType", "posType", "ofsType", "rodLengthType": guarded static tables (0x580f938, guard 0x580f930, vtable 0x16c7020; 0x580fa60, guard 0x580fa58, vtable 0x16cb078; 0x580fab0, guard 0x580faa8, vtable 0x16c73f0; 0x580fae8, guard 0x580fae0, vtable 0x16c72e0; 0x580fb18, guard 0x580fb10, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0580f938() /* derived name */
{
    static Object016c7020 D_580f938;
    return D_580f938;
}

inline Object016cb078 &targetTypeNames0580fa60() /* derived name */
{
    static Object016cb078 D_580fa60;
    return D_580fa60;
}

inline Object016c73f0 &posTypeNames0580fab0() /* derived name */
{
    static Object016c73f0 D_580fab0;
    return D_580fab0;
}

inline Object016c72e0 &ofsTypeNames0580fae8() /* derived name */
{
    static Object016c72e0 D_580fae8;
    return D_580fae8;
}

inline Object016c72e0 &rodLengthTypeNames0580fb18() /* derived name */
{
    static Object016c72e0 D_580fb18;
    return D_580fb18;
}

/* derived names: the registration of the class "CameraNoticeParam" under "Object" (0x150 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x24 (kind 0x1, on the table flagsNames); "targetName" at +0x28 (kind 0xa);
 * "targetType" at +0x2c (kind 0x0, on the table targetTypeNames); "instanceCtxName" at +0x30 (kind
 * 0xa); "posName" at +0x34 (kind 0xa); "posType" at +0x38 (kind 0x0, on the table posTypeNames);
 * "ofs" at +0x40 (kind 0x7); "ofsType" at +0x50 (kind 0x0, on the table ofsTypeNames); "strength"
 * at +0x54 (kind 0x4); "ratio" at +0x58 (kind 0x4); "gazeStr" at +0x5c (kind 0x4); "rodLength" at
 * +0x60 (kind 0x4); "rodLengthType" at +0x64 (kind 0x0, on the table rodLengthTypeNames);
 * "variableRange" at +0x68 (kind 0x5); "variableRatio" at +0x70 (kind 0x4); "variableGazeStr" at
 * +0x74 (kind 0x4); "variableRodLength" at +0x78 (kind 0x4); "variablePitchLimit" at +0x7c (kind
 * 0x5); "variablePitchStr" at +0x88 (kind 0x4); "variablePitchRange" at +0x8c (kind 0x5);
 * "variablePitchFric" at +0x94 (kind 0x5); "variableYawStr" at +0xa0 (kind 0x4); "variableYawRange"
 * at +0xa4 (kind 0x5); "variableYawFric" at +0xac (kind 0x5); "targetDelayPosStr" at +0xb8 (kind
 * 0x4); "targetDelayPosRange" at +0xbc (kind 0x5); "targetDelayPosFric" at +0xc4 (kind 0x5);
 * "waitTime" at +0xcc (kind 0x4); "activeTime" at +0xd0 (kind 0x4); "wipeYawVelDeg" at +0x128 (kind
 * 0x4); "wipeYawRangeDeg" at +0x12c (kind 0x4); "wipeBlackOutTime" at +0x130 (kind 0x4);
 * "wipeEffectTime" at +0x134 (kind 0x4); "wipeGradationWidth" at +0x138 (kind 0x4); "visibleTarget"
 * at +0x110 (kind 0xa, flags 0x10000); "pitchLimit" at +0x104 (kind 0x5); "pitchStr" at +0xd8 (kind
 * 0x4); "pitchRange" at +0xdc (kind 0x5); "pitchFric" at +0xe4 (kind 0x5); "yawStr" at +0xf0 (kind
 * 0x4); "yawRange" at +0xf4 (kind 0x5); "yawFric" at +0xfc (kind 0x5); "paramName" at +0x13c (kind
 * 0xa); "isAvailable" at +0x140 (kind 0x0); then the registry's entry (0x6283ad) */
void FUN_006233e0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_580f6b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0580f938();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("TargetRaycast"), 0, 0, 0);
            flagsTable.set(Name("WaitFirst"), 1, 0, 0);
            flagsTable.set(Name("IgnorePitch"), 2, 0, 0);
            flagsTable.set(Name("IgnoreYaw"), 3, 0, 0);
            flagsTable.set(Name("UseWipe"), 4, 0, 0);
            flagsTable.set(Name("VariableRatio"), 5, 0, 0);
            flagsTable.set(Name("DelayTarget"), 6, 0, 0);
            flagsTable.set(Name("RefTightness"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("targetName", false), noTypeName(), 0x28);
        fields.push(field);
        Object016cb078 &targetTypeTable = targetTypeNames0580fa60();
        if (targetTypeTable.size() == 0) {
            targetTypeTable.add(Name("Specify"), 0);
            targetTypeTable.add(Name("Boy"), 1);
            targetTypeTable.add(Name("Trico"), 2);
            targetTypeTable.add(Name("Arico"), 3);
            targetTypeTable.add(Name("JumpGoal"), 4);
            targetTypeTable.add(Name("GameObject"), 5);
        }
        field.setNamed(0x0, 0x0, &targetTypeTable, Name("targetType", false), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("instanceCtxName", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("posName", false), noTypeName(), 0x34);
        fields.push(field);
        Object016c73f0 &posTypeTable = posTypeNames0580fab0();
        if (posTypeTable.size() == 0) {
            posTypeTable.add(Name("Origin"), 0);
            posTypeTable.add(Name("Bone"), 1);
            posTypeTable.add(Name("Near"), 2);
        }
        field.setNamed(0x0, 0x0, &posTypeTable, Name("posType", false), 0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("ofs", false), noTypeName(), 0x40);
        fields.push(field);
        Object016c72e0 &ofsTypeTable = ofsTypeNames0580fae8();
        if (ofsTypeTable.size() == 0) {
            ofsTypeTable.add(Name("Global"), 0);
            ofsTypeTable.add(Name("Local"), 1);
        }
        field.setNamed(0x0, 0x0, &ofsTypeTable, Name("ofsType", false), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("strength", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("ratio", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeStr", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodLength", false), noTypeName(), 0x60);
        fields.push(field);
        Object016c72e0 &rodLengthTypeTable = rodLengthTypeNames0580fb18();
        if (rodLengthTypeTable.size() == 0) {
            rodLengthTypeTable.add(Name("Add"), 0);
            rodLengthTypeTable.add(Name("Overwrite"), 1);
        }
        field.setNamed(0x0, 0x0, &rodLengthTypeTable, Name("rodLengthType", false), 0x64);
        fields.push(field);
        field.set(0x5, 0x0, Name("variableRange", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("variableRatio", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("variableGazeStr", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("variableRodLength", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x5, 0x0, Name("variablePitchLimit", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("variablePitchStr", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x5, 0x0, Name("variablePitchRange", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x5, 0x0, Name("variablePitchFric", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("variableYawStr", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x5, 0x0, Name("variableYawRange", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x5, 0x0, Name("variableYawFric", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("targetDelayPosStr", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x5, 0x0, Name("targetDelayPosRange", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x5, 0x0, Name("targetDelayPosFric", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("waitTime", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("activeTime", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("wipeYawVelDeg", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x4, 0x0, Name("wipeYawRangeDeg", false), noTypeName(), 0x12c);
        fields.push(field);
        field.set(0x4, 0x0, Name("wipeBlackOutTime", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("wipeEffectTime", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x4, 0x0, Name("wipeGradationWidth", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0xa, 0x10000, Name("visibleTarget", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x5, 0x0, Name("pitchLimit", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x4, 0x0, Name("pitchStr", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x5, 0x0, Name("pitchRange", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x5, 0x0, Name("pitchFric", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x4, 0x0, Name("yawStr", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x5, 0x0, Name("yawRange", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x5, 0x0, Name("yawFric", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x13c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAvailable", false), noTypeName(), 0x140);
        fields.push(field);
        fields.lock.unlock();
        D_580f6b0 = FUN_00cbb0e0(D_5945a38, cameraNoticeParamName(), D_5949950[0].index, 0x150,
                                 &fields, 0x100, FUN_00623110, FUN_006233d0, 0, 0);
    }
    D_16dc090 = saved;
}
