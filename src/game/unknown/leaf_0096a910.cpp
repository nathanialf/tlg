/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5821c10]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5821c10;

/* What FUN_0096a910 adds to Object016b15a0 for the class at 0x16b1640: the
 * fields of the type "TricoParticleSimulatorNormal" (0x180 bytes, parent
 * ParticleUpdateObjectInformation; FUN_0096ac80, 0x96ac80..0x96e630)
 * from +0x78, typed by the kinds of the descriptors it registers (4 a
 * float, 5 two floats, 7 four floats, 0 an int, 1 a u32) under the
 * registration's names; from +0xe8 the fields of FUN_00953a30's class at
 * +0x78 (State016b1168), of which this type registers a part: the others
 * keep that class's types under derived names. A base with no virtual
 * function, declared after Object016b15a0, so it is built after it (its
 * stores follow Object016b15a0's vptr stores) and destroyed first; all set
 * by the constructor but +0x78, +0xe4 and +0x178. */
struct State016b1640 /* derived name */
{
    State016b1640()
        : unknown80(0.0f), unknown84(-1.0f), unknown88(0.0f), unknown8c(0.0f),
          acceleration{0.0f, 0.0f, 0.0f, 1.0f}, speedCoff(1.0f), scaleCoff{1.0f, 1.0f},
          scaleLowInit{0.0f, 0.0f}, instanceScaleCoff{1.0f, 1.0f},
          instanceScaleOffsetResistance{0.0f, 0.0f}, rotateCoff(1.0f), rotateLowInitVelocity(1.0f),
          alignAttractive(0.0f), folloupRate(0.0f), unknownd4(1.0f), unknownd8(0.0f), unknowndc(0),
          rule(1), pivot{0.0f, 0.0f}, depthFadeNearCoff(0.0f), depthFadeFarCoff(0.0f),
          unknownf8{0.0f, 2.0f}, lighting(0), unknown104(0), unknown108(0), shadow(0), clip(0),
          unknown114(1.0f), sunCoff(1.0f), sunPenetration(0.0f), lightShaftScale(0.0f),
          unknown124(1.0f), ambientCoff(1.0f), diffuseCoff(1.0f), fogCoff(1.0f), heightFog(0),
          bumpScale(1.0f), doubleSide(0), unknown140(0.01f), morphIn(0.0f), morphOut(0.0f),
          shadowFlag(0xffffffff), unknown150(0.0f), unknown154(0.0f), unknown158(1.0f),
          unknown15c(0), unknown160(0), unknown164(0.0f), unknown168(1.0f), unknown16c(0.2f)
    {
    }

    u8 unknown78[0x8];
    float unknown80;                        /* +0x80 */
    float unknown84;                        /* +0x84: -1.0 */
    float unknown88;                        /* +0x88 */
    float unknown8c;                        /* +0x8c */
    float acceleration[4];                  /* +0x90: "acceleration" */
    float speedCoff;                        /* +0xa0: "speedCoff" */
    float scaleCoff[2];                     /* +0xa4: "scaleCoff" */
    float scaleLowInit[2];                  /* +0xac: "scaleLowInit" */
    float instanceScaleCoff[2];             /* +0xb4: "instanceScaleCoff" */
    float instanceScaleOffsetResistance[2]; /* +0xbc: "instanceScaleOffsetResistance" */
    float rotateCoff;                       /* +0xc4: "rotateCoff" */
    float rotateLowInitVelocity;            /* +0xc8: "rotateLowInitVelocity" */
    float alignAttractive;                  /* +0xcc: "alignAttractive" */
    float folloupRate;                      /* +0xd0: "folloupRate" */
    float unknownd4;                        /* +0xd4: 1.0 */
    float unknownd8;                        /* +0xd8 */
    int unknowndc;                          /* +0xdc */
    int rule;                               /* +0xe0: "rule", 1 */
    u8 unknowne4[0x4];
    float pivot[2];                         /* +0xe8: "pivot" */
    float depthFadeNearCoff;                /* +0xf0: "depthFadeNearCoff" */
    float depthFadeFarCoff;                 /* +0xf4: "depthFadeFarCoff" */
    float unknownf8[2];                     /* +0xf8: depthCoff's place */
    int lighting;                           /* +0x100: "lighting" */
    u32 unknown104;                         /* +0x104: lightingOption's place */
    int unknown108;                         /* +0x108 */
    int shadow;                             /* +0x10c: "shadow" */
    int clip;                               /* +0x110: "clip" */
    float unknown114;                       /* +0x114: intensity's place */
    float sunCoff;                          /* +0x118: "sunCoff" */
    float sunPenetration;                   /* +0x11c: "sunPenetration" */
    float lightShaftScale;                  /* +0x120: "lightShaftScale" */
    float unknown124;                       /* +0x124: specularIntensity's place */
    float ambientCoff;                      /* +0x128: "ambientCoff" */
    float diffuseCoff;                      /* +0x12c: "diffuseCoff" */
    float fogCoff;                          /* +0x130: "fogCoff" */
    int heightFog;                          /* +0x134: "heightFog" */
    float bumpScale;                        /* +0x138: "bumpScale" */
    int doubleSide;                         /* +0x13c: "doubleSide" */
    float unknown140;                       /* +0x140: softDepth's place, 0.01 */
    float morphIn;                          /* +0x144: "morphIn" */
    float morphOut;                         /* +0x148: "morphOut" */
    u32 shadowFlag;                         /* +0x14c: "shadowFlag" */
    float unknown150;                       /* +0x150 */
    float unknown154;                       /* +0x154 */
    float unknown158;                       /* +0x158: 1.0 */
    int unknown15c;                         /* +0x15c */
    int unknown160;                         /* +0x160 */
    float unknown164;                       /* +0x164 */
    float unknown168;                       /* +0x168: 1.0 */
    float unknown16c;                       /* +0x16c: 0.2 */
    Ref00503fb0<Object016b9108> unknown170; /* +0x170 */
    u8 unknown178[0x8];
};

/* derived names: the class whose vtable is at 0x16b1640
 * (config/vtables.derived.base.txt; stored by FUN_0096a910), slot 6 kept
 * from the class at 0x16b15a0, slot 9 its own (FUN_0096e710; not declared).
 * It declares no destructor: every function of it lies in the stretch of
 * inline functions, so this unit, which constructs it, emits the vtable
 * and the destructors, the implicit destructor hinted (its body costs 315
 * at the unit stage, under the limit of 325, so the deleting one, slot 1
 * at 0x1381a00, holds it as the base does). The complete one, slot 0 at
 * 0x1381860, stores no vptr of its own: the reference at +0x170 is
 * released, then Class137ba70's bases (the base at +0x30's vptr and
 * reference, then the root class's). */
class Object016b1640 : public Object016b15a0, public State016b1640 /* derived name */
{
  public:
    Object016b1640(const Name &name) : Object016b15a0(name) {}
};

/* derived name: the creator of Object016b1640, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x180 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the rest inlined after it. */
Object016b9108 *FUN_0096a910(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1640));
    D_59458a4.lock();
    D_59458a8 = D_5821c10;
    return new (memory) Object016b1640(name);
}
