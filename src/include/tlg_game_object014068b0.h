/* src/include/tlg_game_object014068b0.h: the class whose constructor is
 * FUN_014068b0, its unit-local copy whose constructor is FUN_0148c070, and
 * the class over each whose slot 2 runs the base's then sets three poses'
 * vectors (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT014068B0_H
#define TLG_GAME_OBJECT014068B0_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_frame.h"
#include "tlg_game_rows01406e50.h"

/* derived names: a pose of the model the object reads, 0x40 bytes: a
 * vector at +0x0 whose w the base's slot 2 sets to 1, a rotation at +0x10
 * and a vector at +0x20 whose w the classes over the base set to 1 */
struct Pose014068b0 {  /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A rotation;  /* +0x10 */
    Float4A unknown20; /* +0x20 */
    u8 unknown30[0x10];
};

/* derived name: a rotation made unit length, or the including unit's
 * VECTOR_W when it is shorter than the epsilon (FUN_01408960's poses: the
 * result's lanes are moved as integers, the copy of VECTOR_W being the
 * helper's own, so the join stores four 32-bit lanes) */
inline Float4A normalizedRotation(const Float4A &q)
{
    const float x = q.x;
    const float y = q.y;
    const float z = q.z;
    const float w = q.w;
    const float lengthSquared = x * x + y * y + z * z + w * w;
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float inverse = 1.0f / sqrtf(lengthSquared);
        return Float4A(x * inverse, y * inverse, z * inverse, w * inverse);
    }
    return Float4A(reinterpret_cast<const Float4Data &>(VECTOR_W));
}

/* derived names: the model's skeleton, its poses at +0x250 (slot 0) */
struct Skeleton014068b0 { /* derived name */
    u8 unknown0[0x250];
    Pose014068b0 *poses; /* +0x250 */
};

/* derived names: the skeleton at +0x40 read again for each pose (a vector
 * stored may alias it), the poses at +0x140 the classes over the base set */
struct Model014068b0 { /* derived name */
    u8 unknown0[0x40];
    Skeleton014068b0 *skeleton; /* +0x40 */
    u8 unknown48[0x140 - 0x48];
    Pose014068b0 *poses; /* +0x140 */
};

struct Owner014068b0 { /* derived name */
    u8 unknown0[0x8];
    Model014068b0 *model; /* +0x8 */
};

/* derived names: the base of the class whose vtable is at 0x16d5878
 * (FUN_01406b30, leaf_01406b30.cpp) and of the one at 0x16d5850: slot 0
 * FUN_0140b680, slot 1 FUN_01408ad0 (leaf_01408ad0.cpp, which emits the
 * vtable: slot 0 is the key function), slot 2 FUN_01408960. Object01406b30
 * adds no slot, so its vtable is this one's, merged by the link stage
 * (config/vtables.derived.base.txt, cookbook 13520). The vtable's first two
 * slots are not destructors. The
 * pose indices are an array of ints (slot 2 reads the third, sixth and
 * seventh), the two arrays after it hold a Frame016c1128 for each index
 * (FUN_01408ad0 copies one to the other), and the int at +0x60 counts them. */
class Object014068b0 /* derived name */
{
  public:
    /* FUN_014068b0: the owner cleared, the count stored, then the three
     * arrays made that long (the frames' constructors in the resize, this
     * unit's VECTOR_W: func_010c30a0.cpp) */
    Object014068b0(int size);
    virtual void FUN_0140b680(); /* slot 0 */
    virtual void FUN_01408ad0(); /* slot 1 */
    virtual void FUN_01408960(); /* slot 2 (func_010c30a0.cpp) */

  protected:
    u8 unknown8[0x8];
    Owner014068b0 *owner;                  /* +0x10: null from the constructor */
    Array01343a80<int> indices;            /* +0x18: made `count` long */
    Array01343a80<Frame016c1128> frames30; /* +0x30: made `count` long */
    Array01343a80<Frame016c1128> frames48; /* +0x48: made `count` long */
    unsigned count;                        /* +0x60 */
};

/* derived names: the same class in another unit (vtable 0x16d7c58's base,
 * FUN_0148c2f0, leaf_0148c2f0.cpp; 0x16d7c30's): slot 2 FUN_0148d930. Its
 * slots 0 and 1 are Object014068b0's code, defined again in the
 * constructor's unit (func_012cef10.cpp, the key function there); the
 * linker folded each copy onto the first (both vtables hold 0x140b680 and
 * 0x1408ad0). Object0148c2f0 adds no slot (merged, cookbook 13520). */
class Object0148c070 /* derived name */
{
  public:
    /* FUN_0148c070: the same (func_012cef10.cpp's VECTOR_W) */
    Object0148c070(int size);
    virtual void FUN_0140b680(); /* slot 0 */
    virtual void FUN_01408ad0(); /* slot 1 */
    virtual void FUN_0148d930(); /* slot 2, not written */

  protected:
    u8 unknown8[0x8];
    Owner014068b0 *owner;                  /* +0x10: null from the constructor */
    Array01343a80<int> indices;            /* +0x18: made `count` long */
    Array01343a80<Frame016c1128> frames30; /* +0x30: made `count` long */
    Array01343a80<Frame016c1128> frames48; /* +0x48: made `count` long */
    unsigned count;                        /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16d5850
 * (config/vtables.derived.base.txt, stored by FUN_010b0530 and
 * FUN_010b1800): three vectors at +0x70, +0x80 and +0x90, each set as the
 * vector of the pose of one of the indices (+0x8, +0x14, +0x18) with w 1
 * after the base's slot 2 has run (FUN_0140b870, the base's FUN_01408960) */
class Object016d5850 : public Object014068b0 /* derived name */
{
  public:
    void FUN_01408960(); /* slot 2 */

  private:
    u8 unknown64[0xc];
    Float4A unknown70; /* +0x70 */
    Float4A unknown80; /* +0x80 */
    Float4A unknown90; /* +0x90 */
    u8 unknowna0[0x10];
    /* +0xb0: 35 sets of rows, each made with one value (FUN_0140b710) and
     * filled from its own table by rows of 3, 4, 9 or 10 (FUN_010b3710) */
    Rows01406e50 rowsb0;
    Rows01406e50 rowse8;
    Rows01406e50 rows120;
    Rows01406e50 rows158;
    Rows01406e50 rows190;
    Rows01406e50 rows1c8;
    Rows01406e50 rows200;
    Rows01406e50 rows238;
    Rows01406e50 rows270;
    Rows01406e50 rows2a8;
    Rows01406e50 rows2e0;
    Rows01406e50 rows318;
    Rows01406e50 rows350;
    Rows01406e50 rows388;
    Rows01406e50 rows3c0;
    Rows01406e50 rows3f8;
    Rows01406e50 rows430;
    Rows01406e50 rows468;
    Rows01406e50 rows4a0;
    Rows01406e50 rows4d8;
    Rows01406e50 rows510;
    Rows01406e50 rows548;
    Rows01406e50 rows580;
    Rows01406e50 rows5b8;
    Rows01406e50 rows5f0;
    Rows01406e50 rows628;
    Rows01406e50 rows660;
    Rows01406e50 rows698;
    Rows01406e50 rows6d0;
    Rows01406e50 rows708;
    Rows01406e50 rows740;
    Rows01406e50 rows778;
    Rows01406e50 rows7b0;
    Rows01406e50 rows7e8;
    Rows01406e50 rows820;
    u8 unknown858[0x188];
};

/* derived names: the same over Object0148c070, vtable 0x16d7c30 (stored by
 * FUN_012bc3a0; slot 2 FUN_014904c0) */
class Object016d7c30 : public Object0148c070 /* derived name */
{
  public:
    void FUN_0148d930(); /* slot 2 */

  private:
    u8 unknown64[0xc];
    Float4A unknown70; /* +0x70 */
    Float4A unknown80; /* +0x80 */
    Float4A unknown90; /* +0x90 */
    u8 unknowna0[0x10];
    /* +0xb0: 35 sets of rows, each made with one value (FUN_0140b710) and
     * filled from its own table by rows of 3, 4, 9 or 10 (FUN_010b3710) */
    Rows01406e50 rowsb0;
    Rows01406e50 rowse8;
    Rows01406e50 rows120;
    Rows01406e50 rows158;
    Rows01406e50 rows190;
    Rows01406e50 rows1c8;
    Rows01406e50 rows200;
    Rows01406e50 rows238;
    Rows01406e50 rows270;
    Rows01406e50 rows2a8;
    Rows01406e50 rows2e0;
    Rows01406e50 rows318;
    Rows01406e50 rows350;
    Rows01406e50 rows388;
    Rows01406e50 rows3c0;
    Rows01406e50 rows3f8;
    Rows01406e50 rows430;
    Rows01406e50 rows468;
    Rows01406e50 rows4a0;
    Rows01406e50 rows4d8;
    Rows01406e50 rows510;
    Rows01406e50 rows548;
    Rows01406e50 rows580;
    Rows01406e50 rows5b8;
    Rows01406e50 rows5f0;
    Rows01406e50 rows628;
    Rows01406e50 rows660;
    Rows01406e50 rows698;
    Rows01406e50 rows6d0;
    Rows01406e50 rows708;
    Rows01406e50 rows740;
    Rows01406e50 rows778;
    Rows01406e50 rows7b0;
    Rows01406e50 rows7e8;
    Rows01406e50 rows820;
    u8 unknown858[0x188];
};

/* derived names: the class whose vtable is at 0x16d5878, over Object014068b0
 * with six indices (FUN_01406b30, leaf_01406b30.cpp): it adds no slot, so
 * its vtable is the base's (merged), and its destructor stores none of its
 * own (its fields are plain) */
class Object01406b30 : public Object014068b0 /* derived name */
{
  public:
    Object01406b30();

  private:
    int unknown64; /* +0x64 */
    u8 unknown68[8];
    u32 unknown70[300]; /* +0x70 */
};

/* derived names: the same over Object0148c070 (vtable 0x16d7c58,
 * FUN_0148c2f0, leaf_0148c2f0.cpp) */
class Object0148c2f0 : public Object0148c070 /* derived name */
{
  public:
    Object0148c2f0();

  private:
    int unknown64; /* +0x64 */
    u8 unknown68[8];
    u32 unknown70[300]; /* +0x70 */
};

/* derived names: the other classes over each base that add no slot and only
 * plain fields, members of Object016c1400 and Object016c3460 (their
 * constructors inlined in FUN_010b0530 and FUN_012bc3a0, which give each
 * base its count: 7, 3, 9 and 4); their destructors store only the base's
 * vtable. Sizes from the members' offsets; the fields are not traced. */
class Member014068b0x1d0 : public Object014068b0 /* derived name: seven indices */
{
  private:
    u8 unknown68[0x1d0 - 0x68];
};

class Member014068b0x170 : public Object014068b0 /* derived name: three indices */
{
  private:
    u8 unknown68[0x170 - 0x68];
};

class Member014068b0x260 : public Object014068b0 /* derived name: nine indices */
{
  private:
    u8 unknown68[0x260 - 0x68];
};

class Member014068b0x390 : public Object014068b0 /* derived name: four indices */
{
  private:
    u8 unknown68[0x390 - 0x68];
};

class Member0148c070x1d0 : public Object0148c070 /* derived name: seven indices */
{
  private:
    u8 unknown68[0x1d0 - 0x68];
};

class Member0148c070x170 : public Object0148c070 /* derived name: three indices */
{
  private:
    u8 unknown68[0x170 - 0x68];
};

class Member0148c070x260 : public Object0148c070 /* derived name: nine indices */
{
  private:
    u8 unknown68[0x260 - 0x68];
};

class Member0148c070x390 : public Object0148c070 /* derived name: four indices */
{
  private:
    u8 unknown68[0x390 - 0x68];
};

#endif
