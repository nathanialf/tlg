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

/* derived name: how deep a floating body stands in the water, worked out
 * before each step (FUN_00a092d0: the 32 bytes cleared at 0xa0bb36, written
 * from 0xa0bef4 to 0xa0bf37) */
struct FloatState016b6d10 {
    FloatState016b6d10() : valid(0) {}

    int valid;     /* +0x0: 1 once the rest is written */
    float size;    /* +0x4: the component's "size" */
    float depth;   /* +0x8: the depth less the radius */
    float line;    /* +0xc: "waterLineYOffset" the other way */
    float reach;   /* +0x10: half the size less that offset */
    float ratio;   /* +0x14: the part under water, 0 to 1 */
    int unknown18; /* +0x18 */
    int unknown1c; /* +0x1c */
};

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
          unknown1e0(0), saved(0), state()
    {
        flags &= ~2u;
        radius = 0.51f;
    }

    virtual ~Object016b6d10(); /* 0xb7cab0, leaf_00b7cab0.cpp */

    /* the axis "stabilizeTwistAxis" names: 0 x, 1 y, any other z. In line in
     * FUN_00a092d0 (0xa0bc06 to 0xa0bc42), the axis one vector of four
     * integers there: its four lanes were stored together before the link
     * took the function in, so it is the class's own, not that file's */
    Float4A twistAxis() const; /* derived name */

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
    /* +0x1e4: not registered: 1 with the body's own gravity factor and angular
     * damping kept in the two after it (0xa0be65 to 0xa0be87) */
    int saved;                 /* derived name */
    float savedGravityFactor;  /* +0x1e8 */
    float savedAngularDamping; /* +0x1ec */
    FloatState016b6d10 state;  /* +0x1f0 */
    /* +0x210: the node's RigidBodyExt (0xa0bb1f), released by the destructor */
    Ref00503fb0<Object016b9108> held210;
    u8 unknown218[0x8];
};

#endif
