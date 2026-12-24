#pragma once

#include "tlg_lib_welding.h"

/* The sweep's radius and tolerance as the neighbour welding hands them on
 * (0x6a375 to 0x6a382). derived names. */
struct WeldingInfo0014a990 /* derived name */
{
    float convexRadius;
    float tolerance;
};

/* The records of a set of manifolds sorted and each manifold welded with its
 * neighbours (0x14a990; the caller at 0x6a3d2); the cast is null where none
 * is to be made. derived names. */
void FUN_0014a990(hknpManifold *manifolds, SortRecord0014a340 *records, int manifoldStride,
                  int numManifolds, const hknpCdBodyForCollide &cdBodyA,
                  const hknpCdBodyForCollide &cdBodyB, hknpShapeSlot22Output &leaf,
                  void *triangleShape, const WeldingInfo0014a990 &info, LinearCast000a8aa0 *cast);

/* The welding of a body's contacts with the triangles beside them (derived
 * name, from its timer "TtNeighborWelding"), between the triangle and the
 * motion welding, with their parameters. */
class hknpNeighborWeldingModifier /* derived name */
{
  public:
    /* Timed: a record made for each manifold, its normal the triangle's
     * where the contact is on an edge or a corner the cache marks, then the
     * records welded (0x14a990), with a cast of the first body where the
     * third argument's bit 8 asks for one. derived name. */
    void FUN_00069e30(const hknpWorldContextPool::Context *threadContext,
                      const ModifierSharedData *sharedData, const u32 *flags,
                      const hknpCdBodyForCollide &cdBodyA, const hknpCdBodyForCollide &cdBodyB,
                      hknpManifold *manifolds, int numManifolds);
};
