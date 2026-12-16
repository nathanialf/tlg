/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0035b970.cpp, leaf_0035bac0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0035b970(void *, const Name &name);
void FUN_0035bac0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorEyeControl */
extern Type00503fb0 *D_57cf110; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca868 (guard 0x57ca860), 0x57ce7a8 (guard 0x57ce7a0), 0x57cf2f0 (guard 0x57cf2e8), 0x57cf300 (guard 0x57cf2f8), 0x57ccd80 (guard 0x57ccd78)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &materialDefinitionName() /* derived name */
{
    static Name D_57ce7a8("MaterialDefinition", false);
    return D_57ce7a8;
}

inline const Name &condorEyeColorName() /* derived name */
{
    static Name D_57cf2f0("CondorEyeColor", false);
    return D_57cf2f0;
}

inline const Name &lightName() /* derived name */
{
    static Name D_57cf300("Light", false);
    return D_57cf300;
}

inline const Name &condorEyeControlName() /* derived name */
{
    static Name D_57ccd80("CondorEyeControl", false);
    return D_57ccd80;
}

/* derived names: the named values of "eyeColorType", "boyActionFlag", "tapetumReflect": guarded static tables (0x57cf128, guard 0x57cf120, vtable 0x16c7498; 0x57cf190, guard 0x57cf188, vtable 0x16c73f0; 0x57cf1c8, guard 0x57cf1c0, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7498 &eyeColorTypeNames057cf128() /* derived name */
{
    static Object016c7498 D_57cf128;
    return D_57cf128;
}

inline Object016c73f0 &boyActionFlagNames057cf190() /* derived name */
{
    static Object016c73f0 D_57cf190;
    return D_57cf190;
}

inline Object016c7020 &tapetumReflectNames057cf1c8() /* derived name */
{
    static Object016c7020 D_57cf1c8;
    return D_57cf1c8;
}

/* derived names: the registration of the class "CondorEyeControl" under "Object" (0x1b0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "shiftTime" at +0x24 (kind 0x4); "eyeColorType" at +0x2c (kind 0x0, on the table
 * eyeColorTypeNames); "boyActionFlag" at +0x80 (kind 0x0, on the table boyActionFlagNames);
 * "pauseAutoExcite" at +0x88 (kind 0x0); "exciteTime" at +0x58 (kind 0x4); "trustCall" at +0x5c
 * (kind 0x4); "trustStroke" at +0x60 (kind 0x4); "attenExcite" at +0x64 (kind 0x4);
 * "attenAnimation" at +0x68 (kind 0x4); "followSpeed" at +0x6c (kind 0x4); "callIntervalTime" at
 * +0x70 (kind 0x4); "strokeIntervalTime" at +0x78 (kind 0x4); "forceExciteEndTime" at +0x8c (kind
 * 0x4); "tapetumReflect" at +0x30 (kind 0x1, on the table tapetumReflectNames); "tapetumReflectVal"
 * at +0x138 (kind 0x4); "tapetumForceExec" at +0x34 (kind 0x0); "tapetumThreshold" at +0x38 (kind
 * 0x4); "tapetumCheckTime" at +0x3c (kind 0x4); "tapetumThresholdIrrad" at +0x44 (kind 0x4);
 * "irradSamplePosEntity" at +0x48 (kind 0xc); "eyeirisMat" at +0x128 (kind 0xc); "tapetumMat" at
 * +0x130 (kind 0xc); "defaultColor" at +0xa0 (kind 0xc); "exciteColor" at +0xa8 (kind 0xc);
 * "pulseColor" at +0xb0 (kind 0xc); "lightColor" at +0xb8 (kind 0xc); "barrelColor" at +0xc0 (kind
 * 0xc); "tapetumColor" at +0xc8 (kind 0xc); "chargeColor" at +0xd0 (kind 0xc); "manipulatedColor"
 * at +0xd8 (kind 0xc); "eventColor" at +0xe0 (kind 0xc); "leftEyeLight" at +0x140 (kind 0xc);
 * "rightEyeLight" at +0x148 (kind 0xc); "leftEyeLightSpot" at +0x150 (kind 0xc);
 * "rightEyeLightSpot" at +0x158 (kind 0xc); "defaultColorShiftStart" at +0x17c (kind 0x4);
 * "defaultColorShiftEnd" at +0x180 (kind 0x4); "tapetumReflectColor" at +0x184 (kind 0x9);
 * "ocularColorInDark" at +0x18c (kind 0x9); "defaultPointLightIntensityMin" at +0x168 (kind 0x4);
 * "defaultPointLightIntensityMax" at +0x16c (kind 0x4); "defaultSpotLightIntensityMin" at +0x170
 * (kind 0x4); "defaultSpotLightIntensityMax" at +0x174 (kind 0x4); "enableIrradianceTapetum" at
 * +0x1a0 (kind 0x0); "enableDefaultColorControl" at +0x178 (kind 0x0); "forceShiftFlag" at +0x1ac
 * (kind 0x0); "debugDisp" at +0x198 (kind 0x0); "debugEditColor" at +0x19c (kind 0x0); then the
 * registry's entry (0x360e53) */
// NONMATCHING: module only: 4484/4487 in the wide mini with leaf_00d0c810.cpp, leaf_0134c7d0.cpp
// and leaf_0134b170.cpp, 21794 bytes as the base: the family's post-RA residual (the record's
// names zero store after `mov r13d, 1`)
void FUN_0035bad0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57cf110) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("shiftTime", false), noTypeName(), 0x24);
        fields.push(field);
        Object016c7498 &eyeColorTypeTable = eyeColorTypeNames057cf128();
        if (eyeColorTypeTable.size() == 0) {
            eyeColorTypeTable.add(Name("Default"), 0);
            eyeColorTypeTable.add(Name("Excite"), 1);
            eyeColorTypeTable.add(Name("Pulse"), 2);
            eyeColorTypeTable.add(Name("Light"), 3);
            eyeColorTypeTable.add(Name("Barrel"), 4);
            eyeColorTypeTable.add(Name("Tapetum"), 5);
            eyeColorTypeTable.add(Name("Charge"), 6);
            eyeColorTypeTable.add(Name("Manipulated"), 7);
            eyeColorTypeTable.add(Name("Event"), 8);
        }
        field.setNamed(0x0, 0x0, &eyeColorTypeTable, Name("eyeColorType", false), 0x2c);
        fields.push(field);
        Object016c73f0 &boyActionFlagTable = boyActionFlagNames057cf190();
        if (boyActionFlagTable.size() == 0) {
            boyActionFlagTable.add(Name("None"), 0);
            boyActionFlagTable.add(Name("Stroke"), 1);
            boyActionFlagTable.add(Name("Call"), 2);
        }
        field.setNamed(0x0, 0x0, &boyActionFlagTable, Name("boyActionFlag", false), 0x80);
        fields.push(field);
        field.set(0x0, 0x0, Name("pauseAutoExcite", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("exciteTime", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("trustCall", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("trustStroke", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("attenExcite", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("attenAnimation", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("followSpeed", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("callIntervalTime", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("strokeIntervalTime", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("forceExciteEndTime", false), noTypeName(), 0x8c);
        fields.push(field);
        Object016c7020 &tapetumReflectTable = tapetumReflectNames057cf1c8();
        if (tapetumReflectTable.size() == 0)
            tapetumReflectTable.set(Name("Enable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &tapetumReflectTable, Name("tapetumReflect", false), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("tapetumReflectVal", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x0, 0x0, Name("tapetumForceExec", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("tapetumThreshold", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("tapetumCheckTime", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("tapetumThresholdIrrad", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0xc, 0x0, Name("irradSamplePosEntity", false), entityName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("eyeirisMat", false), materialDefinitionName(), 0x128);
        fields.push(field);
        field.set(0xc, 0x0, Name("tapetumMat", false), materialDefinitionName(), 0x130);
        fields.push(field);
        field.set(0xc, 0x0, Name("defaultColor", false), condorEyeColorName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("exciteColor", false), condorEyeColorName(), 0xa8);
        fields.push(field);
        field.set(0xc, 0x0, Name("pulseColor", false), condorEyeColorName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x0, Name("lightColor", false), condorEyeColorName(), 0xb8);
        fields.push(field);
        field.set(0xc, 0x0, Name("barrelColor", false), condorEyeColorName(), 0xc0);
        fields.push(field);
        field.set(0xc, 0x0, Name("tapetumColor", false), condorEyeColorName(), 0xc8);
        fields.push(field);
        field.set(0xc, 0x0, Name("chargeColor", false), condorEyeColorName(), 0xd0);
        fields.push(field);
        field.set(0xc, 0x0, Name("manipulatedColor", false), condorEyeColorName(), 0xd8);
        fields.push(field);
        field.set(0xc, 0x0, Name("eventColor", false), condorEyeColorName(), 0xe0);
        fields.push(field);
        field.set(0xc, 0x0, Name("leftEyeLight", false), lightName(), 0x140);
        fields.push(field);
        field.set(0xc, 0x0, Name("rightEyeLight", false), lightName(), 0x148);
        fields.push(field);
        field.set(0xc, 0x0, Name("leftEyeLightSpot", false), lightName(), 0x150);
        fields.push(field);
        field.set(0xc, 0x0, Name("rightEyeLightSpot", false), lightName(), 0x158);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultColorShiftStart", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultColorShiftEnd", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x9, 0x0, Name("tapetumReflectColor", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x9, 0x0, Name("ocularColorInDark", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultPointLightIntensityMin", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultPointLightIntensityMax", false), noTypeName(), 0x16c);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultSpotLightIntensityMin", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultSpotLightIntensityMax", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableIrradianceTapetum", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableDefaultColorControl", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x0, 0x0, Name("forceShiftFlag", false), noTypeName(), 0x1ac);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugDisp", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugEditColor", false), noTypeName(), 0x19c);
        fields.push(field);
        fields.lock.unlock();
        D_57cf110 = FUN_00cbb0e0(D_5945a38, condorEyeControlName(), D_5949950[0].index, 0x1b0,
                                 &fields, 0x100, FUN_0035b970, FUN_0035bac0, 0, 0);
    }
    D_16dc090 = saved;
}
