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
#include "tlg_game_fieldvector.h"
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
    /* the constructor of a shape of a kind (+0xb0), defined with the type's
     * destructor (leaf_00cf7fb0.cpp): the units of the shapes over it call
     * it and the link inlines it in their creators (FUN_00cf8300,
     * FUN_00cfa710). Its vtable is the one at 0x16b9ba0 */
    PhysicsShape(const Name &name, int shapeType_);

    virtual ~PhysicsShape();

    /* the translation set and the shape marked where x, y or z differs by
     * 0.0001 or more (0x13b1740 to 0x13b17de; FUN_00a05f50 holds the same
     * test over another shape's, 0xa060a3) */
    void setTranslation(const Float4A &value) /* derived name */
    {
        if (isApart(translation, value)) {
            translation = value;
            flags |= 1;
        }
    }

    /* derived name: the rotation set and the shape marked where one of its four lanes differs by 0.0001
     * or more (0x72e2d0 to 0x72e390 in FUN_0072d3d0, and the first half of takeVectors() below) */
    void setRotation(const Float4A &value)
    {
        if (isApart(rotation, value) || distance(rotation.w, value.w) >= 0.0001f) {
            rotation = value;
            flags |= 1;
        }
    }

    /* derived name: the rotation taken where one of its four lanes is
     * 0.0001 or more apart, then the translation where x, y or z is, each
     * change marked. Defined in leaf_0075f0b0.cpp, whose FUN_0075ee90 holds
     * it in line for a sphere and for a capsule */
    void takeVectors(const Float4A &rotation_, const Float4A &translation_);

    u8 unknown38[0x8];
    Float4A translation; /* +0x40: "translation" */
    Float4A rotation;    /* +0x50: "rotation" */
    float scale;         /* +0x60: "scale" */
    float density;       /* +0x64: "density" */
    float inertiaFactor; /* +0x68: "inertiaFactor" */
    u8 unknown6c[0x4];
    Float4 centerOfMassOffset; /* +0x70: "centerOfMassOffset" */
    int attribValue;           /* +0x80: "attribValue" */
    u8 unknown84[0xc];
    FieldVector boxMin; /* +0x90: "boxMin" */
    FieldVector boxMax; /* +0xa0: "boxMax" */
    int shapeType;      /* +0xb0: "type" (the root class has a `type` of its own); derived name */
    u8 unknownb4[0x4];
    Object00cef210 *body; /* +0xb8: made for it by slot 7's maker (FUN_00ea6700, 0xea6ccf) */
    /* +0xc0: a counted reference, empty from the constructor; not traced */
    Ref00503fb0<Object016b9108> heldc0; /* derived name */

  protected:
    /* derived name: the bounds of a shape about its origin: the lower corner
     * the extent negated with its w, the upper corner the extent */
    void setBounds(const FieldVector &extent)
    {
        boxMin = FieldVector(-extent.v[0], -extent.v[1], -extent.v[2], extent.v[3]);
        boxMax = extent;
    }

    /* derived names: the magnitude of a difference, the greater of it and
     * its opposite (`vcmpltss; vblendvps` over both differences, 0x13b16a8
     * to 0x13b16b9), and whether two vectors' x, y or z are 0.0001 or more
     * apart (`jae` after each) */
    static float distance(float a, float b)
    {
        const float d = a - b;
        return d > 0.0f ? d : -d;
    }

    static bool isApart(const Float4A &a, const Float4A &b)
    {
        return distance(a.x, b.x) >= 0.0001f || distance(a.y, b.y) >= 0.0001f ||
               distance(a.z, b.z) >= 0.0001f;
    }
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

    /* the radius, then the rotation and the translation (FUN_0075ee90's
     * shape of type 0, whose row holds this in line) */
    void set(float radius_, const Float4A &rotation_,
             const Float4A &translation_) /* derived name */
    {
        setRadius(radius_);
        takeVectors(rotation_, translation_);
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

    /* the half height and the radius, then the rotation and the translation
     * (FUN_0075ee90's shape of type 2, whose row holds this in line) */
    void set(float halfHeight_, float radius_, const Float4A &rotation_,
             const Float4A &translation_) /* derived name */
    {
        setHalfHeight(halfHeight_);
        setRadius(radius_);
        takeVectors(rotation_, translation_);
    }

    float halfHeight; /* +0xc8 */
    float radius;     /* +0xcc */
};

static_assert(__builtin_offsetof(PhysicsShapeCapsule, radius) == 0xcc &&
                  sizeof(PhysicsShapeCapsule) == 0xd0,
              "PhysicsShapeCapsule's registered offsets and size");

/* "PhysicsShapeBox" (FUN_00cf8500 at 0xcf8949, the type D_5946cb0, 0xe0
 * bytes): its "halfSize" at +0xd0, of kind 7. Its vtable is the one at
 * 0x16d1ee8: FUN_00cf8300, the creator that registration hands on, leaves
 * the type (0xcf83f0) and stores it. Its destructors are the ones the linker
 * folded for the classes over PhysicsShape (leaf_013b34e0.cpp), so the
 * destructor here is only declared. */
class PhysicsShapeBox : public PhysicsShape
{
  public:
    /* defined in the class's unit (object016d1ee8.cpp): the creator
     * FUN_00cf8300 calls it at the unit stage and the link inlines it there */
    PhysicsShapeBox(const Name &name);

    virtual ~PhysicsShapeBox();

    /* set and marked as the translation (0x13b1698 to 0x13b173c). The value
     * is of the member's own type: its caller FUN_013b0f00 measures a
     * Float4A, whose four lanes are integers from the bounds on (`vmovd esi,
     * xmm3` 0x13b12f2, `mov eax, 0x3f000000` 0x13b1322) and are stored one
     * by one (`mov dword [rcx+0xd0], r15d` 0x13b1721): the conversion's
     * copies; the translation, a Float4A to a Float4A, stays in floats
     * (0x13b17cc) */
    void setHalfSize(const FieldVector &value) /* derived name */
    {
        if (distance(halfSize.v[0], value.v[0]) >= 0.0001f ||
            distance(halfSize.v[1], value.v[1]) >= 0.0001f ||
            distance(halfSize.v[2], value.v[2]) >= 0.0001f) {
            halfSize = value;
            flags |= 1;
        }
    }

    /* +0xd0: "halfSize"; the creator stores it unaligned (`vmovups` at
     * 0xcf848e) and reads it whole, aligned, into the bounds' upper corner
     * (`vmovaps` 0xcf84b8, 0xcf84c0) */
    FieldVector halfSize;
};

static_assert(__builtin_offsetof(PhysicsShapeBox, halfSize) == 0xd0 &&
                  sizeof(PhysicsShapeBox) == 0xe0,
              "PhysicsShapeBox's registered offset and size");

/* "PhysicsShapeCylinder" (FUN_00cfa910 at 0xcfb049, the type D_5946d10, 0xe0
 * bytes): its "halfHeight" at +0xc8 and its "radius" at +0xcc, each of kind
 * 4, a float, and its "tesselation" at +0xd0, of kind 1, an int. Its vtable
 * is the one at 0x16d1fe8, stored by its creator FUN_00cfa710. */
class PhysicsShapeCylinder : public PhysicsShape
{
  public:
    /* defined in the class's unit (object016d1fe8.cpp): the creator calls it
     * at the unit stage and the link inlines it there: the base's part, the
     * vptr, the three fields, then the bounds from +0x90 for a radius and a
     * half height of 1 (0xcfa8a8 to 0xcfa8ce) */
    PhysicsShapeCylinder(const Name &name);

    /* set and marked as the sphere's radius (0x13b1b71, 0x13b1ba3) */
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
    int tesselation;  /* +0xd0 */
    u8 unknownd4[0xc];
};

static_assert(__builtin_offsetof(PhysicsShapeCylinder, tesselation) == 0xd0 &&
                  sizeof(PhysicsShapeCylinder) == 0xe0,
              "PhysicsShapeCylinder's registered offsets and size");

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
