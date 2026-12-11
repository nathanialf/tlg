/* src/include/tlg_game_physicsshape.h: the physics shapes the executable
 * registers (game region; docs/TARGETS.md). The class and field names are
 * the registrations' (facts); the other names are derived. */
#ifndef TLG_GAME_PHYSICSSHAPE_H
#define TLG_GAME_PHYSICSSHAPE_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"

/* "PhysicsShape" (FUN_00cf67f0 registers it at 0xcf7df9, the type D_5946c48,
 * 0xd0 bytes): its fields from +0x40 (translation, rotation, scale and on)
 * are not traced. The shapes over it put their own fields from +0xc8. */
class PhysicsShape : public Object016b9108
{
    u8 unknown24[0xa4];
};

/* "PhysicsShapeSphere" (FUN_00cfe520 at 0xcfe969, the type D_5946d70, 0xd0
 * bytes): its "radius" at +0xc8. A camera's Object016cb318 holds one at
 * +0x1e0 (tlg_game_object0135e680.h) */
class PhysicsShapeSphere : public PhysicsShape
{
  public:
    float radius; /* +0xc8 */
};

static_assert(__builtin_offsetof(PhysicsShapeSphere, radius) == 0xc8 &&
                  sizeof(PhysicsShapeSphere) == 0xd0,
              "PhysicsShapeSphere's registered offset and size");

/* derived names: a 12-byte element of a convex shape's vertex list (three
 * 32-bit words, copied as bytes); not traced */
struct Element00cfa640 { /* derived name */
    u32 unknown0;        /* +0x0 */
    u32 unknown4;        /* +0x4 */
    u32 unknown8;        /* +0x8 */
};

/* "PhysicsShapeConvex" (FUN_00cfa050 at 0xcfa499, the type D_5946cf8, 0xe0
 * bytes): its "vertexList" at +0xc8, an array of 12-byte elements
 * (FUN_00cfa640: `shl r15d, 2; lea edx, [r15+r15*2]`). */
class PhysicsShapeConvex : public PhysicsShape
{
  public:
    Array05943280<Element00cfa640> vertexList; /* +0xc8 */
};

static_assert(__builtin_offsetof(PhysicsShapeConvex, vertexList) == 0xc8 &&
                  sizeof(PhysicsShapeConvex) == 0xe0,
              "PhysicsShapeConvex's registered offset and size");

/* derived name: copies the elements into the shape's vertex list
 * (tlg_game_array.h's assignment) and sets bit 0 of the object's flags at
 * +0x20, a change to take up; the script function
 * "SetPhysicsShapeConvexVertexList" (FUN_00e7c8e0) calls it
 * (leaf_00cfa640.cpp) */
void FUN_00cfa640(PhysicsShapeConvex *self, const Array05943280<Element00cfa640> &elements);

#endif
