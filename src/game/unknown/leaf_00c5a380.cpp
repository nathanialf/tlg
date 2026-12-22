/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016d14a0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00c5a220.cpp, leaf_00c5a370.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c5a220(void *, const Name &name);
void FUN_00c5a370(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Environment */
extern Type00503fb0 *D_59391e8;

/* derived names: guarded name statics (0x581fa70 (guard 0x581fa68), 0x57cf300 (guard 0x57cf2f8), 0x59391f8 (guard 0x59391f0), 0x5939208 (guard 0x5939200), 0x57c9dc8 (guard 0x57c9dc0), 0x5939340 (guard 0x5939338), 0x5939350 (guard 0x5939348), 0x5939360 (guard 0x5939358), 0x5939370 (guard 0x5939368), 0x5939380 (guard 0x5939378), 0x581b3c8 (guard 0x581b3c0), 0x5938320 (guard 0x5938318), 0x59394a8 (guard 0x59394a0), 0x57ca868 (guard 0x57ca860)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &lightName() /* derived name */
{
    static Name D_57cf300("Light", false);
    return D_57cf300;
}

inline const Name &soundContextName() /* derived name */
{
    static Name D_59391f8("SoundContext", false);
    return D_59391f8;
}

inline const Name &indirectVolumeName() /* derived name */
{
    static Name D_5939208("IndirectVolume", false);
    return D_5939208;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &postProcessSettingsName() /* derived name */
{
    static Name D_5939340("PostProcessSettings", false);
    return D_5939340;
}

inline const Name &skyBoxSettingsName() /* derived name */
{
    static Name D_5939350("SkyBoxSettings", false);
    return D_5939350;
}

inline const Name &skinningSettingsName() /* derived name */
{
    static Name D_5939360("SkinningSettings", false);
    return D_5939360;
}

inline const Name &lightingSettingsName() /* derived name */
{
    static Name D_5939370("LightingSettings", false);
    return D_5939370;
}

inline const Name &commonShaderSettingsName() /* derived name */
{
    static Name D_5939380("CommonShaderSettings", false);
    return D_5939380;
}

inline const Name &electricityEffectSettingsName() /* derived name */
{
    static Name D_581b3c8("ElectricityEffectSettings", false);
    return D_581b3c8;
}

inline const Name &cascadeSettingsName() /* derived name */
{
    static Name D_5938320("CascadeSettings", false);
    return D_5938320;
}

inline const Name &environmentName() /* derived name */
{
    static Name D_59394a8("Environment", false);
    return D_59394a8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "envFlags", "indirectRenderMode", "renderMode": guarded static tables (0x5939218, guard 0x5939210, vtable 0x16c7020; 0x5939390, guard 0x5939388, vtable 0x16c73f0; 0x59393c8, guard 0x59393c0, vtable 0x16d14a0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &envFlagsNames05939218() /* derived name */
{
    static Object016c7020 D_5939218;
    return D_5939218;
}

inline Object016c73f0 &indirectRenderModeNames05939390() /* derived name */
{
    static Object016c73f0 D_5939390;
    return D_5939390;
}

inline Object016d14a0 &renderModeNames059393c8() /* derived name */
{
    static Object016d14a0 D_59393c8;
    return D_59393c8;
}

/* derived names: the registration of the class "Environment" under "Entity" (0x310 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "skyBox" at +0x238 (kind 0xc, flags 0x0); "diffuseEnvmap" at +0x240 (kind 0xc, flags 0x0); "specularEnvmap" at +0x248 (kind 0xc, flags 0x0); "ambientLight" at +0x250 (kind 0xc, flags 0x0); "soundContext" at +0x258 (kind 0xc, flags 0x0); "indirectVolume" at +0x260 (kind 0xc, flags 0x0); "indirectVertexIntensity" at +0x268 (kind 0x4, flags 0x0); "indirectGridIntensity" at +0x26c (kind 0x4, flags 0x0); "specularIntensity" at +0x270 (kind 0x4, flags 0x0); "shSpecularOcclusion" at +0x280 (kind 0x7, flags 0x2); "averageLuminance" at +0x294 (kind 0x4, flags 0x1); "irradianceAtSamplePoint" at +0x298 (kind 0x4, flags 0x1); "irradianceSamplePoint" at +0x2a0 (kind 0x7, flags 0x2); "size" at +0x2f0 (kind 0x7, flags 0x0); "envFlags" at +0x300 (kind 0x1, flags 0x0, on the table envFlagsNames); "postProcess" at +0x2b0 (kind 0xc, flags 0x0); "skyBoxSettings" at +0x2b8 (kind 0xc, flags 0x0); "skinningSettings" at +0x2c0 (kind 0xc, flags 0x0); "lightingSettings" at +0x2c8 (kind 0xc, flags 0x0); "commonShaderSettings" at +0x2d0 (kind 0xc, flags 0x0); "electricityEffectSettings" at +0x2d8 (kind 0xc, flags 0x2); "cascadeSettings" at +0x2e0 (kind 0xc, flags 0x0); "indirectRenderMode" at +0x290 (kind 0x0, flags 0x0, on the table indirectRenderModeNames); "renderMode" at +0x304 (kind 0x0, flags 0x0, on the table renderModeNames); "sortNode" at +0x308 (kind 0x0, flags 0x0); then the registry's entry (0xc5de49) */
void FUN_00c5a380()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59391e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("skyBox", false), textureName(), 0x238);
        fields.push(field);
        field.set(0xc, 0x0, Name("diffuseEnvmap", false), textureName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x0, Name("specularEnvmap", false), textureName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x0, Name("ambientLight", false), lightName(), 0x250);
        fields.push(field);
        field.set(0xc, 0x0, Name("soundContext", false), soundContextName(), 0x258);
        fields.push(field);
        field.set(0xc, 0x0, Name("indirectVolume", false), indirectVolumeName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("indirectVertexIntensity", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0x4, 0x0, Name("indirectGridIntensity", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x4, 0x0, Name("specularIntensity", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x7, 0x2, Name("shSpecularOcclusion", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x4, 0x1, Name("averageLuminance", false), noTypeName(), 0x294);
        fields.push(field);
        field.set(0x4, 0x1, Name("irradianceAtSamplePoint", false), noTypeName(), 0x298);
        fields.push(field);
        field.set(0x7, 0x2, Name("irradianceSamplePoint", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("size", false), noTypeName(), 0x2f0);
        fields.push(field);
        Object016c7020 &envFlagsTable = envFlagsNames05939218();
        if (envFlagsTable.size() == 0) {
            envFlagsTable.set(Name("Indirect"), 0, 0, 0);
            envFlagsTable.set(Name("IndirectOnly"), 1, 0, 0);
            envFlagsTable.set(Name("UnderwaterView"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &envFlagsTable, Name("envFlags", false), 0x300);
        fields.push(field);
        field.set(0xc, 0x0, Name("postProcess", false), postProcessSettingsName(), 0x2b0);
        fields.push(field);
        field.set(0xc, 0x0, Name("skyBoxSettings", false), skyBoxSettingsName(), 0x2b8);
        fields.push(field);
        field.set(0xc, 0x0, Name("skinningSettings", false), skinningSettingsName(), 0x2c0);
        fields.push(field);
        field.set(0xc, 0x0, Name("lightingSettings", false), lightingSettingsName(), 0x2c8);
        fields.push(field);
        field.set(0xc, 0x0, Name("commonShaderSettings", false), commonShaderSettingsName(), 0x2d0);
        fields.push(field);
        field.set(0xc, 0x2, Name("electricityEffectSettings", false),
                  electricityEffectSettingsName(), 0x2d8);
        fields.push(field);
        field.set(0xc, 0x0, Name("cascadeSettings", false), cascadeSettingsName(), 0x2e0);
        fields.push(field);
        Object016c73f0 &indirectRenderModeTable = indirectRenderModeNames05939390();
        if (indirectRenderModeTable.size() == 0) {
            indirectRenderModeTable.add(Name("General"), 0);
            indirectRenderModeTable.add(Name("DebugDiffuse"), 1);
            indirectRenderModeTable.add(Name("DebugSpecular"), 2);
        }
        field.setNamed(0x0, 0x0, &indirectRenderModeTable, Name("indirectRenderMode", false),
                       0x290);
        fields.push(field);
        Object016d14a0 &renderModeTable = renderModeNames059393c8();
        if (renderModeTable.size() == 0) {
            renderModeTable.add(Name("Full"), 0);
            renderModeTable.add(Name("Normals"), 1);
            renderModeTable.add(Name("Albedo"), 2);
            renderModeTable.add(Name("SpecAlbedo"), 3);
            renderModeTable.add(Name("Roughness"), 4);
            renderModeTable.add(Name("ShadowMaskALL"), 5);
            renderModeTable.add(Name("ShadowMask0"), 6);
            renderModeTable.add(Name("ShadowMask1"), 7);
            renderModeTable.add(Name("ShadowMask2"), 8);
            renderModeTable.add(Name("ShadowMask3"), 9);
            renderModeTable.add(Name("Shadow_Spot0"), 10);
            renderModeTable.add(Name("Shadow_Spot1"), 11);
            renderModeTable.add(Name("Shadow_Spot2"), 12);
            renderModeTable.add(Name("Shadow_Spot3"), 13);
            renderModeTable.add(Name("Shadow_Cascade0"), 14);
            renderModeTable.add(Name("Shadow_Cascade1"), 15);
            renderModeTable.add(Name("Shadow_Cascade2"), 16);
            renderModeTable.add(Name("Shadow_Cascade3"), 17);
            renderModeTable.add(Name("SSAO"), 18);
            renderModeTable.add(Name("VelocityMap"), 19);
            renderModeTable.add(Name("Depth"), 20);
            renderModeTable.add(Name("DepthDecode"), 21);
            renderModeTable.add(Name("Bloom"), 22);
            renderModeTable.add(Name("LightVolume"), 23);
        }
        field.setNamed(0x0, 0x0, &renderModeTable, Name("renderMode", false), 0x304, 16);
        fields.push(field);
        field.set(0x0, 0x0, Name("sortNode", false), noTypeName(), 0x308);
        fields.push(field);
        fields.lock.unlock();
        D_59391e8 = FUN_00cbb0e0(D_5945a38, environmentName(), entityName().index, 0x310, &fields,
                                 0x40, FUN_00c5a220, FUN_00c5a370, 0, 0);
    }
    D_16dc090 = saved;
}
