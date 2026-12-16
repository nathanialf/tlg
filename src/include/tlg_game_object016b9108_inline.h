/* src/include/tlg_game_object016b9108_inline.h: the classes derived from
 * Object016b9108 whose vtables share slots 0 and 1, the destructor pair
 * 0x1386090/0x1386110 (game region; docs/TARGETS.md). Every name here is
 * derived. The pair is byte for byte Object016b9108's own pair modulo
 * addresses: an empty destructor that inlines the base's. Read as the
 * inline destructor of each class, the copies folded by the linker into one
 * body (docs/DECISIONS.md D15: one name per address), the pair is claimed
 * once, from the class whose storer has the lowest address,
 * Object016c7700 (its implicit destructor, emitted by the unit of its
 * creator, leaf_0036ac20.cpp); the others' destructors are inline, so no
 * unit of the tree emits them until their constructors are written. */
#ifndef TLG_GAME_OBJECT016B9108_INLINE_H
#define TLG_GAME_OBJECT016B9108_INLINE_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_particleswing.h"
#include "tlg_math.h"
#include "tlg_game_value004af700.h"

struct Object01382e60; /* tlg_game_object01382e60.h */
class Object016b85e0;  /* tlg_game_object016b85e0.h */

/* derived name: the value every Object016c7738 starts with, four ints its
 * creator FUN_00371bc0 copies member by member (`mov dword; shr rax, 0x20;
 * mov dword` from 0x57d0000) */
extern Value004af700 D_57d0000;

/* derived name: the value Object016cd4d8, Object016cd510 and Object016cdd18
 * start with, copied member by member by their creators FUN_009957e0,
 * FUN_009959a0 and FUN_009b62f0 (from 0x5822b10) */
extern Value004af700 D_5822b10;

/* derived name: the value Object016cd3f8 starts with, copied member by
 * member by its creator FUN_00991bf0 (from 0x58224c0) */
extern Value004af700 D_58224c0;

/* derived names: the class whose vtable is at 0x16c7700
 * (config/vtables.derived.base.txt, stored by FUN_0036ac20): its slots 2 to
 * 4 are the base's. 0x40 bytes (`mov edi, 0x40` before operator new in its
 * creator). Its fields are traced only where the creator sets them.
 * The destructor is implicit: FUN_01386090 and the deleting
 * FUN_01386110 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_0036ac20.cpp) emits the vtable
 * with both. */
class Object016c7700 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_0036ac20: the base built from the name, then
     * zero at +0x24, then six floats (one 16-byte constant and one eight-byte immediate) */
    Object016c7700(const Name &name)
        : Object016b9108(name), unknown24(0), unknown28(0.0f), unknown2c(1.0f), unknown30(0.1f),
          unknown34(0.1f), unknown38(0.1f), unknown3c(0.1f)
    {
    }

  private:
    int unknown24;   /* +0x24: 0 from the constructor */
    float unknown28; /* +0x28: 0.0 from the constructor */
    float unknown2c; /* +0x2c: 1.0 from the constructor */
    float unknown30; /* +0x30: 0.1 from the constructor */
    float unknown34; /* +0x34: 0.1 from the constructor */
    float unknown38; /* +0x38: 0.1 from the constructor */
    float unknown3c; /* +0x3c: 0.1 from the constructor */
};

/* derived names: the class whose vtable is at 0x16c7738
 * (config/vtables.derived.base.txt, stored by FUN_00371bc0): its slots 2 to
 * 4 are the base's. 0xa0 bytes (`mov edi, 0xa0` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016c7738 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00371bc0: the base built from the name, then
     * the body: the fields in their order, the value at +0x40 copied member by member from D_57d0000 (`mov dword; shr rax, 0x20; mov dword`) */
    Object016c7738(const Name &name) : Object016b9108(name)
    {
        unknown24 = 0;
        unknown30 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown40.set(D_57d0000);
        unknown50 = 0;
        unknown54 = 0;
        unknown58 = 0;
        unknown60 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown70 = 0;
        unknown80 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown90 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~Object016c7738() {}

  private:
    int unknown24; /* +0x24: 0 from the constructor */
    u8 unknown28[0x8];
    Float4A unknown30;       /* +0x30: zero from the constructor; not traced */
    Value004af700 unknown40; /* +0x40: D_57d0000 from the constructor */
    int unknown50;           /* +0x50: 0 from the constructor */
    int unknown54;           /* +0x54: 0 from the constructor */
    int unknown58;           /* +0x58: 0 from the constructor */
    u8 unknown5c[0x4];
    Float4A unknown60; /* +0x60: zero from the constructor; not traced */
    int unknown70;     /* +0x70: 0 from the constructor */
    u8 unknown74[0xc];
    Float4A unknown80; /* +0x80: zero from the constructor; not traced */
    Float4A unknown90; /* +0x90: zero from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x16cada8
 * (config/vtables.derived.base.txt, stored by FUN_00474ae0): its slots 2 to
 * 4 are the base's. 0x60 bytes (`mov edi, 0x60` before operator new in its
 * creator). Its fields are traced only where the creator sets them. */
class Object016cada8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00474ae0: the base built from the name, then
     * (0, 0, 0, 1) at +0x30 and +0x40 (one 32-byte constant), zero at +0x50 */
    Object016cada8(const Name &name)
        : Object016b9108(name), unknown30(0.0f, 0.0f, 0.0f, 1.0f),
          unknown40(0.0f, 0.0f, 0.0f, 1.0f), unknown50(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    virtual ~Object016cada8() {}

  private:
    u8 unknown24[0xc];
    Float4A unknown30; /* +0x30: (0, 0, 0, 1) from the constructor; not traced */
    Float4A unknown40; /* +0x40: (0, 0, 0, 1) from the constructor; not traced */
    Float4 unknown50;  /* +0x50: zero from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x16cb920
 * (config/vtables.derived.base.txt, stored by FUN_007a1fb0): its slots 2 to
 * 4 are the base's. 0x80 bytes (`mov edi, 0x80` before operator new in its
 * creator): the fields of Base016cb958 (tlg_game_base016cbbf8.h) as a member
 * at +0x24, stored after the vptr. */
class Object016cb920 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_007a1fb0: the base built from the name, the
     * vptr, then the member's fields */
    Object016cb920(const Name &name) : Object016b9108(name) {}

    virtual ~Object016cb920() {}

  private:
    Base016cb958 unknown24; /* +0x24: not traced */
    u8 unknown74[0xc];
};

/* derived names: the class whose vtable is at 0x16cba38
 * (config/vtables.derived.base.txt, stored by FUN_007a28d0): its slots 2 to
 * 4 are the base's. 0xa0 bytes (`mov edi, 0xa0` before operator new in its
 * creator): the fields of Base016cba70 (tlg_game_base016cbbf8.h) as a member
 * at +0x24, stored after the vptr. */
class Object016cba38 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_007a28d0: the base built from the name, the
     * vptr, then the member's fields */
    Object016cba38(const Name &name) : Object016b9108(name) {}

    virtual ~Object016cba38() {}

  private:
    Base016cba70 unknown24; /* +0x24: not traced */
};

/* derived names: the class whose vtable is at 0x16cbbc0
 * (config/vtables.derived.base.txt, stored by FUN_007ad930): its slots 2 to
 * 4 are the base's. 0x40 bytes (`mov edi, 0x40` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cbbc0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_007ad930: the base built from the name, then
     * zero at +0x24 and +0x28, then 1.0 four times from +0x30 (one 16-byte constant) */
    Object016cbbc0(const Name &name)
        : Object016b9108(name), unknown24(0), unknown28(0), unknown30(1.0f, 1.0f, 1.0f, 1.0f)
    {
    }

    virtual ~Object016cbbc0() {}

  private:
    int unknown24; /* +0x24: 0 from the constructor */
    int unknown28; /* +0x28: 0 from the constructor */
    u8 unknown2c[0x4];
    Float4 unknown30; /* +0x30: 1.0 in every lane from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x16cbfe8
 * (config/vtables.derived.base.txt, stored by FUN_0082fc00), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). 0x38 bytes (`mov edi, 0x38`
 * before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cbfe8 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_0082fc00: the base built from the name, then
     * zero at +0x34 */
    Object016cbfe8(const Name &name) : Object01343880(name), unknown34(0) {}

    virtual ~Object016cbfe8() {}

  private:
    int unknown34; /* +0x34: 0 from the constructor */
};

/* derived names: the class whose vtable is at 0x16cc1f0
 * (config/vtables.derived.base.txt, stored by FUN_00872910): its slots 2 to
 * 4 are the base's. 0x68 bytes (`mov edi, 0x68` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cc1f0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00872910: the base built from the name, then
     * zero from +0x24 to the end (two 32-byte stores and one four-byte store) */
    Object016cc1f0(const Name &name) : Object016b9108(name), unknown24() {}

    virtual ~Object016cc1f0() {}

  private:
    int unknown24[0x11]; /* +0x24: zero from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x16cd3f8
 * (config/vtables.derived.base.txt, stored by FUN_00991bf0): its slots 2 to
 * 4 are the base's. 0xb0 bytes (`mov edi, 0xb0` before operator new in its
 * creator). The executable registers it as "HomingHandTarget" (type record
 * 0x58222f8, size 0xb0, registered in FUN_009c42e0): the field names from
 * +0x24 to +0x70 are the registration's, with its kinds (int, unsigned at
 * +0x44, float, a 16-byte vector at +0x50 and +0x60); +0x74 and +0xa0 are not
 * registered. */
class Object016cd3f8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00991bf0: the base built from the name, then
     * the body: the fields in their order, the value at +0x60 copied member by member from D_58224c0, then bit 0 of the flags at +0x16 set */
    Object016cd3f8(const Name &name) : Object016b9108(name)
    {
        enableDistanceCheck = 1;
        enableCoordinateCorrection = 0;
        isWristPos = 1;
        allowPAOverwrite = 0;
        enableLimit = 0;
        absoluteRatio = 0.0f;
        ikBlend = 1.0f;
        aliveTime = 0.0f;
        wristModifyAxis = 2;
        wristModifyInfluence = 1.0f;
        maxDistance = 2.0f;
        pivot = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        detachMask.set(D_58224c0);
        influence = 1.0f;
        unknown74 = 0;
        unknowna0 = 0;
        flags16 |= 1;
    }

    virtual ~Object016cd3f8() {}

    /* public: FUN_00f8c790 sets five of them on the object it makes */
    int enableDistanceCheck;        /* +0x24: 1 from the constructor */
    int enableCoordinateCorrection; /* +0x28: 0 from the constructor */
    int isWristPos;                 /* +0x2c: 1 from the constructor */
    int allowPAOverwrite;           /* +0x30: 0 from the constructor */
    int enableLimit;                /* +0x34: 0 from the constructor */
    float absoluteRatio;            /* +0x38: 0.0 from the constructor */
    float ikBlend;                  /* +0x3c: 1.0 from the constructor */
    float aliveTime;                /* +0x40: 0.0 from the constructor */
    unsigned wristModifyAxis;       /* +0x44: 2 from the constructor */
    float wristModifyInfluence;     /* +0x48: 1.0 from the constructor */
    float maxDistance;              /* +0x4c: 2.0 from the constructor */
    Float4 pivot;                   /* +0x50: zero from the constructor (an unaligned store) */
    Value004af700 detachMask;       /* +0x60: D_58224c0 from the constructor, member by member */
    float influence;                /* +0x70: 1.0 from the constructor */
    int unknown74;                  /* +0x74: 0 from the constructor */
    u8 unknown78[0x28];
    void *unknowna0; /* +0xa0: null from the constructor */
    u8 unknowna8[0x8];
};

/* derived names: the class whose vtable is at 0x16cd4d8
 * (config/vtables.derived.base.txt, stored by FUN_009957e0): its slots 2 to
 * 4 are the base's. 0x90 bytes (`mov edi, 0x90` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cd4d8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009957e0: the base built from the name, then
     * the body: the fields in their order, the value at +0x30 copied member by member from D_5822b10 */
    Object016cd4d8(const Name &name) : Object016b9108(name)
    {
        unknown30.set(D_5822b10);
        unknown40 = 0;
        unknown50 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
        unknown60 = 0;
        unknown70 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
        planeAngleLimits_DF = 0;
        unknown84 = 45.0f;
        unknown88 = 0;
    }

    virtual ~Object016cd4d8() {}

    /* public: FUN_01384a40 sets +0x30, +0x50, +0x70 and +0x84 on the four it makes */
    u8 unknown24[0xc];
    Value004af700 unknown30; /* +0x30: D_5822b10 from the constructor; a quaternion from
                                FUN_01384a40 (one aligned 16-byte store) */
    int unknown40;           /* +0x40: 0 from the constructor */
    u8 unknown44[0xc];
    Float4 unknown50; /* +0x50: (-45, 45, 0, 1) from the constructor; x and y set to
                         (-180, 180) by FUN_01384a40 */
    int unknown60;    /* +0x60: 0 from the constructor */
    u8 unknown64[0xc];
    Float4 unknown70;        /* +0x70: (-45, 45, 0, 1) from the constructor; x and y set to
                         (-70, 70) by FUN_01384a40 */
    int planeAngleLimits_DF; /* +0x80: registered (kind 1, "JointLimitParam", FUN_009c42e0 0x9c5e45);
                                0 from the constructor, one quadword with +0x84 (0x995952) */
    float unknown84;         /* +0x84: 45.0 from the constructor; 70 from FUN_01384a40 */
    int unknown88;           /* +0x88: 0 from the constructor */
    u8 unknown8c[0x4];
};

/* derived names: the class whose vtable is at 0x16cd510
 * (config/vtables.derived.base.txt, stored by FUN_009959a0): its slots 2 to
 * 4 are the base's. 0x70 bytes (`mov edi, 0x70` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cd510 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009959a0: the base built from the name, then
     * the body: the fields in their order, the value at +0x30 copied member by member from D_5822b10 */
    Object016cd510(const Name &name) : Object016b9108(name)
    {
        unknown30.set(D_5822b10);
        unknown40 = 0;
        unknown50 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
        unknown60 = 0;
    }

    virtual ~Object016cd510() {}

  private:
    u8 unknown24[0xc];
    Value004af700 unknown30; /* +0x30: D_5822b10 from the constructor */
    int unknown40;           /* +0x40: 0 from the constructor */
    u8 unknown44[0xc];
    Float4 unknown50; /* +0x50: (-45, 45, 0, 1) from the constructor; not traced */
    int unknown60;    /* +0x60: 0 from the constructor */
    u8 unknown64[0xc];
};

/* derived names: the class whose vtable is at 0x16cd6e0
 * (config/vtables.derived.base.txt, stored by FUN_009b3ef0): its slots 2 to
 * 4 are the base's, slots 5 to 6 its own (declared; not written). 0x28 bytes (`mov edi, 0x28`
 * before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cd6e0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009b3ef0: the base built from the name, then
     * zero at +0x24 */
    Object016cd6e0(const Name &name) : Object016b9108(name), inverted(0) {}

    virtual ~Object016cd6e0() {}

    /* FUN_01384830 (leaf_01384830.cpp): slot 6's result, its word turned
     * round while the flag at +0x24 is set */
    virtual Object01382e60 slot5(Object016b85e0 *node, void *second); /* derived name */
    virtual Object01382e60 slot6(Object016b85e0 *node,
                                 void *second); /* derived name; FUN_01383ec0 */

  private:
    int inverted; /* +0x24: 0 from the constructor (derived name) */
};

/* derived names: the class whose vtable is at 0x16cda90
 * (config/vtables.derived.base.txt, stored by FUN_009b4ac0), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). 0x48 bytes (`mov edi, 0x48`
 * before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cda90 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_009b4ac0: the base built from the name, then
     * (14, 45, 1, 0.02) at +0x34 (one 16-byte constant), zero at +0x44 */
    Object016cda90(const Name &name)
        : Object01343880(name), unknown34(14.0f, 45.0f, 1.0f, 0.02f), unknown44(0)
    {
    }

    virtual ~Object016cda90() {}

  private:
    Float4 unknown34; /* +0x34: (14, 45, 1, 0.02) from the constructor; not traced */
    int unknown44;    /* +0x44: 0 from the constructor */
};

/* derived names: the class whose vtable is at 0x16cdae8
 * (config/vtables.derived.base.txt, stored by FUN_009b4c40): its slots 2 to
 * 4 are the base's. 0x50 bytes (`mov edi, 0x50` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cdae8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009b4c40: the base built from the name, then
     * 1 at +0x24, zero from +0x30 (one 32-byte store) */
    Object016cdae8(const Name &name)
        : Object016b9108(name), unknown24(1), unknown30(0.0f, 0.0f, 0.0f, 0.0f),
          unknown40(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    virtual ~Object016cdae8() {}

  private:
    int unknown24; /* +0x24: 1 from the constructor */
    u8 unknown28[0x8];
    Float4A unknown30; /* +0x30: zero from the constructor; not traced */
    Float4A unknown40; /* +0x40: zero from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x16cdd18
 * (config/vtables.derived.base.txt, stored by FUN_009b62f0): its slots 2 to
 * 4 are the base's. 0x90 bytes (`mov edi, 0x90` before operator new in its creator). Its fields are traced only where the creator sets them. */
class Object016cdd18 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009b62f0: the base built from the name, then
     * the body: the fields in their order, the values at +0x30 and +0x40 copied member by member from D_5822b10 */
    Object016cdd18(const Name &name) : Object016b9108(name)
    {
        unknown30.set(D_5822b10);
        unknown40.set(D_5822b10);
        unknown50 = Float4(0.0f, 0.0f, 0.0f, 90.0f);
        unknown60 = 180.0f;
        unknown64 = 45.0f;
        unknown68 = 45.0f;
        unknown6c = Float4(90.0f, 90.0f, 10.0f, 10.0f);
        unknown7c = 0;
        unknown80 = 0;
    }

    virtual ~Object016cdd18() {}

  private:
    u8 unknown24[0xc];
    Value004af700 unknown30; /* +0x30: D_5822b10 from the constructor */
    Value004af700 unknown40; /* +0x40: D_5822b10 from the constructor */
    Float4 unknown50;        /* +0x50: (0, 0, 0, 90) from the constructor; not traced */
    float unknown60;         /* +0x60: 180.0 from the constructor */
    float unknown64;         /* +0x64: 45.0 from the constructor */
    float unknown68;         /* +0x68: 45.0 from the constructor */
    Float4 unknown6c;        /* +0x6c: (90, 90, 10, 10) from the constructor; not traced */
    int unknown7c;           /* +0x7c: 0 from the constructor */
    int unknown80;           /* +0x80: 0 from the constructor */
    u8 unknown84[0xc];
};

/* derived names: the class whose vtable is at 0x16cdd88
 * (config/vtables.derived.base.txt, stored by FUN_009bbab0), registered
 * "BirdHeadBaseParam" (FUN_009bbd20 0x9c2969: 0x1b0 bytes; the fields' names
 * are the registration's, kind 5 two floats, kind 6 three, kind 7 a vector):
 * its slots 2 to 4 are the base's. */
class Object016cdd88 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009bbab0: every field from a constant in
     * offset order (0x9bbbef to 0x9bbce4) */
    Object016cdd88(const Name &name)
        : Object016b9108(name), ctrlFlags(13), command(0), neckBoneLenMin(0.25f),
          neckBoneLenMax(0.5f), neckBoneLength(0.35f), headToNeckAngle(30.0f),
          mngrRootInterpPos(20.0f, 1.0f, 20.0f, 1.0f), mngrRootInterpRot(1.0f, 1.0f, 1.0f, 1.0f),
          mngrRootInterpVel(1.0f, 2.0f, 1.0f, 1.0f), rootSusMoveBorder(0.0f),
          rootSusByBend{0.0f, 1.0f}, rootSusByFreeMove{0.0f, 1.0f}, parentValidTime(3.0f),
          parentValidRatio(0.66f), parentRadiusMin(1.5f), parentRadiusMax(3.0f),
          parentRadiusNeck{1.5f, 3.0f}, parentRadiusHead{1.0f, 2.4f},
          parentOfs(0.6f, 0.0f, 0.0f, 1.0f), peepFrontYaw(280.0f), peepUpYaw(280.0f),
          peepDownYaw(280.0f), peepAddYaw(30.0f), peepUpPitch(80.0f), peepDownPitch(-80.0f),
          peepPitchMoveAmp(2.0f), peepPitchMoveFric(0.7f), peepPitchMoveMaxVel(270.0f),
          peepYawMoveAmp(2.0f), peepYawMoveFric(0.7f), peepYawMoveMaxVel(270.0f),
          peepTargetDistMin(3.0f), peepHeadRotMaxVel(360.0f, 360.0f, 360.0f, 1.0f),
          peepTargetNearAngle(45.0f), peepTargetNearDist(5.0f), peepTargetNearMin(0.0f),
          peepTargetNearOfs(-2.0f), peepTargetNearHeadRotMaxVel(220.0f), projValidRange(10.0f),
          projCoeffMax(10.0f), projCoeffNeck{3.0f, 5.0f, 3.0f}, projCoeffNeckPow{0.8f, 0.8f, 0.8f},
          projOfsNeckDistXZ(5.0f), projCoeffHead(0.3f), projCoeffHeadPow(0.8f),
          pivotNeckLengthRange{2.0f, 3.0f}, pivotHeadFollowRange{0.0f, 0.0f},
          pivotHeadFollowBrakeAmp(1.0f), pivotHeadFollowBrakeMin(0.0f), pivotIntensity(0.5f),
          pivotSetInterp(3.0f), pivotMoveAmp(10.0f), pivotMoveFric(0.5f), headOfsCorePitch(45.0f),
          headOfsFadePitch(25.0f), blendRatioNeck(0.0f), blendRatioHead(1.0f),
          blendBaseRatioAmp(2.5f), blendBaseRatioFric(0.4f), avoidNeckMoveSpeed(5.0f),
          avoidHeadRotSpeed(15.0f), nsTargetInterpolation(0), nsTargetInterpolationSpeed(180.0f),
          nsTargetInterpolationSpeedMove(180.0f), owYawLimit(0.0f)
    {
    }

    virtual ~Object016cdd88() {}

  private:
    int ctrlFlags;                        /* +0x24 */
    int command;                          /* +0x28 */
    float neckBoneLenMin;                 /* +0x2c */
    float neckBoneLenMax;                 /* +0x30 */
    float neckBoneLength;                 /* +0x34 */
    float headToNeckAngle;                /* +0x38 */
    Float4A mngrRootInterpPos;            /* +0x40 */
    Float4A mngrRootInterpRot;            /* +0x50 */
    Float4A mngrRootInterpVel;            /* +0x60 */
    float rootSusMoveBorder;              /* +0x70 */
    float rootSusByBend[2];               /* +0x74 */
    float rootSusByFreeMove[2];           /* +0x7c */
    float parentValidTime;                /* +0x84 */
    float parentValidRatio;               /* +0x88 */
    float parentRadiusMin;                /* +0x8c */
    float parentRadiusMax;                /* +0x90 */
    float parentRadiusNeck[2];            /* +0x94 */
    float parentRadiusHead[2];            /* +0x9c */
    Float4A parentOfs;                    /* +0xb0 */
    float peepFrontYaw;                   /* +0xc0 */
    float peepUpYaw;                      /* +0xc4 */
    float peepDownYaw;                    /* +0xc8 */
    float peepAddYaw;                     /* +0xcc */
    float peepUpPitch;                    /* +0xd0 */
    float peepDownPitch;                  /* +0xd4 */
    float peepPitchMoveAmp;               /* +0xd8 */
    float peepPitchMoveFric;              /* +0xdc */
    float peepPitchMoveMaxVel;            /* +0xe0 */
    float peepYawMoveAmp;                 /* +0xe4 */
    float peepYawMoveFric;                /* +0xe8 */
    float peepYawMoveMaxVel;              /* +0xec */
    float peepTargetDistMin;              /* +0xf0 */
    Float4A peepHeadRotMaxVel;            /* +0x100 */
    float peepTargetNearAngle;            /* +0x110 */
    float peepTargetNearDist;             /* +0x114 */
    float peepTargetNearMin;              /* +0x118 */
    float peepTargetNearOfs;              /* +0x11c */
    float peepTargetNearHeadRotMaxVel;    /* +0x120 */
    float projValidRange;                 /* +0x124 */
    float projCoeffMax;                   /* +0x128 */
    float projCoeffNeck[3];               /* +0x12c */
    float projCoeffNeckPow[3];            /* +0x138 */
    float projOfsNeckDistXZ;              /* +0x144 */
    float projCoeffHead;                  /* +0x148 */
    float projCoeffHeadPow;               /* +0x14c */
    float pivotNeckLengthRange[2];        /* +0x150 */
    float pivotHeadFollowRange[2];        /* +0x158 */
    float pivotHeadFollowBrakeAmp;        /* +0x160 */
    float pivotHeadFollowBrakeMin;        /* +0x164 */
    float pivotIntensity;                 /* +0x168 */
    float pivotSetInterp;                 /* +0x16c */
    float pivotMoveAmp;                   /* +0x170 */
    float pivotMoveFric;                  /* +0x174 */
    float headOfsCorePitch;               /* +0x178 */
    float headOfsFadePitch;               /* +0x17c */
    float blendRatioNeck;                 /* +0x180 */
    float blendRatioHead;                 /* +0x184 */
    float blendBaseRatioAmp;              /* +0x188 */
    float blendBaseRatioFric;             /* +0x18c */
    float avoidNeckMoveSpeed;             /* +0x190 */
    float avoidHeadRotSpeed;              /* +0x194 */
    int nsTargetInterpolation;            /* +0x198 */
    float nsTargetInterpolationSpeed;     /* +0x19c */
    float nsTargetInterpolationSpeedMove; /* +0x1a0 */
    float owYawLimit;                     /* +0x1a4 */
};

/* derived names: the class whose vtable is at 0x16ceea0
 * (config/vtables.derived.base.txt, stored by FUN_00b37ce0): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016ceea0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b37ce0, registered
     * "UpdateParticlePlateCollisionParam" (0x38 bytes): the four floats from
     * +0x24 one vector (1, 1, 1, 0) after the vptr (0xb37e06) */
    Object016ceea0(const Name &name)
        : Object016b9108(name), plateCycle(1.0f), scaleSpeed(1.0f), allowableDrop(1.0f),
          plateOffset(0.0f)
    {
    }

    virtual ~Object016ceea0() {}

  private:
    float plateCycle;    /* +0x24: registered */
    float scaleSpeed;    /* +0x28: registered */
    float allowableDrop; /* +0x2c: registered */
    float plateOffset;   /* +0x30: registered */
    u8 unknown34[0x4];
};

/* derived names: the class whose vtable is at 0x16ceed8
 * (config/vtables.derived.base.txt, stored by FUN_00b37e40): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016ceed8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b37e40, registered
     * "UpdateParticleIntervalCollisionParam" (0x38 bytes): zeros but the
     * influence's 1 (0xb37f5e to 0xb37f6e) */
    Object016ceed8(const Name &name)
        : Object016b9108(name), timeInterval(0.0f), obstacleRadius(0.0f), influence(1.0f),
          isPunchthroughHit(0)
    {
    }

    virtual ~Object016ceed8() {}

  private:
    float timeInterval;    /* +0x24: registered */
    float obstacleRadius;  /* +0x28: registered */
    float influence;       /* +0x2c: registered */
    int isPunchthroughHit; /* +0x30: registered */
    u8 unknown34[0x4];
};

struct Owner0139b7f0; /* leaf_0139b7f0.cpp */

/* derived names: the class whose vtable is at 0x16cffe8
 * (config/vtables.derived.base.txt, stored by FUN_00b45ce0), derived from
 * Object01343880 (its creator runs that class's constructor inlined: +0x28
 * and +0x30 zero before the vptr, 0xb45e05; slot 6 is FUN_01343880): its
 * slots 2 to 4 are the base's, slots 5 to 8 declared (not written). */
class Object016cffe8 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b45ce0, registered "ChildSelectionCycler"
     * (0x40 bytes, parent EntityExt): the base built from the name, the mode
     * 0 and the time -1 (one quadword, 0xb45e18) */
    Object016cffe8(const Name &name) : Object01343880(name), mode(0), time(-1.0f) {}

    virtual ~Object016cffe8() {}

    virtual void slot5(); /* derived name; FUN_000058a0, not traced */
    virtual void slot6(); /* derived name; FUN_01343880, not traced */
    virtual void slot7(); /* derived name; FUN_0139b7f0 (leaf_0139b7f0.cpp) */
    virtual void slot8(); /* derived name; FUN_0139ba00, not traced */

  private:
    int mode;   /* +0x34: registered */
    float time; /* +0x38: registered */
    int frame;  /* +0x3c: registered */
};

/* derived names: the class whose vtable is at 0x16d19b0
 * (config/vtables.derived.base.txt, stored by FUN_00cccbd0), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own
 * fields are not traced. */
class Object016d19b0 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00cccbd0, registered "ConstraintTargetExt"
     * (0x40 bytes, parent EntityExt): the base built from the name, then the
     * constraint's reference empty (0xccccfe) */
    Object016d19b0(const Name &name) : Object01343880(name) {}

    virtual ~Object016d19b0() {}

  private:
    u8 unknown34[0x4];
    Ref00503fb0<Object016b9108> Constraint; /* +0x38: registered */
};

/* derived names: the class whose vtable is at 0x16d2068
 * (config/vtables.derived.base.txt, stored by FUN_00cfced0): its slots 2 to
 * 4 are the base's, its destructor the root's body (FUN_01386090, folded).
 * 0x40 bytes (`mov edi, 0x40` in its creator FUN_00cfb1f0). The type
 * registration names +0x38 "convexRadius" (a float) and +0x3c "maxVerts"
 * (an int). Base016d2068 (tlg_game_base016cbbf8.h) is its second base, at
 * +0x28. The constructor, FUN_00cfced0, is in leaf_00cfced0.cpp. */
class Object016d2068 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    Object016d2068(const Name &name); /* FUN_00cfced0 */

    virtual ~Object016d2068() {}

  private:
    float convexRadius; /* +0x38: 0.01 */
    int maxVerts;       /* +0x3c: 0 */
};

/* derived names: the class whose vtable is at 0x16d2370
 * (config/vtables.derived.base.txt, stored by FUN_00d51fd0): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016d2370 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d51fd0, registered "SkinningSettings"
     * (0x70 bytes): the defaults from +0x30 in two vector stores and a
     * quadword (0xd52110 to 0xd5211c) */
    Object016d2370(const Name &name)
        : Object016b9108(name), recalculateNormals(1), viewDistanceScale(0.139f, 4.5f, 1.02f, 0.0f),
          vertexBlurTransparencyStrength(1.0f), vertexBlurMotionScale(1.0f),
          skinWindIntensity(0.2f), skinWindLimit(0.006f), skinWindRatio(1.0f), skinWindSpeed(0.5f),
          skinWindHardness(0.05f), skinWindTextureAnimationSpeed(1.0f), skinWindMaxFrameSkip(4),
          skinWindNumFrames(16)
    {
    }

    virtual ~Object016d2370() {}

  private:
    int recalculateNormals; /* +0x24: registered */
    u8 unknown28[0x8];
    Float4 viewDistanceScale;             /* +0x30: registered */
    float vertexBlurTransparencyStrength; /* +0x40: registered */
    float vertexBlurMotionScale;          /* +0x44: registered */
    float skinWindIntensity;              /* +0x48: registered */
    float skinWindLimit;                  /* +0x4c: registered */
    float skinWindRatio;                  /* +0x50: registered */
    float skinWindSpeed;                  /* +0x54: registered */
    float skinWindHardness;               /* +0x58: registered */
    float skinWindTextureAnimationSpeed;  /* +0x5c: registered */
    int skinWindMaxFrameSkip;             /* +0x60: registered */
    int skinWindNumFrames;                /* +0x64: registered */
    u8 unknown68[0x8];
};

/* derived names: the class whose vtable is at 0x16d2418
 * (config/vtables.derived.base.txt, stored by FUN_00d637b0): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016d2418 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d637b0, registered
     * "SphereOccluderParamElem" (0x50 bytes): the half height 0.6, the
     * radius 0.4, the two vectors (0, 0, 0, 1) one 32-byte store (0xd638e6) */
    Object016d2418(const Name &name)
        : Object016b9108(name), SphereOccluderHalfHeight(0.6f), SphereOccluderRadius(0.4f),
          SphereOccluderRotation(0.0f, 0.0f, 0.0f, 1.0f),
          SphereOccluderTranslation(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }

    virtual ~Object016d2418() {}

  private:
    float SphereOccluderHalfHeight; /* +0x24: registered */
    float SphereOccluderRadius;     /* +0x28: registered */
    u8 unknown2c[0x4];
    Float4 SphereOccluderRotation;    /* +0x30: registered */
    Float4 SphereOccluderTranslation; /* +0x40: registered */
};

/* derived name: the registered fields of "SwingParam" (regs FUN_00d7a090
 * 0xd7b66b, named as registered): a base with no virtual function and two
 * aligned vectors, so it lies at +0x30 of the class below; its constructor
 * runs before the class's vptr store (0xd7a04b, 0xd7a053 before 0xd7a05b)
 * and sets only the colour and the float after it */
struct Params016d26d8 /* derived name */
{
    Params016d26d8() : debugColor(0xffffffff), unknown34(1.0f) {}

    u32 debugColor;             /* +0x30 (kind 9) */
    float unknown34;            /* +0x34: 1 from the constructor; not traced */
    float hardnessRoot;         /* +0x38 */
    float hardnessTip;          /* +0x3c */
    float hardnessTwist;        /* +0x40 */
    float friction;             /* +0x44 */
    float gravityInfluence;     /* +0x48 */
    u8 unknown4c[0x4];          /* +0x4c */
    Float4A angleLimitMin;      /* +0x50 (kind 7) */
    Float4A angleLimitMax;      /* +0x60 (kind 7) */
    float angleLimitBounciness; /* +0x70 */
    float thresholdMin;         /* +0x74 */
    float thresholdMax;         /* +0x78 */
    float threshold;            /* +0x7c */
    float interpolationTime;    /* +0x80 */
};

/* derived names: the class whose vtable is at 0x16d26d8
 * (config/vtables.derived.base.txt, stored by FUN_00d79f30): its slots 2 to
 * 4 are the base's. "SwingParam" (0x90 bytes, parent 0x5949950, the root):
 * the root's constructor a call, then the second base's two fields, then
 * the vptr. */
class Object016d26d8 : public Object016b9108, public Params016d26d8 /* derived name */
{
  public:
    Object016d26d8(const Name &name) : Object016b9108(name) {}

    virtual ~Object016d26d8() {}
};

/* derived names: the class whose vtable is at 0x16d2f28
 * (config/vtables.derived.base.txt, stored by FUN_00e87bb0), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own
 * fields are not traced. */
class Object016d2f28 : public Object01343880 /* derived name */
{
  public:
    virtual ~Object016d2f28() {}
};

/* derived names: the class whose vtable is at 0x16d2f80
 * (config/vtables.derived.base.txt, stored by FUN_00e8d980): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016d2f80 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e8d980, registered "EmitterBound" (0x70
     * bytes): the position and the rotation (0, 0, 0, 1), the size ones, the
     * falloff 0.1, the sensor's ratio 0 and radius 0.5 (0xe8dab8 to
     * 0xe8dad2) */
    Object016d2f80(const Name &name)
        : Object016b9108(name), position(0.0f, 0.0f, 0.0f, 1.0f), rotation(0.0f, 0.0f, 0.0f, 1.0f),
          size(1.0f, 1.0f, 1.0f, 1.0f), falloff(0.1f), sensorRatio(0.0f), sensorRadius(0.5f)
    {
    }

    virtual ~Object016d2f80() {}

  private:
    u8 unknown24[0xc];
    Float4 position;    /* +0x30: registered */
    Float4 rotation;    /* +0x40: registered */
    Float4 size;        /* +0x50: registered */
    float falloff;      /* +0x60: registered */
    float sensorRatio;  /* +0x64: registered */
    float sensorRadius; /* +0x68: registered */
    u8 unknown6c[0x4];
};

/* derived names: the class whose vtable is at 0x16d2fb8
 * (config/vtables.derived.base.txt, stored by FUN_00e8dd60): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016d2fb8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e8dd60, registered "EmitterCollision"
     * (0x30 bytes): the flags 0, the restitution 0.5 and the percentage 1
     * (0xe8de88, 0xe8de8c) */
    Object016d2fb8(const Name &name)
        : Object016b9108(name), flags(0), restitution(0.5f), collidePercentage(1.0f)
    {
    }

    virtual ~Object016d2fb8() {}

  private:
    int flags;               /* +0x24: registered */
    float restitution;       /* +0x28: registered */
    float collidePercentage; /* +0x2c: registered */
};

/* derived names: the class whose vtable is at 0x16d3130
 * (config/vtables.derived.base.txt, stored by FUN_00e8e740): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016d3130 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e8e740, registered "EmitterSwing" (0x88
     * bytes): the eight vectors zero (0x60 bytes from +0x24: three 32-byte
     * stores, 0xe8e862 to 0xe8e86e) */
    Object016d3130(const Name &name) : Object016b9108(name) {}

    virtual ~Object016d3130() {}

  private:
    Float3 amplitude0;      /* +0x24: registered */
    Float3 amplitude1;      /* +0x30: registered */
    Float3 amplitudeRange0; /* +0x3c: registered */
    Float3 amplitudeRange1; /* +0x48: registered */
    Float3 cycle0;          /* +0x54: registered */
    Float3 cycle1;          /* +0x60: registered */
    Float3 cycleRange0;     /* +0x6c: registered */
    Float3 cycleRange1;     /* +0x78: registered */
    u8 unknown84[0x4];
};

/* derived names: the class whose vtable is at 0x16d3168
 * (config/vtables.derived.base.txt, stored by FUN_00e8ec20): its slots 2 to
 * 4 are the base's. Its own fields are not traced. */
class Object016d3168 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e8ec20, registered "EmitterTexAnim" (0x30
     * bytes): one keyframe, one orientation, 30 a second (0xe8ed48,
     * 0xe8ed4c) */
    Object016d3168(const Name &name)
        : Object016b9108(name), numKeyframes(1), numOrientations(1), animSpeed(30.0f)
    {
    }

    virtual ~Object016d3168() {}

  private:
    int numKeyframes;    /* +0x24: registered */
    int numOrientations; /* +0x28: registered */
    float animSpeed;     /* +0x2c: registered */
};

/* derived names: the class whose vtable is at 0x16cc228
 * (config/vtables.derived.base.txt, stored by FUN_008778c0): its slots 2 to
 * 4 are the base's. 0x38 bytes (`mov edi, 0x38` before operator new in its
 * creator). Its fields are not traced. */
class Object016cc228 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_008778c0: the base built from the name, then
     * nothing of its own */
    Object016cc228(const Name &name) : Object016b9108(name) {}

    virtual ~Object016cc228() {}

  private:
    u8 unknown24[0x14];
};

/* derived names: the class whose vtable is at 0x16cd698
 * (config/vtables.derived.base.txt, stored by FUN_009b3d80): its slots 2 to
 * 4 are the base's. 0x28 bytes (`mov edi, 0x28` before operator new in its
 * creator). Its fields are not traced. */
class Object016cd698 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009b3d80: the base built from the name, then
     * nothing of its own */
    Object016cd698(const Name &name) : Object016b9108(name) {}

    virtual ~Object016cd698() {}

    /* slot 5 holds FUN_01384810 (Object016b1928's, a folded body), slot 6
     * FUN_01383ec0 (Object016cd6e0's); FUN_00f51cb0 calls slot 5 */
    virtual Object01382e60 slot5(Object016b85e0 *node, void *second); /* derived name */
    virtual Object01382e60 slot6(Object016b85e0 *node, void *second); /* derived name */

  private:
    u8 unknown24[0x4];
};

/* derived names: the class whose vtable is at 0x16cdc38
 * (config/vtables.derived.base.txt, stored by FUN_009b59a0): its slots 2 to
 * 4 are the base's. 0x28 bytes (`mov edi, 0x28` before operator new in its
 * creator). Its fields are not traced. */
class Object016cdc38 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_009b59a0: the base built from the name, then
     * nothing of its own */
    Object016cdc38(const Name &name) : Object016b9108(name) {}

    virtual ~Object016cdc38() {}

  private:
    u8 unknown24[0x4];
};

#endif
