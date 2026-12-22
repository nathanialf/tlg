/* src/include/tlg_game_object016b87c8.h: the class whose vtable is at
 * 0x16b87c8 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B87C8_H
#define TLG_GAME_OBJECT016B87C8_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_float2.h"
#include "tlg_game_object0134f620.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b87c8
 * (config/vtables.derived.base.txt, stored by FUN_00c7f410 FUN_00c7fb50), derived from
 * Object016b85e0 (Entity), the registered "Light": the registered fields
 * carry the registration's names (FUN_00c7aee0), every other name is
 * derived. */
class Object016b87c8 : public Object016b85e0 /* derived name */
{
  public:
    Object016b87c8(const Name &name); /* FUN_00c7f410 */
    virtual ~Object016b87c8();

    int unknown238;             /* +0x238: zero from the constructor; not traced */
    int lightType;              /* +0x23c: registered "type" (the root has a member type) */
    u32 lightFlags;             /* +0x240: registered "flags" (the root has a member flags) */
    int priority;               /* +0x244 */
    Value0134a530 color;        /* +0x248 */
    float backlightIntensity;   /* +0x250 */
    float specularIntensity;    /* +0x254 */
    float attenRadius;          /* +0x258 */
    float attenRadiusMin;       /* +0x25c */
    float attenMultiplier;      /* +0x260 */
    float shadowBias;           /* +0x264 */
    float unknown268;           /* +0x268: 1 from the constructor; not registered */
    float spotTheta;            /* +0x26c: -1 from the constructor */
    float spotPhi;              /* +0x270: in degrees, 90 */
    float spotPhiFalloff;       /* +0x274 */
    int pointCapNum;            /* +0x278 */
    int pointCapOp;             /* +0x27c */
    Rotation pointCapRotation;  /* +0x280 */
    Rotation unknown290;        /* +0x290: made with the one before it; not registered */
    Float4A pointCapLength;     /* +0x2a0 */
    Rotation pointCapRotation2; /* +0x2b0 */
    Rotation unknown2c0;        /* +0x2c0: made with the one before it; not registered */
    Float4A pointCapLength2;    /* +0x2d0 */
    float pointCapMinIntensity; /* +0x2e0 */
    float shaftAttenRadius;     /* +0x2e4 */
    float shaftRootFalloff;     /* +0x2e8 */
    float shaftDirectionAtten;  /* +0x2ec */
    float shaftProximityAtten;  /* +0x2f0 */
    Value0134a530 shaftColor;   /* +0x2f4 */
    Ref00503fb0<Object016b9108> held300; /* +0x300: registered "Texture" */
    u8 unknown308[0x8];
    Float4A unknown310; /* +0x310: zero from the constructor, each in its turn (0xc7fa6f to
                        * 0xc7fa81, one block with +0x364 and +0x368); not registered */
    Float4A unknown320; /* +0x320: the same */
    Float4A unknown330; /* +0x330: the same */
    Float4A unknown340; /* +0x340: the same */
    Float4A unknown350; /* +0x350: the same */
    Name name360;       /* +0x360: released by the destructor (`mov eax, [rbx+0x360]; shl 5`) */
    Float2 causticsMaskOffset;           /* +0x364 */
    float causticsMaskScale;             /* +0x36c */
    Float2 distanceFade;                 /* +0x370 */
    Ref00503fb0<Object016b9108> held378; /* +0x378: registered "Texture" */
    /* +0x380: registered "Texture", an array: four from the constructor
     * (FUN_00c81810); torn down by the destructor (`lea rdi, [rbx+0x380];
     * call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> textures;
    Ref00503fb0<Object016b9108> held398; /* +0x398: registered "Projector" */
    Ref00503fb0<Object016b9108> held3a0; /* +0x3a0: registered "BoundingVolume" */
    int unknown3a8;                      /* +0x3a8: -1 from the constructor; not registered */
    int sunIndex;                        /* +0x3ac */
    float spotLightShadowScale;          /* +0x3b0 */
    Float4 unknown3b4;                   /* +0x3b4: zero from the constructor; not registered */
    u8 unknown3c4[0x1c];
};

static_assert(__builtin_offsetof(Object016b87c8, lightFlags) == 0x240 &&
                  __builtin_offsetof(Object016b87c8, attenRadius) == 0x258 &&
                  __builtin_offsetof(Object016b87c8, shaftColor) == 0x2f4 &&
                  sizeof(Object016b87c8) == 0x3e0,
              "Light's registered offsets and size");

typedef RefArray0134f620<Object016b87c8> Array00818070; /* derived name */

/* derived names: what FUN_00c81810 makes the textures' array of: the resize
 * it holds in line is this class's own copy. One element class for both this
 * array and FUN_009629c0's (the shared Object0134f620) makes the two resizes
 * one function, called by both, where the base has each in line. */
struct Counted00c81810 : Counted00c14bc0 { /* derived name */
};

/* the array made four empty references: its resize over the constant
 * (FUN_00c81810) */
void FUN_00c81810(Array05943280<Ref00503fb0<Counted00c81810>> *array); /* derived name */

#endif
