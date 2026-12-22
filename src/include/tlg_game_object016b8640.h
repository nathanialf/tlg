/* src/include/tlg_game_object016b8640.h: the class whose vtable is at
 * 0x16b8640 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B8640_H
#define TLG_GAME_OBJECT016B8640_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_node.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b8640
 * (config/vtables.derived.base.txt, stored by FUN_00c5e000 FUN_00c5eb00), derived from
 * Object016b85e0 (the class whose destructor is 0xc55550) and registered as
 * "Environment" over "Entity" (type record 0x59391e8, 0x310 bytes): the
 * fields' names are the registration's, but those that carry an offset.
 * The references are torn down by the destructor FUN_00c5eb00. */
class Object016b8640 : public Object016b85e0 /* derived name */
{
  public:
    Object016b8640(const Name &name); /* FUN_00c5e000 */
    virtual ~Object016b8640();

  private:
    /* +0x238 to +0x248: three references registered as "Texture" */
    Ref00503fb0<Object016b9108> texture238;     /* derived name */
    Ref00503fb0<Object016b9108> texture240;     /* derived name */
    Ref00503fb0<Object016b9108> texture248;     /* derived name */
    Ref00503fb0<Object016b9108> Light;          /* +0x250 */
    Ref00503fb0<Object016b9108> SoundContext;   /* +0x258 */
    Ref00503fb0<Object016b9108> IndirectVolume; /* +0x260 */
    float indirectVertexIntensity;              /* +0x268 */
    float indirectGridIntensity;                /* +0x26c */
    float specularIntensity;                    /* +0x270 */
    u8 unknown274[0xc];
    float shSpecularOcclusion;     /* +0x280 */
    int unknown284;                /* +0x284 */
    int unknown288;                /* +0x288 */
    int unknown28c;                /* +0x28c */
    int indirectRenderMode;        /* +0x290 */
    float averageLuminance;        /* +0x294 */
    int irradianceAtSamplePoint;   /* +0x298 */
    Float4A irradianceSamplePoint; /* +0x2a0 */
    /* +0x2b0 to +0x2d0: made by the constructor under the object's name and
     * two letters */
    AtomicRef0045c470<Object016b9108> PostProcessSettings;       /* +0x2b0 */
    AtomicRef0045c470<Object016b9108> SkyBoxSettings;            /* +0x2b8 */
    AtomicRef0045c470<Object016b9108> SkinningSettings;          /* +0x2c0 */
    AtomicRef0045c470<Object016b9108> LightingSettings;          /* +0x2c8 */
    AtomicRef0045c470<Object016b9108> CommonShaderSettings;      /* +0x2d0 */
    AtomicRef0045c470<Object016b9108> ElectricityEffectSettings; /* +0x2d8 */
    AtomicRef0045c470<Object016b9108> CascadeSettings;           /* +0x2e0 */
    u8 unknown2e8[0x8];
    Float4A size;   /* +0x2f0 */
    int envFlags;   /* +0x300 */
    int renderMode; /* +0x304 */
    int sortNode;   /* +0x308 */
};

#endif
