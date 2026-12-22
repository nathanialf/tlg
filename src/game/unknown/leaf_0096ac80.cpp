/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0096a910.cpp, leaf_0096ac70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0096a910(void *, const Name &name);
void FUN_0096ac70(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of TricoParticleSimulatorNormal */
extern Type00503fb0 *D_5821c10; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5821eb8 (guard 0x5821eb0), 0x5821c58 (guard 0x5821c50)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &tricoParticleSimulatorNormalName() /* derived name */
{
    static Name D_5821eb8("TricoParticleSimulatorNormal", false);
    return D_5821eb8;
}

inline const Name &particleUpdateObjectInformationName() /* derived name */
{
    static Name D_5821c58("ParticleUpdateObjectInformation", false);
    return D_5821c58;
}

/* derived names: the named values of "lighting", "shadow", "shadowFlag", "clip", "heightFog", "doubleSide", "rule": guarded static tables (0x5821c68, guard 0x5821c60, vtable 0x16c73f0; 0x5821ca0, guard 0x5821c98, vtable 0x16c72e0; 0x5821cd0, guard 0x5821cc8, vtable 0x16c7020; 0x5821df8, guard 0x5821df0, vtable 0x16c72e0; 0x5821e28, guard 0x5821e20, vtable 0x16c72e0; 0x5821e58, guard 0x5821e50, vtable 0x16c72e0; 0x5821e88, guard 0x5821e80, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &lightingNames05821c68() /* derived name */
{
    static Object016c73f0 D_5821c68;
    return D_5821c68;
}

inline Object016c72e0 &shadowNames05821ca0() /* derived name */
{
    static Object016c72e0 D_5821ca0;
    return D_5821ca0;
}

inline Object016c7020 &shadowFlagNames05821cd0() /* derived name */
{
    static Object016c7020 D_5821cd0;
    return D_5821cd0;
}

inline Object016c72e0 &clipNames05821df8() /* derived name */
{
    static Object016c72e0 D_5821df8;
    return D_5821df8;
}

inline Object016c72e0 &heightFogNames05821e28() /* derived name */
{
    static Object016c72e0 D_5821e28;
    return D_5821e28;
}

inline Object016c72e0 &doubleSideNames05821e58() /* derived name */
{
    static Object016c72e0 D_5821e58;
    return D_5821e58;
}

inline Object016c72e0 &ruleNames05821e88() /* derived name */
{
    static Object016c72e0 D_5821e88;
    return D_5821e88;
}

/* derived names: the registration of the class "TricoParticleSimulatorNormal" under "ParticleUpdateObjectInformation" (0x180 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "pivot" at +0xe8 (kind 0x5, flags 0x1, third word 48); "depthFadeNearCoff" at +0xf0 (kind 0x4,
 * flags 0x1, third word 48); "depthFadeFarCoff" at +0xf4 (kind 0x4, flags 0x1, third word 48);
 * "lighting" at +0x100 (kind 0x0, flags 0x1, third word 48, on the table lightingNames); "shadow"
 * at +0x10c (kind 0x0, flags 0x201, third word 48, on the table shadowNames); "shadowFlag" at
 * +0x14c (kind 0x1, flags 0x1, third word 48, on the table shadowFlagNames); "clip" at +0x110 (kind
 * 0x0, flags 0x1, third word 48, on the table clipNames); "sunCoff" at +0x118 (kind 0x4, flags 0x1,
 * third word 48); "sunPenetration" at +0x11c (kind 0x4, flags 0x1, third word 48);
 * "lightShaftScale" at +0x120 (kind 0x4, flags 0x1, third word 48); "ambientCoff" at +0x128 (kind
 * 0x4, flags 0x1, third word 48); "diffuseCoff" at +0x12c (kind 0x4, flags 0x1, third word 48);
 * "fogCoff" at +0x130 (kind 0x4, flags 0x1, third word 48); "heightFog" at +0x134 (kind 0x0, flags
 * 0x1, third word 48, on the table heightFogNames); "bumpScale" at +0x138 (kind 0x4, flags 0x1,
 * third word 48); "doubleSide" at +0x13c (kind 0x0, flags 0x1, third word 48, on the table
 * doubleSideNames); "morphIn" at +0x144 (kind 0x4, flags 0x1, third word 48); "morphOut" at +0x148
 * (kind 0x4, flags 0x1, third word 48); "speedCoff" at +0xa0 (kind 0x4, third word 16); "scaleCoff"
 * at +0xa4 (kind 0x5, third word 16); "scaleLowInit" at +0xac (kind 0x5, third word 16);
 * "instanceScaleCoff" at +0xb4 (kind 0x5, third word 16); "instanceScaleOffsetResistance" at +0xbc
 * (kind 0x5, third word 16); "rotateCoff" at +0xc4 (kind 0x4, third word 16);
 * "rotateLowInitVelocity" at +0xc8 (kind 0x4, third word 16); "alignAttractive" at +0xcc (kind 0x4,
 * third word 16); "folloupRate" at +0xd0 (kind 0x4, third word 16); "acceleration" at +0x90 (kind
 * 0x7, third word 16); "rule" at +0xe0 (kind 0x0, flags 0x1, third word 16, on the table
 * ruleNames); then the registry's entry (0x96e47f) */
void FUN_0096ac80()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5821c10) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0x1, Name("pivot", false), noTypeName(), 0xe8, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("depthFadeNearCoff", false), noTypeName(), 0xf0, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("depthFadeFarCoff", false), noTypeName(), 0xf4, 48);
        fields.push(field);
        Object016c73f0 &lightingTable = lightingNames05821c68();
        if (lightingTable.size() == 0) {
            lightingTable.add(Name("Off"), 0);
            lightingTable.add(Name("On"), 1);
            lightingTable.add(Name("OnPlusSH"), 2);
        }
        field.setNamed(0x0, 0x1, &lightingTable, Name("lighting", false), 0x100, 48);
        fields.push(field);
        Object016c72e0 &shadowTable = shadowNames05821ca0();
        if (shadowTable.size() == 0) {
            shadowTable.add(Name("Disable"), 0);
            shadowTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x201, &shadowTable, Name("shadow", false), 0x10c, 48);
        fields.push(field);
        Object016c7020 &shadowFlagTable = shadowFlagNames05821cd0();
        if (shadowFlagTable.size() == 0) {
            shadowFlagTable.set(Name("SunLight"), 0, 0, 0);
            shadowFlagTable.set(Name("PointLight"), 1, 0, 0);
            shadowFlagTable.set(Name("SpotLight"), 2, 0, 0);
            shadowFlagTable.set(Name("All"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x1, &shadowFlagTable, Name("shadowFlag", false), 0x14c, 48);
        fields.push(field);
        Object016c72e0 &clipTable = clipNames05821df8();
        if (clipTable.size() == 0) {
            clipTable.add(Name("Disable"), 0);
            clipTable.add(Name("scaleForAvoidClip"), 1);
        }
        field.setNamed(0x0, 0x1, &clipTable, Name("clip", false), 0x110, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("sunCoff", false), noTypeName(), 0x118, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("sunPenetration", false), noTypeName(), 0x11c, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("lightShaftScale", false), noTypeName(), 0x120, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("ambientCoff", false), noTypeName(), 0x128, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("diffuseCoff", false), noTypeName(), 0x12c, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("fogCoff", false), noTypeName(), 0x130, 48);
        fields.push(field);
        Object016c72e0 &heightFogTable = heightFogNames05821e28();
        if (heightFogTable.size() == 0) {
            heightFogTable.add(Name("Disable"), 0);
            heightFogTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x1, &heightFogTable, Name("heightFog", false), 0x134, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("bumpScale", false), noTypeName(), 0x138, 48);
        fields.push(field);
        Object016c72e0 &doubleSideTable = doubleSideNames05821e58();
        if (doubleSideTable.size() == 0) {
            doubleSideTable.add(Name("Disable"), 0);
            doubleSideTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x1, &doubleSideTable, Name("doubleSide", false), 0x13c, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("morphIn", false), noTypeName(), 0x144, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("morphOut", false), noTypeName(), 0x148, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("speedCoff", false), noTypeName(), 0xa0, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("scaleCoff", false), noTypeName(), 0xa4, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("scaleLowInit", false), noTypeName(), 0xac, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("instanceScaleCoff", false), noTypeName(), 0xb4, 16);
        fields.push(field);
        field.set(0x5, 0x0, Name("instanceScaleOffsetResistance", false), noTypeName(), 0xbc, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotateCoff", false), noTypeName(), 0xc4, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotateLowInitVelocity", false), noTypeName(), 0xc8, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("alignAttractive", false), noTypeName(), 0xcc, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("folloupRate", false), noTypeName(), 0xd0, 16);
        fields.push(field);
        field.set(0x7, 0x0, Name("acceleration", false), noTypeName(), 0x90, 16);
        fields.push(field);
        Object016c72e0 &ruleTable = ruleNames05821e88();
        if (ruleTable.size() == 0) {
            ruleTable.add(Name("Old"), 0);
            ruleTable.add(Name("New"), 1);
        }
        field.setNamed(0x0, 0x1, &ruleTable, Name("rule", false), 0xe0, 16);
        fields.push(field);
        fields.lock.unlock();
        D_5821c10 = FUN_00cbb0e0(D_5945a38, tricoParticleSimulatorNormalName(),
                                 particleUpdateObjectInformationName().index, 0x180, &fields, 0x100,
                                 FUN_0096a910, FUN_0096ac70, 0, 0);
    }
    D_16dc090 = saved;
}
