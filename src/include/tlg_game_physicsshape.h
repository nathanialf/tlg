/* src/include/tlg_game_physicsshape.h: the physics shapes the executable
 * registers (game region; docs/TARGETS.md). The class and field names are
 * the registrations' (facts); the other names are derived. */
#ifndef TLG_GAME_PHYSICSSHAPE_H
#define TLG_GAME_PHYSICSSHAPE_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* "PhysicsShape" (FUN_00cf67f0 registers it at 0xcf7df9, the type D_5946c48,
 * 0xd0 bytes): its fields from +0x40 are not traced but the first,
 * "translation" (FUN_00aba240 turns it by a node's rotation, 0xaba42d to
 * 0xaba44b), and the one at +0xb0, registered "type": RigidBodyExt's slot 7
 * tests it for 6 (0xcf5530). The shapes over it put their own fields
 * from +0xc8. */
class PhysicsShape : public Object016b9108
{
  public:
    u8 unknown24[0x1c];
    Float4A translation; /* +0x40: "translation" */
    u8 unknown50[0x60];
    int shapeType; /* +0xb0: "type" (the root class has a `type` of its own); derived name */
    u8 unknownb4[0x14];
};

/* "PhysicsShapeSphere" (FUN_00cfe520 at 0xcfe969, the type D_5946d70, 0xd0
 * bytes): its "radius" at +0xc8. A camera's Object016cb318 holds one at
 * +0x1e0 (tlg_game_object0135e680.h) */
class PhysicsShapeSphere : public PhysicsShape
{
  public:
    /* a radius that differs by more than 0.0001 is set and the shape marked
     * (0x61580e to 0x61583a, 0x691729) */
    void setRadius(float value) /* derived name */
    {
        if (fabsf(radius - value) > 0.0001f) {
            radius = value;
            flags |= 1;
        }
    }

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
