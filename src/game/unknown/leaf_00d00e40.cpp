/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00d00ce0.cpp, leaf_00d00e30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d00ce0(void *, const Name &name);
void FUN_00d00e30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PostProcessSettings */
extern Type00503fb0 *D_5946df8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fa70 (guard 0x581fa68), 0x5939340 (guard 0x5939338)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &postProcessSettingsName() /* derived name */
{
    static Name D_5939340("PostProcessSettings", false);
    return D_5939340;
}

/* derived names: the named values of "ssaoResType", "lightVolumeFlags", "features", "lightProbeFeatures", "aaType", "smaaQuality", "cameraBlurOption", "flags": guarded static tables (0x5946e08, guard 0x5946e00, vtable 0x16c72e0; 0x5946e38, guard 0x5946e30, vtable 0x16c7020; 0x5946f60, guard 0x5946f58, vtable 0x16c7020; 0x5947088, guard 0x5947080, vtable 0x16c7020; 0x59471b0, guard 0x59471a8, vtable 0x16c74e0; 0x59471f8, guard 0x59471f0, vtable 0x16c73f0; 0x5947230, guard 0x5947228, vtable 0x16c72e0; 0x5947260, guard 0x5947258, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &ssaoResTypeNames05946e08() /* derived name */
{
    static Object016c72e0 D_5946e08;
    return D_5946e08;
}

inline Object016c7020 &lightVolumeFlagsNames05946e38() /* derived name */
{
    static Object016c7020 D_5946e38;
    return D_5946e38;
}

inline Object016c7020 &featuresNames05946f60() /* derived name */
{
    static Object016c7020 D_5946f60;
    return D_5946f60;
}

inline Object016c7020 &lightProbeFeaturesNames05947088() /* derived name */
{
    static Object016c7020 D_5947088;
    return D_5947088;
}

inline Object016c74e0 &aaTypeNames059471b0() /* derived name */
{
    static Object016c74e0 D_59471b0;
    return D_59471b0;
}

inline Object016c73f0 &smaaQualityNames059471f8() /* derived name */
{
    static Object016c73f0 D_59471f8;
    return D_59471f8;
}

inline Object016c72e0 &cameraBlurOptionNames05947230() /* derived name */
{
    static Object016c72e0 D_5947230;
    return D_5947230;
}

inline Object016c7020 &flagsNames05947260() /* derived name */
{
    static Object016c7020 D_5947260;
    return D_5947260;
}

/* derived names: the registration of the class "PostProcessSettings" under "Object", the first of the names at 0x5949950 (0x300 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "fadeColor" at +0x30 (kind 0x7, flags 0x0); "screenMapping" at +0x40 (kind 0x7, flags 0x0); "bloomThreshold" at +0x50 (kind 0x4, flags 0x0); "bloomAmount" at +0x54 (kind 0x4, flags 0x0); "bloomCurve" at +0x58 (kind 0x4, flags 0x0); "bloomBeforeParticle" at +0x5c (kind 0x0, flags 0x0); "exposure" at +0x60 (kind 0x4, flags 0x0); "exposureOverride" at +0x64 (kind 0x0, flags 0x0); "autoExposureMul" at +0x68 (kind 0x4, flags 0x0); "autoExposureMin" at +0x6c (kind 0x4, flags 0x0); "autoExposureMax" at +0x70 (kind 0x4, flags 0x0); "autoExposureOmegaUp" at +0x74 (kind 0x4, flags 0x0); "autoExposureOmegaDn" at +0x78 (kind 0x4, flags 0x0); "chromaticAberrationAmount" at +0x7c (kind 0x4, flags 0x0); "vibrance" at +0x80 (kind 0x7, flags 0x0); "ssao" at +0x90 (kind 0x7, flags 0x0); "ssaoMinRadius" at +0xa0 (kind 0x4, flags 0x0); "saoIntensity" at +0xb0 (kind 0x7, flags 0x0); "saoFalloff" at +0xc0 (kind 0x7, flags 0x0); "saoColorType" at +0xd0 (kind 0x0, flags 0x0); "saoColor" at +0xd4 (kind 0x9, flags 0x0); "saoDirection" at +0xe0 (kind 0x7, flags 0x0); "ssaoResType" at +0xf0 (kind 0x0, flags 0x0, on the table ssaoResTypeNames); "blackLevel" at +0xf4 (kind 0x4, flags 0x0); "whiteLevel" at +0xf8 (kind 0x4, flags 0x0); "clut0" at +0x100 (kind 0xc, flags 0x0); "clut1" at +0x108 (kind 0xc, flags 0x0); "clutSelect" at +0x110 (kind 0x4, flags 0x0); "clutAlpha" at +0x114 (kind 0x4, flags 0x0); "scatterLightDir" at +0x120 (kind 0x7, flags 0x0); "scatterRayleigh" at +0x130 (kind 0x4, flags 0x0); "scatterMie" at +0x134 (kind 0x4, flags 0x0); "scatterDist" at +0x138 (kind 0x4, flags 0x0); "fogClut" at +0x140 (kind 0xc, flags 0x0); "fogYClut" at +0x148 (kind 0xc, flags 0x0); "fogParam" at +0x150 (kind 0x7, flags 0x0); "fogParam2" at +0x160 (kind 0x7, flags 0x0); "fogNearColor" at +0x170 (kind 0x9, flags 0x0); "fogFarColor" at +0x178 (kind 0x9, flags 0x0); "heightFogColor" at +0x180 (kind 0x9, flags 0x0); "heightFogTop" at +0x188 (kind 0x4, flags 0x0); "heightFogBottom" at +0x18c (kind 0x4, flags 0x0); "heightFogMax" at +0x190 (kind 0x4, flags 0x0); "waterFogParam" at +0x1a0 (kind 0x7, flags 0x0); "waterFogParam2" at +0x1b0 (kind 0x7, flags 0x0); "waterFogNearColor" at +0x1c0 (kind 0x9, flags 0x0); "waterFogFarColor" at +0x1c8 (kind 0x9, flags 0x0); "waterHeightFogColor" at +0x1d0 (kind 0x9, flags 0x0); "waterHeightFogTop" at +0x1d8 (kind 0x4, flags 0x0); "waterHeightFogBottom" at +0x1dc (kind 0x4, flags 0x0); "waterHeightFogMax" at +0x1e0 (kind 0x4, flags 0x0); "sharpenScale" at +0x1f0 (kind 0x4, flags 0x0); "sharpenWidth" at +0x1f4 (kind 0x4, flags 0x0); "bleach" at +0x1f8 (kind 0x4, flags 0x0); "vignetteParams" at +0x200 (kind 0x7, flags 0x0); "tonemapParam1" at +0x210 (kind 0x7, flags 0x0); "tonemapParam2" at +0x220 (kind 0x7, flags 0x0); "waterMaxFresnel" at +0x238 (kind 0x4, flags 0x0); "ssrEnvDecay" at +0x23c (kind 0x4, flags 0x0); "ssrStrength" at +0x244 (kind 0x4, flags 0x0); "ssrRefScale" at +0x240 (kind 0x4, flags 0x0); "ssrDebugMode" at +0x248 (kind 0x1, flags 0x0); "postScale" at +0x24c (kind 0x4, flags 0x3); "dizziness" at +0x250 (kind 0x4, flags 0x0); "dizz2Bloom" at +0x254 (kind 0x4, flags 0x0); "dizz2Exp" at +0x258 (kind 0x4, flags 0x0); "dizz2Abbr" at +0x25c (kind 0x4, flags 0x0); "dizz2BlurScale" at +0x260 (kind 0x4, flags 0x0); "dizz2BlurBias" at +0x264 (kind 0x4, flags 0x0); "cameraBlurScale" at +0x268 (kind 0x4, flags 0x0); "cameraBlurBias" at +0x26c (kind 0x4, flags 0x0); "cameraBlurEdgeCutoff" at +0x270 (kind 0x4, flags 0x0); "cameraMaxDOFScale" at +0x274 (kind 0x4, flags 0x0); "lightVolumeFlags" at +0x278 (kind 0x1, flags 0x0, on the table lightVolumeFlagsNames); "lightVolumeParam" at +0x290 (kind 0x7, flags 0x0); "lightVolumeChromaticAberration" at +0x2a0 (kind 0x7, flags 0x0); "lightVolumeTemporalBlend" at +0x27c (kind 0x4, flags 0x2); "lightVolumeJitterWidth" at +0x280 (kind 0x4, flags 0x2); "lightVolumeExposureWave" at +0x2b0 (kind 0x7, flags 0x0); "lightVolumeExposureAngle" at +0x2c0 (kind 0x4, flags 0x0); "lightVolumeIntensity" at +0x2c4 (kind 0x5, flags 0x0); "lightVolumeNoiseMove" at +0x2cc (kind 0x5, flags 0x0); "inWaterParticleIntensity" at +0x2d4 (kind 0x6, flags 0x0); "features" at +0x2e4 (kind 0x1, flags 0x0, on the table featuresNames); "lightProbeFeatures" at +0x2ec (kind 0x1, flags 0x0, on the table lightProbeFeaturesNames); "aaType" at +0x230 (kind 0x0, flags 0x0, on the table aaTypeNames); "smaaQuality" at +0x234 (kind 0x0, flags 0x0, on the table smaaQualityNames); "cameraBlurOption" at +0x2e0 (kind 0x0, flags 0x0, on the table cameraBlurOptionNames); "flags" at +0x2e8 (kind 0x1, flags 0x0, on the table flagsNames); "clampColor" at +0x2f0 (kind 0x0, flags 0x0); "checkOverOne" at +0x2f4 (kind 0x0, flags 0x0); then the registry's entry (0xd0acac) */
void FUN_00d00e40()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946df8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("fadeColor", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x0, Name("screenMapping", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomThreshold", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomAmount", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("bloomCurve", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("bloomBeforeParticle", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("exposure", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("exposureOverride", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoExposureMul", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoExposureMin", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoExposureMax", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoExposureOmegaUp", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoExposureOmegaDn", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("chromaticAberrationAmount", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x7, 0x0, Name("vibrance", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x0, Name("ssao", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("ssaoMinRadius", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x7, 0x0, Name("saoIntensity", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x7, 0x0, Name("saoFalloff", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x0, 0x0, Name("saoColorType", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x9, 0x0, Name("saoColor", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x7, 0x0, Name("saoDirection", false), noTypeName(), 0xe0);
        fields.push(field);
        Object016c72e0 &ssaoResTypeTable = ssaoResTypeNames05946e08();
        if (ssaoResTypeTable.size() == 0) {
            ssaoResTypeTable.add(Name("Full"), 0);
            ssaoResTypeTable.add(Name("Half"), 1);
        }
        field.setNamed(0x0, 0x0, &ssaoResTypeTable, Name("ssaoResType", false), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("blackLevel", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x4, 0x0, Name("whiteLevel", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0xc, 0x0, Name("clut0", false), textureName(), 0x100);
        fields.push(field);
        field.set(0xc, 0x0, Name("clut1", false), textureName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("clutSelect", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("clutAlpha", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x7, 0x0, Name("scatterLightDir", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x4, 0x0, Name("scatterRayleigh", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x4, 0x0, Name("scatterMie", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x4, 0x0, Name("scatterDist", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0xc, 0x0, Name("fogClut", false), textureName(), 0x140);
        fields.push(field);
        field.set(0xc, 0x0, Name("fogYClut", false), textureName(), 0x148);
        fields.push(field);
        field.set(0x7, 0x0, Name("fogParam", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x7, 0x0, Name("fogParam2", false), noTypeName(), 0x160);
        fields.push(field);
        field.set(0x9, 0x0, Name("fogNearColor", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x9, 0x0, Name("fogFarColor", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x9, 0x0, Name("heightFogColor", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightFogTop", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightFogBottom", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightFogMax", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x7, 0x0, Name("waterFogParam", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("waterFogParam2", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x9, 0x0, Name("waterFogNearColor", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x9, 0x0, Name("waterFogFarColor", false), noTypeName(), 0x1c8);
        fields.push(field);
        field.set(0x9, 0x0, Name("waterHeightFogColor", false), noTypeName(), 0x1d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterHeightFogTop", false), noTypeName(), 0x1d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterHeightFogBottom", false), noTypeName(), 0x1dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterHeightFogMax", false), noTypeName(), 0x1e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("sharpenScale", false), noTypeName(), 0x1f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("sharpenWidth", false), noTypeName(), 0x1f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("bleach", false), noTypeName(), 0x1f8);
        fields.push(field);
        field.set(0x7, 0x0, Name("vignetteParams", false), noTypeName(), 0x200);
        fields.push(field);
        field.set(0x7, 0x0, Name("tonemapParam1", false), noTypeName(), 0x210);
        fields.push(field);
        field.set(0x7, 0x0, Name("tonemapParam2", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterMaxFresnel", false), noTypeName(), 0x238);
        fields.push(field);
        field.set(0x4, 0x0, Name("ssrEnvDecay", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0x4, 0x0, Name("ssrStrength", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("ssrRefScale", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x1, 0x0, Name("ssrDebugMode", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x3, Name("postScale", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizziness", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizz2Bloom", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizz2Exp", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizz2Abbr", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizz2BlurScale", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("dizz2BlurBias", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraBlurScale", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraBlurBias", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraBlurEdgeCutoff", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("cameraMaxDOFScale", false), noTypeName(), 0x274);
        fields.push(field);
        Object016c7020 &lightVolumeFlagsTable = lightVolumeFlagsNames05946e38();
        if (lightVolumeFlagsTable.size() == 0) {
            lightVolumeFlagsTable.set(Name("AsyncCompute"), 0, 0, 0);
            lightVolumeFlagsTable.set(Name("BlurShadow"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &lightVolumeFlagsTable, Name("lightVolumeFlags", false), 0x278);
        fields.push(field);
        field.set(0x7, 0x0, Name("lightVolumeParam", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x7, 0x0, Name("lightVolumeChromaticAberration", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x4, 0x2, Name("lightVolumeTemporalBlend", false), noTypeName(), 0x27c);
        fields.push(field);
        field.set(0x4, 0x2, Name("lightVolumeJitterWidth", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("lightVolumeExposureWave", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("lightVolumeExposureAngle", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x5, 0x0, Name("lightVolumeIntensity", false), noTypeName(), 0x2c4);
        fields.push(field);
        field.set(0x5, 0x0, Name("lightVolumeNoiseMove", false), noTypeName(), 0x2cc);
        fields.push(field);
        field.set(0x6, 0x0, Name("inWaterParticleIntensity", false), noTypeName(), 0x2d4);
        fields.push(field);
        Object016c7020 &featuresTable = featuresNames05946f60();
        if (featuresTable.size() == 0) {
            featuresTable.set(Name("SSAO"), 0, 0, 0);
            featuresTable.set(Name("Scatter"), 1, 0, 0);
            featuresTable.set(Name("AA"), 2, 0, 0);
            featuresTable.set(Name("SSR"), 3, 0, 0);
            featuresTable.set(Name("Bloom"), 4, 0, 0);
            featuresTable.set(Name("CameraBlur"), 5, 0, 0);
            featuresTable.set(Name("LightVolume"), 6, 0, 0);
            featuresTable.set(Name("FogVolume"), 7, 0, 0);
            featuresTable.set(Name("TmSrgbL"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x0, &featuresTable, Name("features", false), 0x2e4);
        fields.push(field);
        Object016c7020 &lightProbeFeaturesTable = lightProbeFeaturesNames05947088();
        if (lightProbeFeaturesTable.size() == 0) {
            lightProbeFeaturesTable.set(Name("SSAO"), 0, 0, 0);
            lightProbeFeaturesTable.set(Name("Scatter"), 1, 0, 0);
            lightProbeFeaturesTable.set(Name("AA"), 2, 0, 0);
            lightProbeFeaturesTable.set(Name("SSR"), 3, 0, 0);
            lightProbeFeaturesTable.set(Name("Bloom"), 4, 0, 0);
            lightProbeFeaturesTable.set(Name("CameraBlur"), 5, 0, 0);
            lightProbeFeaturesTable.set(Name("LightVolume"), 6, 0, 0);
            lightProbeFeaturesTable.set(Name("FogVolume"), 7, 0, 0);
            lightProbeFeaturesTable.set(Name("TmSrgbL"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x0, &lightProbeFeaturesTable, Name("lightProbeFeatures", false),
                       0x2ec);
        fields.push(field);
        Object016c74e0 &aaTypeTable = aaTypeNames059471b0();
        if (aaTypeTable.size() == 0) {
            aaTypeTable.add(Name("None"), 0);
            aaTypeTable.add(Name("FXAA"), 1);
            aaTypeTable.add(Name("SMAA_1X"), 2);
            aaTypeTable.add(Name("SMAA_T2X"), 3);
            aaTypeTable.add(Name("PostDisabled"), 4);
        }
        field.setNamed(0x0, 0x0, &aaTypeTable, Name("aaType", false), 0x230);
        fields.push(field);
        Object016c73f0 &smaaQualityTable = smaaQualityNames059471f8();
        if (smaaQualityTable.size() == 0) {
            smaaQualityTable.add(Name("Medium"), 0);
            smaaQualityTable.add(Name("High"), 1);
            smaaQualityTable.add(Name("Ultra"), 2);
        }
        field.setNamed(0x0, 0x0, &smaaQualityTable, Name("smaaQuality", false), 0x234);
        fields.push(field);
        Object016c72e0 &cameraBlurOptionTable = cameraBlurOptionNames05947230();
        if (cameraBlurOptionTable.size() == 0) {
            cameraBlurOptionTable.add(Name("Normal"), 0);
            cameraBlurOptionTable.add(Name("VelocitymapPass"), 1);
        }
        field.setNamed(0x0, 0x0, &cameraBlurOptionTable, Name("cameraBlurOption", false), 0x2e0);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05947260();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("DispatchWithShadow"), 1, 2, 0);
            flagsTable.set(Name("CameraIsWarping"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x2e8);
        fields.push(field);
        field.set(0x0, 0x0, Name("clampColor", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("checkOverOne", false), noTypeName(), 0x2f4);
        fields.push(field);
        fields.lock.unlock();
        D_5946df8 = FUN_00cbb0e0(D_5945a38, postProcessSettingsName(), D_5949950[0].index, 0x300,
                                 &fields, 0x100, FUN_00d00ce0, FUN_00d00e30, 0, 0);
    }
    D_16dc090 = saved;
}
