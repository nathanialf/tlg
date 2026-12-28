/* src/include/tlg_game_ragdollparameters0135b640.h: the parameters of a
 * ragdoll's nodes collected from their objects (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RAGDOLLPARAMETERS0135B640_H
#define TLG_GAME_RAGDOLLPARAMETERS0135B640_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ab968.h"
#include "tlg_game_object016ab9d8.h"
#include "tlg_game_object016aba10.h"
#include "tlg_game_object016d2178.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: a 0x80-byte element of the arrays FUN_005a0730 and
 * FUN_005a10c0 fill (the file names "Ragdoll_ImmediateInvalidation"):
 * nine words at +0x0 copied as one block (the copy's 32-byte move and
 * the word at +0x20), then two four-lane values at +0x30 and +0x40, three
 * floats at +0x50 copied as one block, and two four-lane values at +0x60
 * and +0x70 that start as this file's own VECTOR_W (its copy at 0x57fca40,
 * read as two 64-bit words and stored lane by lane). The fields' names are
 * those of Object016ab9a0's registered fields, which FUN_0135b640 copies
 * into them. */
struct Element0135b560 { /* derived name */

    Element0135b560()
        : unknown0(0), unknown4(0.0f), targetFilter(0), nonContactGroup(0), mass(1.0f),
          linearDamping(1.0f), angularDamping(0.99f), maxLinearVelocity(200.0f),
          maxAngularVelocity(100.0f), inverseInertia(-1.0f, -1.0f, -1.0f, FLOAT_ONE),
          inverseInertiaRatio(FLOAT4_ONE), restitution(0.2f), friction(0.3f), gravityFactor(1.0f),
          shapeTranslation(lanes(VECTOR_W)), shapeRotation(lanes(VECTOR_W))
    {
    }

    /* +0x0: a value in the low three bits, flags above them (FUN_005a43c0
     * takes the one from one element and joins the others, 0x5a4402 and
     * 0x5a4427) */
    u32 unknown0;
    float unknown4;
    int targetFilter;            /* +0x8 */
    int nonContactGroup;         /* +0xc */
    float mass;                  /* +0x10 */
    float linearDamping;         /* +0x14 */
    float angularDamping;        /* +0x18 */
    float maxLinearVelocity;     /* +0x1c */
    float maxAngularVelocity;    /* +0x20 */
    Float4A inverseInertia;      /* +0x30 */
    Float4A inverseInertiaRatio; /* +0x40 */
    float restitution;           /* +0x50 */
    float friction;              /* +0x54 */
    float gravityFactor;         /* +0x58 */
    Float4A shapeTranslation;    /* +0x60 */
    Float4A shapeRotation;       /* +0x70 */
};

/* the array's addUnique for the constraints' references is compiled once
 * (leaf_005a42c0.cpp; called at 0x5a396d and 0x135c0e5) */
extern template void
Array05943280<Ref00503fb0<Object016ab9d8>>::addUnique(const Ref00503fb0<Object016ab9d8> &);

/* derived names: the parameters FUN_0135b640 collects for a ragdoll: for
 * each of its nodes a motor and a rigid body (with the flags of the fields
 * that were given), the constraints and the joints to blend, each kind with
 * the count of the objects taken */
struct RagdollParameters0135b640 { /* derived name */
    Object016d2178 *ragdoll;       /* +0x0 */
    u8 unknown8[0x14];
    unsigned motorCount;                                     /* +0x1c */
    Array01343a80<Motor016ab968> motors;                     /* +0x20 */
    unsigned constraintCount;                                /* +0x38 */
    Array01343a80<Ref00503fb0<Object016ab9d8>> constraints;  /* +0x40 */
    unsigned bodyCount;                                      /* +0x58 */
    Array01343a80<int> bodyFlags;                            /* +0x60 */
    Array01343a80<Element0135b560> bodies;                   /* +0x78 */
    Array01343a80<Ref00503fb0<Object016aba10>> adjustBlends; /* +0x90 */
    unsigned adjustBlendCount;                               /* +0xa8 */
};

#endif
