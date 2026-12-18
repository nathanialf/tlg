/* src/include/tlg_game_object0137bcf0.h: a particle generator's record of
 * parameters, without a vtable (names derived but the registered ones). */
#ifndef TLG_GAME_OBJECT0137BCF0_H
#define TLG_GAME_OBJECT0137BCF0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names but the registered ones: the record of a particle
 * generator's parameters, without a vtable, 0xb8 bytes: "ParticleGenerate
 * ObjectInformation" (regs.txt: FUN_00b389c0 0xb3d0ca, 0x118 bytes) registers
 * its fields from +0x70 to +0x110, the record's +0x10 to +0xb0 (the class at
 * 0x16b5860 holds it at +0x60, FUN_00b386f0); the instance at 0x16cc5b8
 * (Object013752a0) holds it at +0xa0. Both constructors store the same
 * defaults in the same order, the record's ripple floats included (+0x90 to
 * +0xac: 0xb388f0.. in FUN_00b386f0, 0x9235e3.. in FUN_009232e0), so the
 * record ends after them at +0xb8. Its destructor's members are destroyed
 * from the last to the first, each a counted reference dropped with its
 * pointer cleared first (0x137bcf0 runs where a member, a local or an
 * array's element is destroyed: +0x60 of the class at 0x16b5860, 0x137bac0).
 * The referenced objects' classes are not traced. */
struct Object0137bcf0 /* derived name */
{
    Object0137bcf0()
        : unknown0(0), unknown4(0), scale8(1.0f), unknownc(1), unknown10(1.0f), unknown14(0.0f),
          rateRange18(1.0f), unknown1c(-1.0f), emitFadeout(1.0f), emitFadeCoff(1.0f),
          wholeScale(1.0f), unknown2c(0), unknown30(1.0f), unknown34(0.0f), decayApply(0.0f),
          unknown3c(0.0f), interpolateLengthCoeff(1.0f), unknown44(0.0f), count48(2), lineAxis(2),
          lineAttractiveCoff(1.0f), lineAttractiveAdd(0.0f), lineAlignPath(1), lineEqualSpace(0),
          unknown60(1), unknown64(0), unknown68(0), unknown6c(0), childIntervalValue(0.0f),
          childLifeThreshold(0.0f), LL(0), rippleAttenRadius(180.0f), rippleAttenRadiusMin(0.001f),
          rippleAttenMultiplier(2.0f), rippleSpotPhi(60.0f), rippleSpotPhiFalloff(0.66f),
          rippleProjMinZ(-0.5f), rippleProjMaxZ(0.5f), rippleOffestY(0.01f), waitTime(0.0f)
    {
    }

    ~Object0137bcf0();

    int unknown0; /* +0x0: returned by FUN_0137b9f0 (+0xa0 of Object013752a0) */
    int unknown4; /* +0x4: returned by FUN_0137b9e0 */
    /* +0x8 to +0x6c: what FUN_01375860 reads and sets (+0xa8 to +0x10c of
     * Object013752a0) */
    float scale8;       /* +0x8: derived name; drawn from the range at +0x10 */
    int unknownc;       /* +0xc: read by FUN_01376350; +0x48 kept in 1..32 */
    float unknown10;    /* +0x10: the range's centre; registered "rate" */
    float unknown14;    /* +0x14: its half extent; registered "rateRange" */
    float rateRange18;  /* +0x18: registered "rateRange" a second time; derived name */
    float unknown1c;    /* +0x1c: registered "waitTime" (a second time at +0xb0) */
    float emitFadeout;  /* +0x20: "emitFadeout" */
    float emitFadeCoff; /* +0x24: "emitFadeCoff" */
    float wholeScale;   /* +0x28: "wholeScale" */
    int unknown2c; /* +0x2c: FUN_01376230 sets bit 2 of +0x404 when set (+0xcc of Object013752a0); registered "alignPath" */
    float unknown30; /* +0x30: registered "life" */
    float unknown34; /* +0x34 */
    /* +0x38: "decayApply": a float, stored with its neighbours as one
     * <4 x float> (0xb388b6, 0x92356b); FUN_01376390 hands it to the
     * buffers' +0x58 (+0xd8 of Object013752a0), a copy the 3.7.1
     * instcombine makes an integer load and store
     * (InstCombineLoadStoreAlloca.cpp:458; `mov eax, [r13+0xd8]` 0x13765f4) */
    float decayApply;
    float unknown3c;              /* +0x3c: registered "interpolateDensity" */
    float interpolateLengthCoeff; /* +0x40: "interpolateLengthCoeff" */
    float unknown44;              /* +0x44: registered "interpolateGenerateMaxNum" */
    int count48;                  /* +0x48: derived name; registered "lineLength" */
    int lineAxis;                 /* +0x4c: "lineAxis" */
    float lineAttractiveCoff;     /* +0x50: "lineAttractiveCoff" */
    float lineAttractiveAdd;      /* +0x54: "lineAttractiveAdd" */
    int lineAlignPath;            /* +0x58: "lineAlignPath" */
    int lineEqualSpace;           /* +0x5c: "lineEqualSpace" */
    int unknown60;                /* +0x60: registered "childDir" */
    int unknown64;                /* +0x64: registered "childCondition_Col" */
    int unknown68;                /* +0x68: registered "childCondition_Interval" */
    int unknown6c;                /* +0x6c: registered "childCondition_Life" */
    float childIntervalValue;     /* +0x70: "childIntervalValue"; type not read */
    float childLifeThreshold;     /* +0x74: "childLifeThreshold"; type not read */
    int LL;                       /* +0x78: "LL"; type not read */
    u8 pad7c[0x4];
    /* +0x80, +0x88: both registered "TricoParticleParameterSet" */
    Ref00503fb0<Object016b9108> unknown80; /* +0x80 */
    Ref00503fb0<Object016b9108> unknown88; /* +0x88 */
    /* +0x90 to +0xb0: the instance's seven floats from +0x130 that
     * FUN_01376390 hands to the view, +0x13c its field of view in degrees
     * (one added, then halved into radians for tanf), and the wait that
     * FUN_01375860 copies to the instance's +0x400 */
    float rippleAttenRadius;     /* +0x90: "rippleAttenRadius" */
    float rippleAttenRadiusMin;  /* +0x94: "rippleAttenRadiusMin" */
    float rippleAttenMultiplier; /* +0x98: "rippleAttenMultiplier" */
    float rippleSpotPhi;         /* +0x9c: "rippleSpotPhi" */
    float rippleSpotPhiFalloff;  /* +0xa0: "rippleSpotPhiFalloff" */
    float rippleProjMinZ;        /* +0xa4: "rippleProjMinZ" */
    float rippleProjMaxZ;        /* +0xa8: "rippleProjMaxZ" */
    float rippleOffestY;         /* +0xac: "rippleOffestY" */
    float waitTime;              /* +0xb0: "waitTime" */
    u8 padb4[0x4];
};

#endif
