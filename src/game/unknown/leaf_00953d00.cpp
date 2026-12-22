/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00953a30.cpp, leaf_00953cf0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00953a30(void *, const Name &name);
void FUN_00953cf0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of TricoParticleRenderingNormal */
extern Type00503fb0 *D_5821210; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0x958243): D_17ac6c0, its vptr 0x16ccd98 (read at 0x17ac6c0), an 8-byte object: the next word,
 * 0x17ac6c8, is another such object's (lea at 0x934f6f); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016ccd88;
extern Object016ccd88 D_17ac6c0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58216f8 (guard 0x58216f0), 0x5821708 (guard 0x5821700), 0x58212f8 (guard 0x58212f0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &extraMaterialDataName() /* derived name */
{
    static Name D_58216f8("ExtraMaterialData", false);
    return D_58216f8;
}

inline const Name &tricoParticleRenderingNormalName() /* derived name */
{
    static Name D_5821708("TricoParticleRenderingNormal", false);
    return D_5821708;
}

inline const Name &particleRenderObjectInformationName() /* derived name */
{
    static Name D_58212f8("ParticleRenderObjectInformation", false);
    return D_58212f8;
}

/* derived names: the named values of "lighting", "lightingOption", "useProbeLighting", "shadow", "shadowFlag", "clip", "heightFog", "doubleSide", "refraction", "alphaByAngle": guarded static tables (0x5821308, guard 0x5821300, vtable 0x16c73f0; 0x5821340, guard 0x5821338, vtable 0x16c7020; 0x5821468, guard 0x5821460, vtable 0x16c73f0; 0x58214a0, guard 0x5821498, vtable 0x16c73a8; 0x58214e0, guard 0x58214d8, vtable 0x16c7020; 0x5821608, guard 0x5821600, vtable 0x16c72e0; 0x5821638, guard 0x5821630, vtable 0x16c72e0; 0x5821668, guard 0x5821660, vtable 0x16c72e0; 0x5821698, guard 0x5821690, vtable 0x16c72e0; 0x58216c8, guard 0x58216c0, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &lightingNames05821308() /* derived name */
{
    static Object016c73f0 D_5821308;
    return D_5821308;
}

inline Object016c7020 &lightingOptionNames05821340() /* derived name */
{
    static Object016c7020 D_5821340;
    return D_5821340;
}

inline Object016c73f0 &useProbeLightingNames05821468() /* derived name */
{
    static Object016c73f0 D_5821468;
    return D_5821468;
}

inline Object016c73a8 &shadowNames058214a0() /* derived name */
{
    static Object016c73a8 D_58214a0;
    return D_58214a0;
}

inline Object016c7020 &shadowFlagNames058214e0() /* derived name */
{
    static Object016c7020 D_58214e0;
    return D_58214e0;
}

inline Object016c72e0 &clipNames05821608() /* derived name */
{
    static Object016c72e0 D_5821608;
    return D_5821608;
}

inline Object016c72e0 &heightFogNames05821638() /* derived name */
{
    static Object016c72e0 D_5821638;
    return D_5821638;
}

inline Object016c72e0 &doubleSideNames05821668() /* derived name */
{
    static Object016c72e0 D_5821668;
    return D_5821668;
}

inline Object016c72e0 &refractionNames05821698() /* derived name */
{
    static Object016c72e0 D_5821698;
    return D_5821698;
}

inline Object016c72e0 &alphaByAngleNames058216c8() /* derived name */
{
    static Object016c72e0 D_58216c8;
    return D_58216c8;
}

/* derived names: the registration of the class "TricoParticleRenderingNormal" under "ParticleRenderObjectInformation" (0x108 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "pivot" at +0x78 (kind 0x5, third word 48); "depthFadeNearCoff" at +0x80 (kind 0x4, third word
 * 48); "depthFadeFarCoff" at +0x84 (kind 0x4, third word 48); "lighting" at +0x90 (kind 0x0, third
 * word 48, on the table lightingNames); "lightingOption" at +0x94 (kind 0x1, third word 48, on the
 * table lightingOptionNames); "useProbeLighting" at +0x98 (kind 0x0, third word 48, on the table
 * useProbeLightingNames); "shadow" at +0x9c (kind 0x0, flags 0x200, third word 48, on the table
 * shadowNames); "shadowFlag" at +0xdc (kind 0x1, third word 48, on the table shadowFlagNames);
 * "blurRatio" at +0xe0 (kind 0x4, third word 48); "cameraBlurRatio" at +0xe4 (kind 0x4, third word
 * 48); "clip" at +0xa0 (kind 0x0, third word 48, on the table clipNames); "shCoff" at +0xb8 (kind
 * 0x4, third word 48); "sunCoff" at +0xa8 (kind 0x4, third word 48); "sunPenetration" at +0xac
 * (kind 0x4, third word 48); "lightShaftScale" at +0xb0 (kind 0x4, flags 0x200, third word 48);
 * "specularIntensity" at +0xb4 (kind 0x4, third word 48); "ambientCoff" at +0xb8 (kind 0x4, flags
 * 0x1, third word 48); "diffuseCoff" at +0xbc (kind 0x4, third word 48); "fogCoff" at +0xc0 (kind
 * 0x4, third word 48); "heightFog" at +0xc4 (kind 0x0, third word 48, on the table heightFogNames);
 * "bumpScale" at +0xc8 (kind 0x4, third word 48); "doubleSide" at +0xcc (kind 0x0, third word 48,
 * on the table doubleSideNames); "softDepth" at +0xd0 (kind 0x4, flags 0x1, third word 48);
 * "depthCoff" at +0x88 (kind 0x5, third word 48); "morphIn" at +0xd4 (kind 0x4, third word 48);
 * "morphOut" at +0xd8 (kind 0x4, third word 48); "intensity" at +0xa4 (kind 0x4, third word 48);
 * "roughnessScale" at +0xe8 (kind 0x4, third word 48); "refraction" at +0xec (kind 0x0, third word
 * 48, on the table refractionNames); "alphaByAngle" at +0xf0 (kind 0x0, third word 48, on the table
 * alphaByAngleNames); "alphaByAngleStart" at +0xf4 (kind 0x4, third word 48); "alphaByAngleCurve"
 * at +0xf8 (kind 0x4, third word 48); "rippleDepthAlpha" at +0xfc (kind 0x4, third word 48);
 * "extraMtrlData" at +0x100 (kind 0xc, flags 0x14, third word 48); then the registry's entry
 * (0x95828a) */
void FUN_00953d00()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5821210) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0x0, Name("pivot", false), noTypeName(), 0x78, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("depthFadeNearCoff", false), noTypeName(), 0x80, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("depthFadeFarCoff", false), noTypeName(), 0x84, 48);
        fields.push(field);
        Object016c73f0 &lightingTable = lightingNames05821308();
        if (lightingTable.size() == 0) {
            lightingTable.add(Name("Off"), 0);
            lightingTable.add(Name("On"), 1);
            lightingTable.add(Name("OnPlusSH"), 2);
        }
        field.setNamed(0x0, 0x0, &lightingTable, Name("lighting", false), 0x90, 48);
        fields.push(field);
        Object016c7020 &lightingOptionTable = lightingOptionNames05821340();
        if (lightingOptionTable.size() == 0) {
            lightingOptionTable.set(Name("SimpleShadow"), 0, 0, 0);
            lightingOptionTable.set(Name("SimpleLighting"), 1, 0, 0);
            lightingOptionTable.set(Name("SimpleLightingPlusSH"), 2, 0, 0);
            lightingOptionTable.set(Name("SimpleSHPlusNormalSun"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &lightingOptionTable, Name("lightingOption", false), 0x94, 48);
        fields.push(field);
        Object016c73f0 &useProbeLightingTable = useProbeLightingNames05821468();
        if (useProbeLightingTable.size() == 0) {
            useProbeLightingTable.add(Name("Off"), 0);
            useProbeLightingTable.add(Name("On"), 1);
        }
        field.setNamed(0x0, 0x0, &useProbeLightingTable, Name("useProbeLighting", false), 0x98, 48);
        fields.push(field);
        Object016c73a8 &shadowTable = shadowNames058214a0();
        if (shadowTable.size() == 0) {
            shadowTable.add(Name("Disable"), 0);
            shadowTable.add(Name("Enable"), 1);
            shadowTable.add(Name("spotLight"), 2);
            shadowTable.add(Name("All"), 3);
        }
        field.setNamed(0x0, 0x200, &shadowTable, Name("shadow", false), 0x9c, 48);
        fields.push(field);
        Object016c7020 &shadowFlagTable = shadowFlagNames058214e0();
        if (shadowFlagTable.size() == 0) {
            shadowFlagTable.set(Name("SunLight"), 0, 0, 0);
            shadowFlagTable.set(Name("PointLight"), 1, 0, 0);
            shadowFlagTable.set(Name("SpotLight"), 2, 0, 0);
            shadowFlagTable.set(Name("All"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &shadowFlagTable, Name("shadowFlag", false), 0xdc, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("blurRatio", false), noTypeName(), 0xe0, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraBlurRatio", false), noTypeName(), 0xe4, 48);
        fields.push(field);
        Object016c72e0 &clipTable = clipNames05821608();
        if (clipTable.size() == 0) {
            clipTable.add(Name("Disable"), 0);
            clipTable.add(Name("scaleForAvoidClip"), 1);
        }
        field.setNamed(0x0, 0x0, &clipTable, Name("clip", false), 0xa0, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("shCoff", false), noTypeName(), 0xb8, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunCoff", false), noTypeName(), 0xa8, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("sunPenetration", false), noTypeName(), 0xac, 48);
        fields.push(field);
        field.set(0x4, 0x200, Name("lightShaftScale", false), noTypeName(), 0xb0, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("specularIntensity", false), noTypeName(), 0xb4, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("ambientCoff", false), noTypeName(), 0xb8, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("diffuseCoff", false), noTypeName(), 0xbc, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("fogCoff", false), noTypeName(), 0xc0, 48);
        fields.push(field);
        Object016c72e0 &heightFogTable = heightFogNames05821638();
        if (heightFogTable.size() == 0) {
            heightFogTable.add(Name("Disable"), 0);
            heightFogTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &heightFogTable, Name("heightFog", false), 0xc4, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("bumpScale", false), noTypeName(), 0xc8, 48);
        fields.push(field);
        Object016c72e0 &doubleSideTable = doubleSideNames05821668();
        if (doubleSideTable.size() == 0) {
            doubleSideTable.add(Name("Disable"), 0);
            doubleSideTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &doubleSideTable, Name("doubleSide", false), 0xcc, 48);
        fields.push(field);
        field.set(0x4, 0x1, Name("softDepth", false), noTypeName(), 0xd0, 48);
        fields.push(field);
        field.set(0x5, 0x0, Name("depthCoff", false), noTypeName(), 0x88, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("morphIn", false), noTypeName(), 0xd4, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("morphOut", false), noTypeName(), 0xd8, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("intensity", false), noTypeName(), 0xa4, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("roughnessScale", false), noTypeName(), 0xe8, 48);
        fields.push(field);
        Object016c72e0 &refractionTable = refractionNames05821698();
        if (refractionTable.size() == 0) {
            refractionTable.add(Name("Disable"), 0);
            refractionTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &refractionTable, Name("refraction", false), 0xec, 48);
        fields.push(field);
        Object016c72e0 &alphaByAngleTable = alphaByAngleNames058216c8();
        if (alphaByAngleTable.size() == 0) {
            alphaByAngleTable.add(Name("Disable"), 0);
            alphaByAngleTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &alphaByAngleTable, Name("alphaByAngle", false), 0xf0, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("alphaByAngleStart", false), noTypeName(), 0xf4, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("alphaByAngleCurve", false), noTypeName(), 0xf8, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("rippleDepthAlpha", false), noTypeName(), 0xfc, 48);
        fields.push(field);
        field.set(0xc, 0x14, Name("extraMtrlData", false), extraMaterialDataName(), 0x100, 48);
        fields.push(field);
        fields.lock.unlock();
        D_5821210 = FUN_00cbb0e0(D_5945a38, tricoParticleRenderingNormalName(),
                                 particleRenderObjectInformationName().index, 0x108, &fields, 0x100,
                                 FUN_00953a30, FUN_00953cf0, &D_17ac6c0, 0);
    }
    D_16dc090 = saved;
}
