/* src/include/tlg_game_object016cd1b0.h: the particles' simulator
 * ("TricoParticleSimulatorNormal", the class whose vtable is at 0x16b1640)
 * and the object its slot 9 makes (0x16cd1b0) (game region;
 * docs/TARGETS.md). The fields' names are the registrations'
 * (FUN_0092ddb0, FUN_0096ac80); every other name is derived. */
#ifndef TLG_GAME_OBJECT016CD1B0_H
#define TLG_GAME_OBJECT016CD1B0_H

#include "tlg_game_multibase.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc6c0.h"
#include "tlg_game_tricowind.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the eight words FUN_013803d0 copies in one 32-byte move
 * (0x138045b), where the nine before them go one by one: a part of its own */
struct Motion0096e710 { /* derived name */

    Motion0096e710()
        : rotateCoff(1.0f), rotateLowInitVelocity(1.0f), alignAttractive(0.0f), folloupRate(0.0f),
          unknown10(1.0f), unknown14(0.0f), unknown18(0), rule(1)
    {
    }

    float rotateCoff;            /* +0x0: "rotateCoff" */
    float rotateLowInitVelocity; /* +0x4: "rotateLowInitVelocity" */
    float alignAttractive;       /* +0x8: "alignAttractive" */
    float folloupRate;           /* +0xc: "folloupRate" */
    float unknown10;             /* +0x10: 1.0 */
    float unknown14;             /* +0x14 */
    int unknown18;               /* +0x18 */
    int rule;                    /* +0x1c: "rule", 1 */
};

/* derived names: the settings the simulator registers from +0x80 and the
 * object it makes keeps from +0x50, copied field by field by FUN_013803d0:
 * the same values from both constructors (0x96aadd to 0x96ab40; 0x96e93e to
 * 0x96e965) */
struct Settings0096e710 { /* derived name */

    Settings0096e710()
        : vector0(0.0f, -1.0f, 0.0f, 0.0f), acceleration(0.0f, 0.0f, 0.0f, 1.0f), speedCoff(1.0f),
          scaleCoff{1.0f, 1.0f}, scaleLowInit{0.0f, 0.0f}, instanceScaleCoff{1.0f, 1.0f},
          instanceScaleOffsetResistance{0.0f, 0.0f}
    {
    }

    Float4A vector0;                        /* +0x0: 0, -1, 0, 0 */
    Float4A acceleration;                   /* +0x10: "acceleration" */
    float speedCoff;                        /* +0x20: "speedCoff" */
    float scaleCoff[2];                     /* +0x24: "scaleCoff" */
    float scaleLowInit[2];                  /* +0x2c: "scaleLowInit" */
    float instanceScaleCoff[2];             /* +0x34: "instanceScaleCoff" */
    float instanceScaleOffsetResistance[2]; /* +0x3c: "instanceScaleOffsetResistance" */
    Motion0096e710 motion;                  /* +0x44 */
};

/* What FUN_0096a910 adds to Object016b15a0 for the class at 0x16b1640: the
 * fields of the type "TricoParticleSimulatorNormal" (0x180 bytes, parent
 * ParticleUpdateObjectInformation; FUN_0096ac80, 0x96ac80..0x96e630)
 * from +0x80, typed by the kinds of the descriptors it registers (4 a
 * float, 5 two floats, 7 four floats, 0 an int, 1 a u32) under the
 * registration's names; from +0xe8 the fields of FUN_00953a30's class at
 * +0x78 (State016b1168), of which this type registers a part: the others
 * keep that class's types under derived names. A base with no virtual
 * function, declared after Object016b15a0, so it is built after it (its
 * stores follow Object016b15a0's vptr stores) and destroyed first; all set
 * by the constructor but +0xe4 and +0x178. The first part, +0x80 to +0xe3,
 * is the one the simulated object keeps a copy of (Settings0096e710). */
struct State016b1640 : public Settings0096e710 /* derived name */
{
    State016b1640()
        : pivot{0.0f, 0.0f}, depthFadeNearCoff(0.0f), depthFadeFarCoff(0.0f), unknownf8{0.0f, 2.0f},
          lighting(0), unknown104(0), unknown108(0), shadow(0), clip(0), unknown114(1.0f),
          sunCoff(1.0f), sunPenetration(0.0f), lightShaftScale(0.0f), unknown124(1.0f),
          ambientCoff(1.0f), diffuseCoff(1.0f), fogCoff(1.0f), heightFog(0), bumpScale(1.0f),
          doubleSide(0), unknown140(0.01f), morphIn(0.0f), morphOut(0.0f), shadowFlag(0xffffffff),
          unknown150(0.0f), unknown154(0.0f), unknown158(1.0f), unknown15c(0), unknown160(0),
          unknown164(0.0f), unknown168(1.0f), unknown16c(0.2f)
    {
    }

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
 * from the class at 0x16b15a0, slot 9 its own (FUN_0096e710, the key
 * function, leaf_0096a910.cpp). It declares no destructor: the unit of the
 * key function emits the vtable and the destructors, the implicit
 * destructor hinted (its body costs 315 at the unit stage, under the limit
 * of 325, so the deleting one, slot 1 at 0x1381a00, holds it as the base
 * does). The complete one, slot 0 at
 * 0x1381860, stores no vptr of its own: the reference at +0x170 is
 * released, then Class137ba70's bases (the base at +0x30's vptr and
 * reference, then the root class's). */
class Object016b1640 : public Object016b15a0, public State016b1640 /* derived name */
{
  public:
    Object016b1640(const Name &name) : Object016b15a0(name) {}

    void *slot9(void *context); /* FUN_0096e710: a simulated object */
};

/* derived names: what slot 9 of the simulator is given (FUN_0096e710): the
 * request of Object016cc6c0, whose target is kept as the simulator's
 * child40 when it is a wind object, then the objects kept as its child48 and
 * child50, the one the new object holds at +0xe0 and a pointer it keeps at
 * +0x40 */
struct Request016cd1b0 : Request016cc6c0 { /* derived name */
    Object016b9108 *object10;              /* +0x10 */
    Object016b9108 *object18;              /* +0x18 */
    Object016b9108 *held20;                /* +0x20 */
    void *unknown28;                       /* +0x28 */
};

/* derived names: the bases at +0x28 and +0x30 of the class at 0x16cd290: one
 * slot each, pure */
struct Argument01380900; /* leaf_01381810.cpp */

class Base016cd290_28 /* derived name */
{
  public:
    virtual int FUN_01380900(Argument01380900 *argument) = 0;
};

class Base016cd290_30 /* derived name */
{
  public:
    virtual void FUN_01380980() = 0; /* not traced */
};

/* The base at +0x38: two slots (0x1380640, the shared empty body 0x1af750),
 * not traced, and the request's last pointer, stored before the vptrs of the
 * class (0x96e9e2, the vptrs from 0x96e9e6), as only a base's field is. */
class Base016cd290_38 /* derived name */
{
  public:
    explicit Base016cd290_38(void *object) : unknown40(object) {}

    virtual void slot0(); /* derived name; 0x1380640, not traced */
    virtual void slot1(); /* derived name; 0x1af750, not traced */

    void *unknown40; /* +0x40 */
    void *unknown48; /* +0x48: not set by the constructor; read by FUN_01380850 */
};

/* derived names: what the simulated object is a particle object by: the
 * object of Object016cc6c0 with its three bases, 0x50 bytes. A class of its
 * own: the settings after it (+0x50) are made BEFORE it (0x96e93e, then the
 * first vptr at 0x96e97c), so they are the base declared first, and the
 * polymorphic one takes offset 0 whole. */
class ObjectBase016cd290 /* derived name */
    : public Object016cc6c0,
      public Base016cd290_28,
      public Base016cd290_30,
      public Base016cd290_38
{
  public:
    ObjectBase016cd290(Object016b9108 *owner, const Request016cd1b0 &request)
        : Object016cc6c0(owner, request), Base016cd290_38(request.unknown28)
    {
    }
};

/* derived names: the settings kept from the simulator (+0x50) and from its
 * wind object (+0xb4, +0xc0) */
struct SimulatedSettings016cd290 : public Settings0096e710 { /* derived name */
    WindRotate0096e710 windRotate;                           /* +0xb4 */
    WindScale0096e710 windScale;                             /* +0xc0 */
};

/* The class whose vtable is at 0x16cd290 (config/vtables.derived.base.txt;
 * stored by FUN_0096e710): its destructor (0x1380670, slot 0) stores the
 * five vptrs (+0x28 and +0x30 in one store) and releases the counted
 * reference at +0xe0 before the base's; slots 3 to 5 its own (0x1380850,
 * the shared empty body 0x1af750, pure). */
class Object016cd290 /* derived name */
    : public SimulatedSettings016cd290,
      public ObjectBase016cd290
{
  public:
    Object016cd290(Object016b9108 *owner, const Request016cd1b0 &request)
        : ObjectBase016cd290(owner, request), unknownd0(0), unknowne0(request.held20)
    {
    }

    virtual ~Object016cd290();
    virtual void slot3();            /* derived name; 0x1380850, not traced */
    virtual void slot4();            /* derived name; 0x1af750, not traced */
    virtual void FUN_01380880() = 0; /* slot 5 */

    int unknownd0; /* +0xd0: whether the generator's path is aligned (FUN_013803d0) */
    int unknownd4; /* +0xd4: 2 for a particleType of 3, else whether it is above 1 */
    int unknownd8; /* +0xd8: whether the particleType is 4 */
    int unknowndc; /* +0xdc: the wind's windType */

  private:
    Ref00503fb0<Object016b9108> unknowne0; /* +0xe0 */
};

/* derived names: the class whose vtable is at 0x16cd1b0
 * (config/vtables.derived.base.txt; stored by FUN_0096e710, the slot 9 of
 * the simulator that makes it, 0x100 bytes), over Object016cd290: slots 5
 * to 10 its own, the overriders of the bases' pure ones. No destructor of
 * its own: slots 0 and 1 are Object016cd290's (0x1380670, 0x1380760). */
class Object016cd1b0 : public Object016cd290 /* derived name */
{
  public:
    /* inlined in FUN_0096e710 (0x96ea43 to 0x96eaa1): the simulator's
     * settings copied, as slot 5 does again */
    Object016cd1b0(Object016b1640 *owner, const Request016cd1b0 &request);

    void FUN_01380880();                          /* slot 5 */
    int FUN_01380900(Argument01380900 *argument); /* slot 6 (its thunk 0x13805c0) */
    void FUN_01380980();                          /* slot 7 (its thunk 0x1380630); not traced */
    /* slots 8 to 10, Object016cc450's: 0x1381810, 0x137c160, 0x137c170 */
    int FUN_0137ba60();
    void FUN_0137ba50();
    void FUN_0137ba70(int bits);

    Object016ccce8 *mode; /* +0xe8: the simulator's render object information */
    float unknownf0;      /* +0xf0: the settings' motion.unknown10 */
};

/* derived name: the simulator's settings copied when there is one and the
 * caller asks for it (leaf_013803d0.cpp) */
void FUN_013803d0(Object016cd1b0 *self, Object016b1640 *source, int copy); /* derived name */

inline Object016cd1b0::Object016cd1b0(Object016b1640 *owner, const Request016cd1b0 &request)
    : Object016cd290(owner, request)
{
    FUN_013803d0(this, owner, 1);
    unknownf0 = motion.unknown10;
}

static_assert(sizeof(Object016cd1b0) == 0x100, "Object016cd1b0");

#endif
