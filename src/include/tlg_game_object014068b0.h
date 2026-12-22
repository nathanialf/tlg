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
#include "tlg_game_placeframe.h"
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
    return Float4A(VECTOR_W);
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

/* derived names: one side's amounts, 0x38 bytes, by which the classes over
 * the base scale their offsets (FUN_01408b10 to FUN_0140bda0) */
struct Side014068b0 { /* derived name */
    u8 unknown0[0x8];
    float amounts[12]; /* +0x8 */
};

struct Owner014068b0 { /* derived name */
    u8 unknown0[0x8];
    Model014068b0 *model; /* +0x8 */
    u8 unknown10[0xc0];
    Side014068b0 sides[2]; /* +0xd0 */
    float amount140;       /* +0x140 */
    u8 unknown144[0x28];
    float amount16c; /* +0x16c */
};

/* derived names: a vector's x, y and z moved by an amount of another: the
 * three sums made before any is stored, so the next term finds z where the
 * last store left it and x and y in memory (FUN_01409bf0: z's sums hold their
 * operands the other way round, 0x1409cde and 0x1409daf) */
inline void addScaled(Float4A &sum, float amount, const Float4Data &by) /* derived name */
{
    const float dx = amount * by.x;
    const float dy = amount * by.y;
    const float dz = amount * by.z;
    const float x = sum.x + dx;
    const float y = sum.y + dy;
    const float z = sum.z + dz;
    sum.x = x;
    sum.y = y;
    sum.z = z;
}

/* derived names: the same on three floats */
inline void addScaled(float &x, float &y, float &z, float amount,
                      const Float4Data &by) /* derived name */
{
    const float dx = amount * by.x;
    const float dy = amount * by.y;
    const float dz = amount * by.z;
    x += dx;
    y += dy;
    z += dz;
}

/* derived names: x, y and z by an amount, by value (FUN_01409390) */
inline Float4A scaled(const Float4Data &by, float amount) /* derived name */
{
    return Float4A(amount * by.x, amount * by.y, amount * by.z, 0.0f);
}

/* derived names: x, y and z added, the three sums made before any is stored */
inline void add(Float4A &sum, const Float4A &by) /* derived name */
{
    const float x = sum.x + by.x;
    const float y = sum.y + by.y;
    const float z = sum.z + by.z;
    sum.x = x;
    sum.y = y;
    sum.z = z;
}

/* derived names: the same on the plain data (Float4A::data()): FUN_01408b10,
 * FUN_01409850 and FUN_0140b920, whose last join stores each of the angles'
 * sums where it is made and has the three before the position's (0x1408e57,
 * 0x1409a6b, 0x140bbfd); in FUN_01409390 the third follows them (0x14096ef) */
inline void add(Float4Data &sum, const Float4Data &by) /* derived name */
{
    const float x = sum.x + by.x;
    const float y = sum.y + by.y;
    const float z = sum.z + by.z;
    sum.x = x;
    sum.y = y;
    sum.z = z;
}

/* derived names: x, y and z part of the way from one vector to another, by
 * value: the two weighted offsets added (FUN_01408b10) */
inline Float4A blended(const Float4Data &from, const Float4Data &to, float t) /* derived name */
{
    Float4A sum = scaled(from, 1.0f - t);
    add(sum.data(), scaled(to, t));
    return sum;
}

/* derived names: the same by one of two vectors after the amount's sign, a
 * negative amount made positive */
inline void addSigned(float &x, float &y, float &z, float amount, const Float4Data &up,
                      const Float4Data &down) /* derived name */
{
    if (amount >= 0.0f)
        addScaled(x, y, z, amount, up);
    else
        addScaled(x, y, z, -amount, down);
}

/* derived names: a side's offsets: a position and three angles in degrees */
struct Turn014068b0 {    /* derived name */
    Float4Data position; /* +0x0 */
    Float4Data angles;   /* +0x10 */
};

/* derived names: the offsets of FUN_0140bda0, one for each side */
struct Reach014068b0 { /* derived name */
    Turn014068b0 rest; /* +0x0: by the owner's amount at +0x16c */
    Float4Data up;     /* +0x20 */
    Float4Data down;   /* +0x30 */
};

/* derived names: the offsets of FUN_0140b920, one for each side: three
 * amounts, each with a position and angles up and down */
struct Swing014068b0 {       /* derived name */
    Float4Data positionUp;   /* +0x0 */
    Float4Data positionDown; /* +0x10 */
    Float4Data anglesUp;     /* +0x20 */
    Float4Data anglesDown;   /* +0x30 */
};

/* derived name: a rotation from three angles in degrees (func_00fc6c80.cpp) */
void FUN_00fc6e40(Float4A *out, const Float4A *degrees); /* derived name */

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

    /* FUN_0140b920 (func_010c30a0.cpp): a side's frame moved and turned */
    void swingFrame(int bone, int side); /* derived name */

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
    u8 unknown858[0x8];
    Swing014068b0 swings[2][3]; /* +0x860: three for each side */
};

/* derived names: the same over Object0148c070, vtable 0x16d7c30 (stored by
 * FUN_012bc3a0; slot 2 FUN_014904c0) */
class Object016d7c30 : public Object0148c070 /* derived name */
{
  public:
    void FUN_0148d930(); /* slot 2 */

    /* FUN_01490570 (func_012cef10.cpp): a side's frame moved and turned */
    void swingFrame(int bone, int side); /* derived name */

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
    u8 unknown858[0x8];
    Swing014068b0 swings[2][3]; /* +0x860: three for each side */
};

/* derived names: what the classes with four indices hold at +0x68: an angle
 * or amount at +0xc8 read by their second frame */
struct Turned014068b0 { /* derived name */
    u8 unknown0[0xc8];
    float amountc8; /* +0xc8 */
};

/* derived names: the class whose vtable is at 0x16d5878, over Object014068b0
 * with six indices (FUN_01406b30, leaf_01406b30.cpp): it adds no slot, so
 * its vtable is the base's (merged), and its destructor stores none of its
 * own (its fields are plain) */
class Object01406b30 : public Object014068b0 /* derived name */
{
  public:
    Object01406b30();

    /* FUN_01409bf0, FUN_01409f10, FUN_0140a480 and FUN_0140acd0 (func_010c30a0.cpp):
     * the first frame, the second, the third with the fourth and the fifth
     * with the sixth moved and turned by the side's amounts */
    void moveFirst();      /* derived name */
    void moveSecond();     /* derived name */
    void moveSecondPair(); /* derived name */
    void moveThirdPair();  /* derived name */

  private:
    /* derived name: one of the 75 four-float offsets */
    const Float4Data &offset(int index) const
    {
        return reinterpret_cast<const Float4Data &>(offsets[index * 4]);
    }

    int side; /* +0x64 */
    u8 unknown68[8];
    float offsets[300]; /* +0x70 */
};

/* derived names: the same over Object0148c070 (vtable 0x16d7c58,
 * FUN_0148c2f0, leaf_0148c2f0.cpp) */
class Object0148c2f0 : public Object0148c070 /* derived name */
{
  public:
    Object0148c2f0();

    /* FUN_0148eb80, FUN_0148eea0, FUN_0148f410 and FUN_0148fc60 (func_012cef10.cpp):
     * the first frame, the second, the third with the fourth and the fifth
     * with the sixth moved and turned by the side's amounts */
    void moveFirst();      /* derived name */
    void moveSecond();     /* derived name */
    void moveSecondPair(); /* derived name */
    void moveThirdPair();  /* derived name */

  private:
    /* derived name: one of the 75 four-float offsets */
    const Float4Data &offset(int index) const
    {
        return reinterpret_cast<const Float4Data &>(offsets[index * 4]);
    }

    int side; /* +0x64 */
    u8 unknown68[8];
    float offsets[300]; /* +0x70 */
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
  public:
    /* FUN_01406b70 (func_010c30a0.cpp): how far the model's three
     * rotations have turned from the rests, the largest of the three */
    void measureTurn(); /* derived name */

  private:
    u8 unknown64[0xcc];
    Float4A rests[3]; /* +0x130: a rotation for each index */
    int turned160;    /* +0x160: whether the turn is over 18 degrees */
    float share164;   /* +0x164: the turn's share of 45 degrees, 1 at most */
    u8 unknown168[0x8];
};

class Member014068b0x260 : public Object014068b0 /* derived name: nine indices */
{
  public:
    /* FUN_0140bda0 (func_010c30a0.cpp): a side's frame moved and turned */
    void reachFrame(u8 bone, u64 side); /* derived name */

  private:
    u8 unknown64[0x6c];
    Reach014068b0 reaches[2]; /* +0xd0 */
    u8 unknown150[0x260 - 0x150];
};

class Member014068b0x390 : public Object014068b0 /* derived name: four indices */
{
  public:
    /* FUN_01408b10, FUN_01408fe0, FUN_01409390 and FUN_01409850
     * (func_010c30a0.cpp): each of the four frames moved and turned by the
     * side's amounts */
    void moveFirst();  /* derived name */
    void moveSecond(); /* derived name */
    void moveThird();  /* derived name */
    void moveFourth(); /* derived name */

  private:
    int side;               /* +0x64 */
    Turned014068b0 *turned; /* +0x68 */
    Float4Data offsets[50]; /* +0x70 */
};

class Member0148c070x1d0 : public Object0148c070 /* derived name: seven indices */
{
  private:
    u8 unknown68[0x1d0 - 0x68];
};

class Member0148c070x170 : public Object0148c070 /* derived name: three indices */
{
  public:
    /* FUN_0148c330 (func_012cef10.cpp): how far the model's three
     * rotations have turned from the rests, the largest of the three */
    void measureTurn(); /* derived name */

  private:
    u8 unknown64[0xcc];
    Float4A rests[3]; /* +0x130: a rotation for each index */
    int turned160;    /* +0x160: whether the turn is over 18 degrees */
    float share164;   /* +0x164: the turn's share of 45 degrees, 1 at most */
    u8 unknown168[0x8];
};

class Member0148c070x260 : public Object0148c070 /* derived name: nine indices */
{
  public:
    /* FUN_014909f0 (func_012cef10.cpp): a side's frame moved and turned */
    void reachFrame(u8 bone, u64 side); /* derived name */

  private:
    u8 unknown64[0x6c];
    Reach014068b0 reaches[2]; /* +0xd0 */
    u8 unknown150[0x260 - 0x150];
};

class Member0148c070x390 : public Object0148c070 /* derived name: four indices */
{
  public:
    /* FUN_0148daa0, FUN_0148df70, FUN_0148e320 and FUN_0148e7e0
     * (func_012cef10.cpp): each of the four frames moved and turned by the
     * side's amounts */
    void moveFirst();  /* derived name */
    void moveSecond(); /* derived name */
    void moveThird();  /* derived name */
    void moveFourth(); /* derived name */

  private:
    int side;               /* +0x64 */
    Turned014068b0 *turned; /* +0x68 */
    Float4Data offsets[50]; /* +0x70 */
};

#endif
