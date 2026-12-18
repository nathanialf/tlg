/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object05945a38.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5821210]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5821210;

/* derived names: the types slot 9 asks its source's objects for (that of
 * Object016b1468, "TricoParticleTextureSetNormal", stored by FUN_00969cd0;
 * that of the object FUN_00b3da40 makes) and the type of the render object
 * it makes (Object016b0fb0, made by FUN_00958460) */
extern Type00503fb0 *D_5821a08;
extern Type00503fb0 *D_58331e8;
extern Type00503fb0 *D_5821220;

/* What FUN_00953a30 adds to Object016b10c8 for the class at 0x16b1168: the
 * fields the type "TricoParticleRenderingNormal" (0x108 bytes, parent
 * ParticleRenderObjectInformation; FUN_00953d00, 0x953fe8..0x958156)
 * registers from +0x78, under the registration's names, typed by the kinds
 * of their descriptors (0 an int, 1 a u32, 4 a float, 5 two floats, 0xc a
 * counted reference); the name loaded after each field's call is the next
 * field's. +0xb8 is registered twice, "shCoff" (0x955ba2) then
 * "ambientCoff" (0x956318). A base with no virtual function, declared
 * after Object016b10c8, so it is built after it (its stores follow the
 * members of Object016ccce8) and destroyed first. FUN_0096a910's class
 * holds the same fields at +0xe8. */
struct State016b1168 /* derived name */
{
    State016b1168()
        : pivot{0.0f, 0.0f}, depthFadeNearCoff(0.0f), depthFadeFarCoff(0.0f), depthCoff{0.0f, 2.0f},
          lighting(0), lightingOption(0), useProbeLighting(0), shadow(0), clip(0), intensity(1.0f),
          sunCoff(1.0f), sunPenetration(0.0f), lightShaftScale(0.0f), specularIntensity(1.0f),
          ambientCoff(1.0f), diffuseCoff(1.0f), fogCoff(1.0f), heightFog(0), bumpScale(1.0f),
          doubleSide(0), softDepth(0.01f), morphIn(0.0f), morphOut(0.0f), shadowFlag(0xffffffff),
          blurRatio(0.0f), cameraBlurRatio(0.0f), roughnessScale(1.0f), refraction(0),
          alphaByAngle(0), alphaByAngleStart(0.0f), alphaByAngleCurve(1.0f), rippleDepthAlpha(0.2f)
    {
    }

    float pivot[2];                                /* +0x78: "pivot" */
    float depthFadeNearCoff;                       /* +0x80: "depthFadeNearCoff" */
    float depthFadeFarCoff;                        /* +0x84: "depthFadeFarCoff" */
    float depthCoff[2];                            /* +0x88: "depthCoff" */
    int lighting;                                  /* +0x90: "lighting" */
    u32 lightingOption;                            /* +0x94: "lightingOption" */
    int useProbeLighting;                          /* +0x98: "useProbeLighting" */
    int shadow;                                    /* +0x9c: "shadow" */
    int clip;                                      /* +0xa0: "clip" */
    float intensity;                               /* +0xa4: "intensity" */
    float sunCoff;                                 /* +0xa8: "sunCoff" */
    float sunPenetration;                          /* +0xac: "sunPenetration" */
    float lightShaftScale;                         /* +0xb0: "lightShaftScale" */
    float specularIntensity;                       /* +0xb4: "specularIntensity" */
    float ambientCoff;                             /* +0xb8: "ambientCoff" and "shCoff" */
    float diffuseCoff;                             /* +0xbc: "diffuseCoff" */
    float fogCoff;                                 /* +0xc0: "fogCoff" */
    int heightFog;                                 /* +0xc4: "heightFog" */
    float bumpScale;                               /* +0xc8: "bumpScale" */
    int doubleSide;                                /* +0xcc: "doubleSide" */
    float softDepth;                               /* +0xd0: "softDepth" */
    float morphIn;                                 /* +0xd4: "morphIn" */
    float morphOut;                                /* +0xd8: "morphOut" */
    u32 shadowFlag;                                /* +0xdc: "shadowFlag" */
    float blurRatio;                               /* +0xe0: "blurRatio" */
    float cameraBlurRatio;                         /* +0xe4: "cameraBlurRatio" */
    float roughnessScale;                          /* +0xe8: "roughnessScale" */
    int refraction;                                /* +0xec: "refraction" */
    int alphaByAngle;                              /* +0xf0: "alphaByAngle" */
    float alphaByAngleStart;                       /* +0xf4: "alphaByAngleStart" */
    float alphaByAngleCurve;                       /* +0xf8: "alphaByAngleCurve" */
    float rippleDepthAlpha;                        /* +0xfc: "rippleDepthAlpha" */
    Ref00503fb0<Object016b9108> ExtraMaterialData; /* +0x100: "ExtraMaterialData" */
};

/* derived names: the class whose vtable is at 0x16b1168
 * (config/vtables.derived.base.txt; stored by FUN_00953a30), slot 6 kept
 * from the class at 0x16b10c8, slot 9 its own (FUN_009611a0, the function
 * that follows FUN_00961140, defined below: the class's key function, so
 * this unit emits the vtable). It declares no destructor: this unit, which
 * constructs it, emits the destructors, the implicit destructor hinted (its body costs 315 at the unit stage, under
 * the limit of 325, so the deleting one, slot 1 at 0x137e550, holds it as
 * the base does). The complete one, slot 0 at 0x137e3b0, stores no vptr of
 * its own: the reference at +0x100 is released, then Class137ba70's bases
 * (the base at +0x30's vptr and reference, then the root class's). The
 * shape of the class at 0x16b1640 (leaf_0096a910.cpp). */
class Object016b1168 : public Object016b10c8, public State016b1168 /* derived name */
{
  public:
    Object016b1168(const Name &name) : Object016b10c8(name) {}

    Object016b9108 *slot9(const RenderSource009611a0 *source);
};

/* derived name: the creator of Object016b1168, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x108 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the rest inlined after it. */
Object016b9108 *FUN_00953a30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1168));
    D_59458a4.lock();
    D_59458a8 = D_5821210;
    return new (memory) Object016b1168(name);
}

/* derived name: slot 9 (FUN_009611a0): under the lock at +0x50, the source's
 * two objects kept once each when they are of their types (the first
 * looked at only while none is kept, the second only when there is one);
 * then a render object made (Object016b0fb0, under the empty name), kept at
 * +0x70, given the source's held object, its name, this information object
 * and its int, and set up from this object (FUN_0095b9a0) */
Object016b9108 *Object016b1168::slot9(const RenderSource009611a0 *source)
{
    lock50.lock();
    if (!linked) {
        Object016b9108 *textureSet = source->object10;
        linked =
            textureSet && isA(textureSet, D_5821a08) ? static_cast<Class137ba70 *>(textureSet) : 0;
    }
    Object016b9108 *second = source->object18;
    if (second && !unknown48)
        unknown48 = isA(second, D_58331e8) ? second : 0;
    lock50.unlock();
    Object016b0fb0 *object =
        static_cast<Object016b0fb0 *>(FUN_00cbc5a0(D_5945a38, D_5821220, Name(), 0));
    renderObject = object;
    object->held170.set(source->held8);
    object->name168 = *source->name;
    object->Object016cc450::unknown8.set(this);
    object->unknown1f0 = source->unknown28;
    object->FUN_0095b9a0(this);
    return renderObject;
}
