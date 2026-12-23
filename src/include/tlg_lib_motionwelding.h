#pragma once

#include "tlg_lib_unknown.h"

/* The sweep of one shape against another as the character's collision
 * filling reads it (FUN_0014a510 fills it; the callers at 0x6a8fd and
 * 0x14ac87). derived names. */
struct LinearCast000a8aa0 /* derived name */
{
    /* The first body's transform, its four rows copied (0x6ab55 to
     * 0x6ab8d). derived name. */
    hkTransform transformA;
    const Vec4 *verticesA; /* derived name */
    int numVerticesA;      /* derived name */
    const void *shapeA;    /* derived name */
    Vec4 normal;           /* derived name */
    Vec4 path;             /* derived name */
    Vec4 approachScale;    /* derived name */
    Vec4 maxFraction;      /* derived name */
    Vec4 startDistance;    /* derived name */
    Vec4 tolerance;        /* derived name */
    Vec4 minApproach;      /* derived name */
    hkTransform transform; /* derived name */
    const Vec4 *verticesB; /* derived name */
    int numVerticesB;      /* derived name */
    const void *shapeB;    /* derived name */
    Vec4 fractionOffset;   /* derived name */
};

int FUN_000a8aa0(const LinearCast000a8aa0 &cast, const SimplexCache000a8aa0 &cacheIn,
                 Vec4 &direction);

/* What the welding modifiers' slots receive first, as far as the motion
 * welding reads it (0x6a5ac, 0x6a87d): the world's materials and a pointer
 * it passes on. derived names. */
struct ThreadContext0006a4c0 /* derived name */
{
    u8 unknown0[0x20];
    const hknpMaterial *materials; /* derived name */
    u8 unknown28[0x1f0];
    void *pointer218;
};

/* The welding of a moving body's contacts (derived name, from its timer
 * "TtMotionWelding"), a neighbour of hknpTriangleWeldingModifier with the
 * same parameters. */
class hknpMotionWeldingModifier /* derived name */
{
  public:
    /* Timed: the first body is cast along the bodies' relative motion;
     * each manifold the cast meets takes the direction the cast ends on as
     * its normal, its points moved by the difference and its distances
     * measured along it. The third argument is not read. derived name. */
    void FUN_0006a4c0(const ThreadContext0006a4c0 *threadContext,
                      const ModifierSharedData *sharedData, const void *argument3,
                      const hknpCdBodyForCollide &cdBodyA, const hknpCdBodyForCollide &cdBodyB,
                      hknpManifold *manifolds, int numManifolds);
};
