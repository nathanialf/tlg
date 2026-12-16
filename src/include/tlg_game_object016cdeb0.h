/* src/include/tlg_game_object016cdeb0.h: the class whose vtable is at 0x016cdeb0,
 * registered as "GazeParam" (its type's record at 0x5822330). */
#ifndef TLG_GAME_OBJECT016CDEB0_H
#define TLG_GAME_OBJECT016CDEB0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016cdf58.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of "GazeCommonParam" (FUN_00995b40 leaves it for
 * the root's constructor) */
extern Type00503fb0 *D_5822328;

/* derived names: the class whose vtable is at 0x016cdeb0
 * (config/vtables.derived.base.txt), registered as "GazeParam" (regs: 0x128,
 * bytes, its fields' names and kinds), derived from Object016b9108: its
 * slots 2 to 4 are the base's. The constructor is inlined in its creator
 * FUN_00995da0 (the constant stores after the call to 0xcb6310, each field at
 * its registered type; a "_DF" field follows each value), then the five
 * references to new "GazeCommonParam" objects (Object016cdf58) and the one
 * to a new "JointLimitParam" (Value00995b40), each made under the empty
 * name (FUN_00cbc5a0, mode 0), in the order of 0x9960e9..0x9964ff. */
class Object016cdeb0 : public Object016b9108 /* derived name */
{
  public:
    Object016cdeb0(const Name &name)
        : Object016b9108(name), ungazeSpeedAtInvisible(1.0f), ungazeSpeedAtInvisible_DF(0),
          gazeSpeedAtVisible(1.0f), gazeSpeedAtVisible_DF(0), waitTimeAtInvisible(2.0f),
          waitTimeAtInvisible_DF(0), paGazeSpeed(8.0f), paGazeSpeed_DF(0), paGazeEyeSpeed(1e+01f),
          paGazeEyeSpeed_DF(0), paramInterpTime(0.5f), paramInterpTime_DF(0), eyeLimit_DF(0),
          rootParam_DF(0), spineRootParam_DF(0), spineParam_DF(0), neckParam_DF(0), headParam_DF(0),
          rootWeight(0.05f), rootWeight_DF(0), spineWeight(0.0f), spineWeight_DF(0),
          spine1Weight(0.05f), spine1Weight_DF(0), spine2Weight(0.05f), spine2Weight_DF(0),
          spine3Weight(0.08f), spine3Weight_DF(0), shoulderRtWeight(0.1f), shoulderRtWeight_DF(0),
          shoulderLfWeight(0.1f), shoulderLfWeight_DF(0), neckWeight(0.5f), neckWeight_DF(0),
          headWeight(1.0f), headWeight_DF(0), upperCutAngle(3e+01f), upperCutAngle_DF(0),
          lowerCutAngle(3e+01f), lowerCutAngle_DF(0), poleCorrectionStart(0.8f),
          poleCorrectionStart_DF(0), gazeAxisInterpSpeed(2e+01f), gazeAxisInterpSpeed_DF(0),
          defaultName(), enableNewSpeedFeature(0)
    {
        rootParam.set(static_cast<Object016cdf58 *>(FUN_00cbc5a0(D_5945a38, D_5822328, Name(), 0)));
        spineRootParam.set(
            static_cast<Object016cdf58 *>(FUN_00cbc5a0(D_5945a38, D_5822328, Name(), 0)));
        spineParam.set(
            static_cast<Object016cdf58 *>(FUN_00cbc5a0(D_5945a38, D_5822328, Name(), 0)));
        neckParam.set(static_cast<Object016cdf58 *>(FUN_00cbc5a0(D_5945a38, D_5822328, Name(), 0)));
        headParam.set(static_cast<Object016cdf58 *>(FUN_00cbc5a0(D_5945a38, D_5822328, Name(), 0)));
        eyeLimit.set(static_cast<Value00995b40 *>(FUN_00cbc5a0(D_5945a38, D_5822318, Name(), 0)));
    }

    virtual ~Object016cdeb0(); /* 0x13835a0, leaf_01383590.cpp */

  private:
    float ungazeSpeedAtInvisible;  /* +0x24 */
    int ungazeSpeedAtInvisible_DF; /* +0x28 */
    float gazeSpeedAtVisible;      /* +0x2c */
    int gazeSpeedAtVisible_DF;     /* +0x30 */
    float waitTimeAtInvisible;     /* +0x34 */
    int waitTimeAtInvisible_DF;    /* +0x38 */
    float paGazeSpeed;             /* +0x3c */
    int paGazeSpeed_DF;            /* +0x40 */
    float paGazeEyeSpeed;          /* +0x44 */
    int paGazeEyeSpeed_DF;         /* +0x48 */
    float paramInterpTime;         /* +0x4c */
    int paramInterpTime_DF;        /* +0x50 */
    u8 unknown54[0x4];
    /* +0x58: the record "JointLimitParam" (kind 12), its flag "eyeLimit_DF"
     * after it; set by the constructor, released by the destructor */
    Ref00503fb0<Object016b9108> eyeLimit; /* derived name */
    int eyeLimit_DF;                      /* +0x60 */
    u8 unknown64[0x4];
    /* +0x68: the record "GazeCommonParam" (kind 12), "rootParam_DF" after it */
    AtomicRef0045c470<Object016b9108> rootParam; /* derived name */
    int rootParam_DF;                            /* +0x70 */
    u8 unknown74[0x4];
    /* +0x78: the record "GazeCommonParam" (kind 12), "spineRootParam_DF" after it */
    AtomicRef0045c470<Object016b9108> spineRootParam; /* derived name */
    int spineRootParam_DF;                            /* +0x80 */
    u8 unknown84[0x4];
    /* +0x88: the record "GazeCommonParam" (kind 12), "spineParam_DF" after it */
    AtomicRef0045c470<Object016b9108> spineParam; /* derived name */
    int spineParam_DF;                            /* +0x90 */
    u8 unknown94[0x4];
    /* +0x98: the record "GazeCommonParam" (kind 12), "neckParam_DF" after it */
    AtomicRef0045c470<Object016b9108> neckParam; /* derived name */
    int neckParam_DF;                            /* +0xa0 */
    u8 unknowna4[0x4];
    /* +0xa8: the record "GazeCommonParam" (kind 12), "headParam_DF" after it */
    AtomicRef0045c470<Object016b9108> headParam; /* derived name */
    int headParam_DF;                            /* +0xb0 */
    float rootWeight;                            /* +0xb4 */
    int rootWeight_DF;                           /* +0xb8 */
    float spineWeight;                           /* +0xbc */
    int spineWeight_DF;                          /* +0xc0 */
    float spine1Weight;                          /* +0xc4 */
    int spine1Weight_DF;                         /* +0xc8 */
    float spine2Weight;                          /* +0xcc */
    int spine2Weight_DF;                         /* +0xd0 */
    float spine3Weight;                          /* +0xd4 */
    int spine3Weight_DF;                         /* +0xd8 */
    float shoulderRtWeight;                      /* +0xdc */
    int shoulderRtWeight_DF;                     /* +0xe0 */
    float shoulderLfWeight;                      /* +0xe4 */
    int shoulderLfWeight_DF;                     /* +0xe8 */
    float neckWeight;                            /* +0xec */
    int neckWeight_DF;                           /* +0xf0 */
    float headWeight;                            /* +0xf4 */
    int headWeight_DF;                           /* +0xf8 */
    float upperCutAngle;                         /* +0xfc */
    int upperCutAngle_DF;                        /* +0x100 */
    float lowerCutAngle;                         /* +0x104 */
    int lowerCutAngle_DF;                        /* +0x108 */
    float poleCorrectionStart;                   /* +0x10c */
    int poleCorrectionStart_DF;                  /* +0x110 */
    float gazeAxisInterpSpeed;                   /* +0x114 */
    int gazeAxisInterpSpeed_DF;                  /* +0x118 */
    Name defaultName;                            /* +0x24: registered as "default", a C++ keyword */
    int enableNewSpeedFeature;                   /* +0x120 */
    u8 unknown124[0x4];
};

#endif
