/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016d20e0.h"

/* PostProcessSettings' defaults, FUN_00d0ae60, called by the creator
 * FUN_00d00ce0: the colours white by their own constructor, then each
 * registered field set; the four textures are the game's default ones */
Object016d20e0::Object016d20e0(const Name &name) : Object016b9108(name), checkOverOne(0)
{
    fadeColor = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    screenMapping = Float4A(0.0f, 0.0f, 1.0f, 1.0f);
    bloomThreshold = 0.5f;
    bloomAmount = 1.0f;
    bloomCurve = 2.0f;
    bloomBeforeParticle = 0;
    exposure = 2.9f;
    exposureOverride = 0;
    autoExposureMul = 2.9f;
    autoExposureMin = 2.9f;
    autoExposureMax = 10.0f;
    autoExposureOmegaUp = 0.7f;
    autoExposureOmegaDn = 1.5f;
    chromaticAberrationAmount = 0.0f;
    vibrance = Float4A(1.0f, 1.0f, 1.0f, 0.0f);
    ssao = Float4A(0.5f, 0.5f, 0.2f, 4.0f);
    ssaoMinRadius = 0.003f;
    saoIntensity = Float4A(0.96f, 0.96f, 5.0f, 0.0f);
    saoFalloff = Float4A(4.0f, 5.0f, 0.8f, 0.0f);
    saoColorType = 0;
    saoColor = Value0134a530(0xff000000, 1.0f);
    saoDirection = Float4A(1.0f, 0.0f, 0.0f, 0.0f);
    ssaoResType = 1;
    blackLevel = 0.0f;
    whiteLevel = 1.0f;
    const Member05938c40_38 *defaults = D_5938c40->unknown38;
    texture100.set(defaults->textures.clutTexture.get());
    texture108.set(defaults->textures.clutTexture.get());
    clutSelect = 0.0f;
    clutAlpha = 1.0f;
    scatterLightDir = Float4A(0.7f, 0.7f, 0.7f, 1.0f);
    scatterRayleigh = 1.0f;
    scatterMie = 1.0f;
    scatterDist = 1.0f;
    texture140.set(defaults->textures.blackTexture.get());
    texture148.set(defaults->textures.whiteTexture.get());
    fogParam = Float4A(1000.0f, 100.0f, 0.3f, 1.0f);
    fogParam2 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    fogFarColor.color = 0xffffffff;
    fogFarColor.scale = 1.0f;
    fogNearColor.color = 0xffffffff;
    fogNearColor.scale = 1.0f;
    heightFogColor = Value0134a530(0xff967800, 1.0f);
    heightFogTop = -100.0f;
    heightFogBottom = -500.0f;
    heightFogMax = 0.8f;
    waterFogParam = Float4A(2.0f, 100.0f, 0.5f, 1.0f);
    waterFogParam2 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    waterFogNearColor = Value0134a530(0xff1e352f, 0.08f);
    waterFogFarColor = Value0134a530(0xff2a5354, 0.2f);
    waterHeightFogColor = Value0134a530(0xff0d1e17, 1.0f);
    waterHeightFogTop = 10.0f;
    waterHeightFogBottom = -10.0f;
    waterHeightFogMax = 1.0f;
    sharpenScale = 1.25f;
    sharpenWidth = 1.5f;
    bleach = 0.0f;
    vignetteParams = Float4A(0.0f, 1.7778f, 0.0f, 0.0f);
    tonemapParam1 = Float4A(0.22f, 0.3f, 0.1f, 0.2f);
    tonemapParam2 = Float4A(0.01f, 0.3f, 11.2f, 0.0f);
    aaType = 2;
    smaaQuality = 1;
    waterMaxFresnel = 0.9f;
    ssrEnvDecay = 3.0f;
    ssrStrength = 1.0f;
    ssrRefScale = 7.0f;
    ssrDebugMode = 0;
    postScale = 1.0f;
    dizziness = 0.0f;
    dizz2Bloom = 1.0f;
    dizz2Exp = 30.0f;
    dizz2Abbr = 30.0f;
    dizz2BlurScale = 1.0f;
    dizz2BlurBias = 1.0f;
    cameraBlurScale = 0.3f;
    cameraBlurBias = 0.0f;
    cameraBlurEdgeCutoff = 0.002f;
    cameraMaxDOFScale = 3.0f;
    lightVolumeFlags = 1;
    lightVolumeParam = Float4A(1.0f, 100.0f, 0.0f, 3.0f);
    lightVolumeChromaticAberration = Float4A(1.0f, 0.4f, 0.0f, 0.0f);
    lightVolumeTemporalBlend = 0.9f;
    lightVolumeJitterWidth = 0.0f;
    lightVolumeExposureWave = Float4A(1.0f, 2.0f, 4.0f, 0.5f);
    lightVolumeExposureAngle = 0.0f;
    lightVolumeIntensity = Float2(2.0f, 1.0f);
    lightVolumeNoiseMove = Float2(0.8f, 0.25f);
    inWaterParticleIntensity = Triple00d0da20(0.0f, 0.0f, 0.0f);
    features = 260;
    lightProbeFeatures = 194;
    cameraBlurOption = 1;
    flags = 2;
    clampColor = 1;
}
