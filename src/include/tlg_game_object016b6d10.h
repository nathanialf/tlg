/* src/include/tlg_game_object016b6d10.h: the class whose vtable is at 0x016b6d10,
 * registered as "FloatBodyExt" (its type's record at 0x5835a20). */
#ifndef TLG_GAME_OBJECT016B6D10_H
#define TLG_GAME_OBJECT016B6D10_H

#include "tlg_types.h"
#include "tlg_game_axes_data.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aef90.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x016b6d10
 * (config/vtables.derived.base.txt), registered as "FloatBodyExt" (regs: 0x220,
 * bytes, its fields' names and kinds), derived from Object016aef90 ("WaterSampler"):
 * the base's constructor 0x846c90 is called out of line, then the constructor is inlined in its creator
 * FUN_00b78e50 (the constant stores after the call to 0x846c90, each field at
 * its registered type); a "_DF" field follows each value. */
class Object016b6d10 : public Object016aef90 /* derived name */
{
  public:
    Object016b6d10(const Name &name)
        : Object016aef90(name), floatBodyFlag(0), size(1.0f), terminalVelocityY(1.0f),
          terminalTimeY(3.0f), terminalTimeXZ(3.0f), waterLineYOffset(0.0f),
          wetAngularDampingFactor(1.0f), xzVelocityDragThreshold(0.0f), submergeRatio(0.0f),
          wetAngularDamping(1.0f), wetGravityFactor(1.0f), stabilizeMode(0),
          stabilizeAxisLocal(FLOAT4_Y), stabilizeAxisLocalNormalized(FLOAT4_Y),
          stabilizeTwistAxis(2), stabilizeAxisOffsetRange{0.0f, 0.0f},
          stabilizeAngleRange{0.0f, 0.0f}, stabilizeForceRange{0.02f, 0.2f}, alignMode(0),
          alignAxisLocal(FLOAT4_Y), unknown1a0(FLOAT4_Y), alignAngleRange{0.0f, 0.0f},
          alignForceRange{0.02f, 0.2f}, waveFactor(0.0f), waveRippleEffectFactor(1.0f),
          particleThreshold{0.0f, 1.0f, 2.0f}, particle0(), particle1(), surfaceForceFactorXZ(0.0f),
          unknown1e0(0), unknown1e4(0), unknown1f0(0)
    {
        flags &= ~2u;
        radius = 0.51f;
    }

    virtual ~Object016b6d10(); /* 0xb7cab0, leaf_00b7cab0.cpp */

  private:
    int floatBodyFlag;                   /* +0x120 */
    float size;                          /* +0x124 */
    float terminalVelocityY;             /* +0x128 */
    float terminalTimeY;                 /* +0x12c */
    float terminalTimeXZ;                /* +0x130 */
    float waterLineYOffset;              /* +0x134 */
    float wetAngularDampingFactor;       /* +0x138 */
    float xzVelocityDragThreshold;       /* +0x13c */
    float submergeRatio;                 /* +0x140 */
    float wetAngularDamping;             /* +0x144 */
    float wetGravityFactor;              /* +0x148 */
    int stabilizeMode;                   /* +0x14c */
    Float4 stabilizeAxisLocal;           /* +0x150 */
    Float4 stabilizeAxisLocalNormalized; /* +0x160 */
    int stabilizeTwistAxis;              /* +0x170 */
    float stabilizeAxisOffsetRange[2];   /* +0x174 */
    float stabilizeAngleRange[2];        /* +0x17c */
    float stabilizeForceRange[2];        /* +0x184 */
    int alignMode;                       /* +0x18c */
    Float4 alignAxisLocal;               /* +0x190 */
    Float4 unknown1a0;            /* +0x1a0: not registered; (0, 1, 0, 0) from the constructor */
    float alignAngleRange[2];     /* +0x1b0 */
    float alignForceRange[2];     /* +0x1b8 */
    float waveFactor;             /* +0x1c0 */
    float waveRippleEffectFactor; /* +0x1c4 */
    float particleThreshold[3];   /* +0x1c8 */
    Name particle0;               /* +0x1d4 */
    Name particle1;               /* +0x1d8 */
    float surfaceForceFactorXZ;   /* +0x1dc */
    int unknown1e0;               /* +0x1e0: not registered */
    int unknown1e4;               /* +0x1e4: not registered */
    u8 unknown1e8[0x8];
    int unknown1f0; /* +0x1f0: not registered */
    u8 unknown1f4[0x1c];
    /* +0x210: a counted reference, released by the destructor */
    Ref00503fb0<Object016b9108> held210;
    u8 unknown218[0x8];
};

#endif
