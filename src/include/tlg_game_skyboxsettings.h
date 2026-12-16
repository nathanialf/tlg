/* src/include/tlg_game_skyboxsettings.h: the class whose type registers as
 * "SkyBoxSettings" (game region; docs/TARGETS.md). The class and field
 * names in quotes are the registration's strings; every other name here is
 * derived. */
#ifndef TLG_GAME_SKYBOXSETTINGS_H
#define TLG_GAME_SKYBOXSETTINGS_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: a rotation from three angles, and the product of two
 * rotations (leaf_0020c3b0.cpp, leaf_013439c0.cpp; both out of line) */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z);                  /* derived name */
void FUN_013439c0(Float4A *product, const Float4A *first, const Float4A *second); /* derived name */

/* FUN_00d52460 registers it (FUN_00cbb0e0 at 0xd56325: the name
 * "SkyBoxSettings", the parent the root's type, the size 0x160, the type at
 * D_5949070; its creator FUN_00d52160, 0xd56309) with the field records
 * named in quotes below: the eight references all "Texture" (kind 12), the
 * colours kind 9, the vectors kind 7, the pairs kind 5, the floats kind 4.
 * Its vtable is 0x16ba788; its complete destructor FUN_00d564d0 (the key
 * function, leaf_00d564d0.cpp) releases the references, last first. */
class SkyBoxSettings : public Object016b9108
{
  public:
    /* inlined into the creator: the members set in order (the references
     * and the three vectors from +0x70 cleared as runs of 32-byte stores,
     * the colours byte by byte), then the sun's direction turned by the
     * rotation of (-90.1, 0, 0) (0x14d9d94) and the rest set after the two
     * calls (0xd52397 on) */
    SkyBoxSettings(const Name &name)
        : Object016b9108(name), fogColor(0xff, 0xff, 0xff, 0xff, 2.2f),
          uvOffset0(0.0f, 0.0f, 0.0f, 0.0f), uvOffset1(0.0f, 0.0f, 0.0f, 0.0f),
          uvOffset2(0.0f, 0.0f, 0.0f, 0.0f), lightingSunColor(0xc4, 0xcd, 0xd9, 1, 2.2f),
          renderingSunColor(0xff, 0xe6, 0xe6, 1, 0.0f), sunLightDirection(0.0f, 0.0f, 0.0f, 1.0f),
          unknownc0(-0.0996005f, 0.984808f, 0.142244f, 1.0f), newSkyBoxEnabled(1), bumpScale(1.0f),
          detailBumpScale(1.0f), unknown12c(0.5f), speed(1.0f)
    {
        Float4A rotation;
        FUN_0020c3b0(&rotation, -90.1f, 0.0f, 0.0f);
        Float4A turned;
        FUN_013439c0(&turned, &sunLightDirection, &rotation);
        sunLightDirection = turned;
        uvOffset1.z = 1.0f;
        uvOffset1.w = 1.0f;
        uvOffset0.z = 0.3f;
        uvOffset0.w = 0.01f;
        cloudAmount = 0.45f;
        cloudGradOffset = 1.0f;
        colorOffset = 0.0f;
        colorLowerLimit = 0.0f;
        tiling[0] = 1.5f;
        tiling[1] = 1.5f;
        detailTiling[0] = 1.0f;
        detailTiling[1] = 1.0f;
        distortUvSpeed[0] = 0.006f;
        distortUvSpeed[1] = 0.003f;
        crumpleUvSpeed[0] = 0.0f;
        crumpleUvSpeed[1] = 0.005f;
        heightMapUvSpeed[0] = 0.005f;
        heightMapUvSpeed[1] = 0.005f;
        rimNormalUvSpeed[0] = 0.005f;
        rimNormalUvSpeed[1] = 0.005f;
        baseNormalUvSpeed[0] = 0.005f;
        baseNormalUvSpeed[1] = 0.005f;
        smokeNormalUvSpeed[0] = 0.01f;
        smokeNormalUvSpeed[1] = 0.01f;
        scaleForFog = 300.0f;
        backgroundTextureOpacity = 0.0f;
        backgroundTextureUOffset = 0.0f;
        cloudOpacity = 1.0f;
        sunOcclusion = 1.0f;
        sunSize = 4096.0f;
        sunLightGradationLength = 1.0f;
        sunLightRange = 2.0f;
        sunLightColorScale = 0.0f;
    }

    virtual ~SkyBoxSettings();

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> texture28; /* +0x28: "Texture" */
    Ref00503fb0<Object016b9108> texture30; /* +0x30: "Texture" */
    Ref00503fb0<Object016b9108> texture38; /* +0x38: "Texture" */
    Ref00503fb0<Object016b9108> texture40; /* +0x40: "Texture" */
    Ref00503fb0<Object016b9108> texture48; /* +0x48: "Texture" */
    Ref00503fb0<Object016b9108> texture50; /* +0x50: "Texture" */
    Ref00503fb0<Object016b9108> texture58; /* +0x58: "Texture" */
    Ref00503fb0<Object016b9108> texture60; /* +0x60: "Texture" */
    Color00c8abb0 fogColor;                /* +0x68: "fogColor" */
    Float4A uvOffset0;                     /* +0x70: "uvOffset0" */
    Float4A uvOffset1;                     /* +0x80: "uvOffset1" */
    Float4A uvOffset2;                     /* +0x90: "uvOffset2" */
    Color00c8abb0 lightingSunColor;        /* +0xa0: "lightingSunColor" */
    Color00c8abb0 renderingSunColor;       /* +0xa8: "renderingSunColor" */
    Float4A sunLightDirection;             /* +0xb0: "sunLightDirection" */
    Float4A unknownc0;                     /* +0xc0 */
    int newSkyBoxEnabled;                  /* +0xd0: "newSkyBoxEnabled" */
    float distortUvSpeed[2];               /* +0xd4: "distortUvSpeed" */
    float crumpleUvSpeed[2];               /* +0xdc: "crumpleUvSpeed" */
    float heightMapUvSpeed[2];             /* +0xe4: "heightMapUvSpeed" */
    float rimNormalUvSpeed[2];             /* +0xec: "rimNormalUvSpeed" */
    float baseNormalUvSpeed[2];            /* +0xf4: "baseNormalUvSpeed" */
    float smokeNormalUvSpeed[2];           /* +0xfc: "smokeNormalUvSpeed" */
    float cloudAmount;                     /* +0x104: "cloudAmount" */
    float cloudGradOffset;                 /* +0x108: "cloudGradOffset" */
    float colorOffset;                     /* +0x10c: "colorOffset" */
    float colorLowerLimit;                 /* +0x110: "colorLowerLimit" */
    float tiling[2];                       /* +0x114: "tiling" */
    float detailTiling[2];                 /* +0x11c: "detailTiling" */
    float bumpScale;                       /* +0x124: "bumpScale" */
    float detailBumpScale;                 /* +0x128: "detailBumpScale" */
    float unknown12c;                      /* +0x12c */
    float scaleForFog;                     /* +0x130: "scaleForFog" */
    float speed;                           /* +0x134: "speed" */
    float backgroundTextureOpacity;        /* +0x138: "backgroundTextureOpacity" */
    float backgroundTextureUOffset;        /* +0x13c: "backgroundTextureUOffset" */
    float cloudOpacity;                    /* +0x140: "cloudOpacity" */
    float sunOcclusion;                    /* +0x144: "sunOcclusion" */
    float sunSize;                         /* +0x148: "sunSize" */
    float sunLightGradationLength;         /* +0x14c: "sunLightGradationLength" */
    float sunLightRange;                   /* +0x150: "sunLightRange" */
    float sunLightColorScale;              /* +0x154: "sunLightColorScale" */
    u8 unknown158[0x8];
};

#endif
