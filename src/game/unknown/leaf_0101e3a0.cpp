/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the point moved onto the plane through the origin given
 * with the normal given (normalized first), unless every component of the
 * normal is under 1e-10. Called four times by FUN_01017500; the same body
 * stands in eight other units (FUN_01047520, FUN_010c37e0, FUN_010d4ab0,
 * FUN_0113e1a0, FUN_0128e5a0, FUN_01299ff0, FUN_012cf650, FUN_012e0920 and
 * three more), each its own unit's copy. */
// NONMATCHING: 23/48, 223 bytes for 230 (4 compiles). The base keeps two sums: the point's dot
// negated lane by lane (`vxorps` of px * nx, then `- py * ny - pz * nz`) and the origin's dot,
// added last; it loads px before the normal's square root and stores the three coordinates after
// all three are computed. Written `-(p . n) + n . o` Reassociate makes one tree, the origin's sum
// first; `-(px * nx) - ...` lets it factor the normal out (`nx * (ox - px)`). The base's IR chain
// is the matched FUN_0114d2b0's (`(-a - b - c) + o1 + o2 + o3`, split by the machine combiner):
// Reassociate ranked the origin's products above the point's, so the origin was LOADS at the unit
// (taken by reference) and the link's ArgumentPromotion made it floats (cookbook 17023). With float
// parameters the origin's products tie the point's at best; the function waits for its caller,
// FUN_01017500 (0x3aed bytes), in the same unit with the origin passed by reference.
// Round 1666E, 1 compile: the new point built whole and assigned (leaf_011b0490.cpp's equal form):
// the three stores now follow the three sums as in the base (22/48, 223 bytes; the sums' order is
// what remains, the promotion's class above). FUN_011b0490 and FUN_00fe1a70 are this body with the
// normal and the origin by pointer, equal single-unit: the form to write here once the caller is in
// the unit (the tests read the normal directly, the length is one expression over it, x, y and z
// are then read times the scale).
void FUN_0101e3a0(Float4 *point, float nx, float ny, float nz, float ox, float oy,
                  float oz) /* derived name */
{
    if (fabsf(nx) < 1e-10f && fabsf(ny) < 1e-10f && fabsf(nz) < 1e-10f)
        return;
    const float scale = 1.0f / sqrtf(nx * nx + ny * ny + nz * nz);
    nx *= scale;
    ny *= scale;
    nz *= scale;
    const float d = -(point->x * nx + point->y * ny + point->z * nz);
    const float distance = (nx * ox + ny * oy + nz * oz) + d;
    *point = Float4(point->x + distance * nx, point->y + distance * ny, point->z + distance * nz,
                    point->w);
}
