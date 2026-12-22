/* src/include/tlg_game_object016d20e0.h: the class whose vtable is at 0x16d20e0
 * (game region; docs/TARGETS.md), the registered "PostProcessSettings". The
 * fields' names and kinds are the registration's; every other name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016D20E0_H
#define TLG_GAME_OBJECT016D20E0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_float2.h"
#include "tlg_game_node.h"
#include "tlg_game_triple00d0da20.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d20e0
 * (config/vtables.derived.base.txt, stored by FUN_00d0ae60 and its
 * destructor 0x13b3ae0), derived from Object016b9108: its slots 2 to 4 are
 * the base's, slots 5 and 6 zero in the vtable, slots 7 (FUN_013b55b0) and
 * 8 (FUN_013b5610) its own (declared; their bodies are not written here).
 * Its type registers as "PostProcessSettings" (FUN_00d00e40 at 0xd0acac:
 * 0x300 bytes, the root as its parent), made by the creator FUN_00d00ce0
 * through the constructor FUN_00d0ae60, whose vptr store is the object's
 * last: the class is not abstract. Slots 5 and 6 are 0 in the file with no
 * dynamic relocation (0x16d2118, 0x16d2120), where a pure slot has one that
 * names __cxa_pure_virtual (docs/DECISIONS.md, the merges' proof); they are
 * declared as the class's own, their bodies not traced.
 * The destructor is Object016a8b00's (tlg_game_object016a8b00.h) with its
 * four counted references 0xc8 bytes further on (+0x148, +0x140, +0x108,
 * +0x100); slot 0 of the vtable is the tail call to it (0x13b3ab0,
 * leaf_013b3ab0.cpp). */
class Object016d20e0 : public Object016b9108 /* derived name */
{
  public:
    Object016d20e0(const Name &name); /* FUN_00d0ae60 */
    virtual ~Object016d20e0();
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; FUN_013b55b0, not traced */
    virtual void slot8(); /* derived name; FUN_013b5610, not traced */

  private:
    /* The registration (FUN_00d00e40): kind 0 an int, 1 a word of flags, 4 a
     * float, 5 two floats, 6 three, 7 four in a 16-byte aligned value, 9 a
     * colour and its scale, 12 a counted reference, released by the
     * destructor (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the
     * count dropped). */
    Float4A fadeColor;                            /* +0x30 */
    Float4A screenMapping;                        /* +0x40 */
    float bloomThreshold;                         /* +0x50 */
    float bloomAmount;                            /* +0x54 */
    float bloomCurve;                             /* +0x58 */
    int bloomBeforeParticle;                      /* +0x5c */
    float exposure;                               /* +0x60 */
    int exposureOverride;                         /* +0x64 */
    float autoExposureMul;                        /* +0x68 */
    float autoExposureMin;                        /* +0x6c */
    float autoExposureMax;                        /* +0x70 */
    float autoExposureOmegaUp;                    /* +0x74 */
    float autoExposureOmegaDn;                    /* +0x78 */
    float chromaticAberrationAmount;              /* +0x7c */
    Float4A vibrance;                             /* +0x80 */
    Float4A ssao;                                 /* +0x90 */
    float ssaoMinRadius;                          /* +0xa0 */
    Float4A saoIntensity;                         /* +0xb0 */
    Float4A saoFalloff;                           /* +0xc0 */
    int saoColorType;                             /* +0xd0 */
    Value0134a530 saoColor;                       /* +0xd4 */
    Float4A saoDirection;                         /* +0xe0 */
    int ssaoResType;                              /* +0xf0 */
    float blackLevel;                             /* +0xf4 */
    float whiteLevel;                             /* +0xf8 */
    AtomicRef0045c470<Object016b9108> texture100; /* +0x100: "Texture" */
    AtomicRef0045c470<Object016b9108> texture108; /* +0x108: "Texture" */
    float clutSelect;                             /* +0x110 */
    float clutAlpha;                              /* +0x114 */
    Float4A scatterLightDir;                      /* +0x120 */
    float scatterRayleigh;                        /* +0x130 */
    float scatterMie;                             /* +0x134 */
    float scatterDist;                            /* +0x138 */
    AtomicRef0045c470<Object016b9108> texture140; /* +0x140: "Texture" */
    AtomicRef0045c470<Object016b9108> texture148; /* +0x148: "Texture" */
    Float4A fogParam;                             /* +0x150 */
    Float4A fogParam2;                            /* +0x160 */
    Value0134a530 fogNearColor;                   /* +0x170 */
    Value0134a530 fogFarColor;                    /* +0x178 */
    Value0134a530 heightFogColor;                 /* +0x180 */
    float heightFogTop;                           /* +0x188 */
    float heightFogBottom;                        /* +0x18c */
    float heightFogMax;                           /* +0x190 */
    Float4A waterFogParam;                        /* +0x1a0 */
    Float4A waterFogParam2;                       /* +0x1b0 */
    Value0134a530 waterFogNearColor;              /* +0x1c0 */
    Value0134a530 waterFogFarColor;               /* +0x1c8 */
    Value0134a530 waterHeightFogColor;            /* +0x1d0 */
    float waterHeightFogTop;                      /* +0x1d8 */
    float waterHeightFogBottom;                   /* +0x1dc */
    float waterHeightFogMax;                      /* +0x1e0 */
    u8 unknown1e4[0xc];
    float sharpenScale;                      /* +0x1f0 */
    float sharpenWidth;                      /* +0x1f4 */
    float bleach;                            /* +0x1f8 */
    Float4A vignetteParams;                  /* +0x200 */
    Float4A tonemapParam1;                   /* +0x210 */
    Float4A tonemapParam2;                   /* +0x220 */
    int aaType;                              /* +0x230 */
    int smaaQuality;                         /* +0x234 */
    float waterMaxFresnel;                   /* +0x238 */
    float ssrEnvDecay;                       /* +0x23c */
    float ssrRefScale;                       /* +0x240 */
    float ssrStrength;                       /* +0x244 */
    u32 ssrDebugMode;                        /* +0x248 */
    float postScale;                         /* +0x24c */
    float dizziness;                         /* +0x250 */
    float dizz2Bloom;                        /* +0x254 */
    float dizz2Exp;                          /* +0x258 */
    float dizz2Abbr;                         /* +0x25c */
    float dizz2BlurScale;                    /* +0x260 */
    float dizz2BlurBias;                     /* +0x264 */
    float cameraBlurScale;                   /* +0x268 */
    float cameraBlurBias;                    /* +0x26c */
    float cameraBlurEdgeCutoff;              /* +0x270 */
    float cameraMaxDOFScale;                 /* +0x274 */
    u32 lightVolumeFlags;                    /* +0x278 */
    float lightVolumeTemporalBlend;          /* +0x27c */
    float lightVolumeJitterWidth;            /* +0x280 */
    Float4A lightVolumeParam;                /* +0x290 */
    Float4A lightVolumeChromaticAberration;  /* +0x2a0 */
    Float4A lightVolumeExposureWave;         /* +0x2b0 */
    float lightVolumeExposureAngle;          /* +0x2c0 */
    Float2 lightVolumeIntensity;             /* +0x2c4 */
    Float2 lightVolumeNoiseMove;             /* +0x2cc */
    Triple00d0da20 inWaterParticleIntensity; /* +0x2d4 */
    int cameraBlurOption;                    /* +0x2e0 */
    u32 features;                            /* +0x2e4 */
    u32 flags;                               /* +0x2e8 */
    u32 lightProbeFeatures;                  /* +0x2ec */
    int clampColor;                          /* +0x2f0 */
    int checkOverOne;                        /* +0x2f4 */
    u8 unknown2f8[0x8];
};

static_assert(sizeof(Object016d20e0) == 0x300, "Object016d20e0: the registered 0x300 bytes");

#endif
