/* src/include/tlg_game_object016ce0b0.h: the class whose vtable is at
 * 0x16ce0b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CE0B0_H
#define TLG_GAME_OBJECT016CE0B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

class Object016b85e0;
class RigidBodyExt;

/* derived name: the class whose vtable is at 0x16ce0b0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00a04b00,
 * leaf_00a04b00.cpp, and its destructor FUN_01388880), derived from
 * Object016b9108: its five slots are the two destructors and the base's
 * three. The executable registers it as "PhysicsExtraAttr" (0x1d2d7b: 0xe0
 * bytes, FUN_00a04b00 its factory) with the fields named below; the three
 * vectors from +0x40 are copied from the points' constants
 * (float4_points.cpp): three 16-byte stores, where values given in place
 * merge two of them into one 32-byte store. The destructor is implicit: the complete one,
 * FUN_01388870, is a jump to the base-object one, FUN_01388880 (the
 * references and the array of Names last to first, then the root's
 * destructor in line), and the deleting one, FUN_01388bb0, calls it: its
 * cost is over the inline limit of 325 (the inline hint). The class has no
 * key function, so the creator's unit emits the vtable with them. */
class Object016ce0b0 : public Object016b9108 /* derived name */
{
  public:
    Object016ce0b0(const Name &name)
        : Object016b9108(name), acceptImpulse(0), overrideMass(-1.0f), impulseScale(1.0f),
          gravityImpulseScale(1.0f), velocityThreshold(-1.0f), impulseScaleForVelocity(FLOAT4_ONE),
          gravityImpulseMin(FLOAT4_POINT_MIN), gravityImpulseMax(FLOAT4_POINT_MAX),
          specificImpulseTarget(0), generalImpulseTarget(0), carryFeatureFlags(0),
          constraintType(0), carryAttribute(0), condorFrictionCarryImpulseScale(1.0f),
          useTargetParam(0), isTerrainDifferenceAcceptActively(0), enableCompundShapeOfCaptured(1),
          unknownb8(-1.0f)
    {
    }

    /* the body, by a reference of its own (FUN_0079f570 makes one to test and one to read, 0x79f677
     * and 0x79f748) */
    Ref00503fb0<RigidBodyExt> rigidBody() const /* derived name */
    {
        return unknownc8;
    }

  private:
    int acceptImpulse;         /* +0x24 */
    float overrideMass;        /* +0x28 */
    float impulseScale;        /* +0x2c */
    float gravityImpulseScale; /* +0x30 */
    float velocityThreshold;   /* +0x34 */
    u8 unknown38[0x8];
    Float4 impulseScaleForVelocity;                /* +0x40 */
    Float4 gravityImpulseMin;                      /* +0x50 */
    Float4 gravityImpulseMax;                      /* +0x60 */
    Array01343a80<Name> specificImpulseParamNames; /* +0x70 */
    int specificImpulseTarget;                     /* +0x88 */
    int generalImpulseTarget;                      /* +0x8c */
    int carryFeatureFlags;                         /* +0x90 */
    int constraintType;                            /* +0x94 */
    int carryAttribute;                            /* +0x98 */
    float condorFrictionCarryImpulseScale;         /* +0x9c */
    int useTargetParam;                            /* +0xa0 */
    int isTerrainDifferenceAcceptActively;         /* +0xa4 */
    int enableCompundShapeOfCaptured;              /* +0xa8: the registration's spelling */
    Ref00503fb0<Object016b9108> physicsShape;      /* +0xb0: registered "PhysicsShape" */
    float unknownb8;                               /* +0xb8: -1 from the constructor */
    Ref00503fb0<Object016b9108> unknownc0;         /* +0xc0 */
    Ref00503fb0<RigidBodyExt> unknownc8;           /* +0xc8: registered "RigidBodyExt" */
    Ref00503fb0<Object016b9108> unknownd0;         /* +0xd0 */
    u8 unknownd8[0x8];
};

/* derived name: the first one held by the node's active component named `name`
 * (leaf_0075eae0.cpp) */
Object016ce0b0 *FUN_0075e950(Object016b85e0 *node, const Name &name);

#endif
