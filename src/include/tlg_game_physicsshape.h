/* src/include/tlg_game_physicsshape.h: the physics shapes the executable
 * registers (game region; docs/TARGETS.md). The class and field names are
 * the registrations' (facts); the other names are derived. */
#ifndef TLG_GAME_PHYSICSSHAPE_H
#define TLG_GAME_PHYSICSSHAPE_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_object00cef210.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* "PhysicsShape" (FUN_00cf67f0 registers it at 0xcf7df9, the type D_5946c48,
 * 0xd0 bytes): its place in the body, "translation" (FUN_00aba240 turns it
 * by a node's rotation, 0xaba42d to 0xaba44b), "rotation" and "scale"
 * (FUN_00760bf0 makes a matrix of the three, 0x760c24 to 0x760c67), and the
 * one at +0xb0, registered "type": RigidBodyExt's slot 7 tests it for 6
 * (0xcf5530), 7 is a compound's (0x760f24). Its link at +0x28 holds it in
 * the lists of the queue that FUN_00ce2470 puts it in (FUN_013b0c60 links
 * it through it: `lea rax, [rdi+0x28]` and the shape made first from it
 * again, `add rax, -0x28`, 0x13b0d5f / 0x13b0d6f). The shapes over it put
 * their own fields from +0xc8. */
class PhysicsShape : public Object016b9108, public Base016d2068
{
  public:
    u8 unknown38[0x8];
    Float4A translation; /* +0x40: "translation" */
    Float4A rotation;    /* +0x50: "rotation" */
    float scale;         /* +0x60: "scale" */
    u8 unknown64[0x4c];  /* from "density"; not traced */
    int shapeType;       /* +0xb0: "type" (the root class has a `type` of its own); derived name */
    u8 unknownb4[0x4];
    Object00cef210 *body; /* +0xb8: made for it by slot 7's maker (FUN_00ea6700, 0xea6ccf) */
    u8 unknownc0[0x8];    /* not traced */
};

static_assert(__builtin_offsetof(PhysicsShape, translation) == 0x40 &&
                  __builtin_offsetof(PhysicsShape, shapeType) == 0xb0 &&
                  __builtin_offsetof(PhysicsShape, body) == 0xb8,
              "PhysicsShape's registered offsets");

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

/* "PhysicsShapeCapsule" (FUN_00cf8d10 at 0xcf92c7, the type D_5946cc8, 0xd0
 * bytes): its "halfHeight" at +0xc8 and its "radius" at +0xcc. FUN_00a05f50
 * makes one of a sphere and a sphere of one. */
class PhysicsShapeCapsule : public PhysicsShape
{
  public:
    /* set and marked as the sphere's radius (0xa06036, 0xa0606b) */
    void setHalfHeight(float value) /* derived name */
    {
        if (fabsf(halfHeight - value) > 0.0001f) {
            halfHeight = value;
            flags |= 1;
        }
    }

    void setRadius(float value) /* derived name */
    {
        if (fabsf(radius - value) > 0.0001f) {
            radius = value;
            flags |= 1;
        }
    }

    float halfHeight; /* +0xc8 */
    float radius;     /* +0xcc */
};

static_assert(__builtin_offsetof(PhysicsShapeCapsule, radius) == 0xcc &&
                  sizeof(PhysicsShapeCapsule) == 0xd0,
              "PhysicsShapeCapsule's registered offsets and size");

/* "PhysicsShapeCompound" (FUN_00cf9690 at 0xcf9c7f, 0xf0 bytes): the shapes
 * it is made of at +0xc8, registered "PhysicsShape" as the second field at
 * +0xe0 is (not traced). FUN_00760bf0 and FUN_00ce2470 go through them by
 * their count at +0xd0. */
class PhysicsShapeCompound : public PhysicsShape
{
  public:
    Array01343a80<Ref00503fb0<PhysicsShape>> shapes; /* +0xc8: "PhysicsShape"; derived name */
    u8 unknowne0[0x10];
};

static_assert(__builtin_offsetof(PhysicsShapeCompound, shapes) == 0xc8 &&
                  sizeof(PhysicsShapeCompound) == 0xf0,
              "PhysicsShapeCompound's registered offset and size");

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
