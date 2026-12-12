/* src/include/tlg_game_object016ca768.h: three pairs of classes, each pair of
 * one form over Object016d3ef8 and Object016d6b08 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016CA768_H
#define TLG_GAME_OBJECT016CA768_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016d3ef8.h"
#include "tlg_game_object016d6b08.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the kinds of pool the classes below refer to; nothing of
 * them is traced but their base */
class Pool016ca768 : public Object016a76f8 /* derived name */
{
};

class Pool016cab48 : public Object016a76f8 /* derived name */
{
};

/* derived names: a block the two classes below hold alike, at +0x110 of the
 * first and +0x160 of the second, as their constructors FUN_013e30b0 and
 * FUN_013e34f0 build it: a zero vector and an int, 1.0f, the int 1, two zero
 * vectors (one 32-byte clear with the word at +0x4c stored before it), two
 * w axes (the including unit's own copy of VECTOR_W) and 1.0f. The update
 * that fills it (0xfb1718 to 0xfb1796, 0xfb7d53 to 0xfb7dd4) stores the
 * vectors aligned. The rest is not traced. */
struct FadeBlend016ca568 { /* derived name */

    FadeBlend016ca568()
        : unknown0(_mm_setzero_ps()), unknown10(0), unknown14(1.0f), unknown18(1),
          unknown20(_mm_setzero_ps()), unknown30(_mm_setzero_ps()), unknown4c(0),
          unknown60(VECTOR_W.v), unknown70(VECTOR_W.v), unknown80(1.0f)
    {
    }

    Vec4 unknown0;   /* +0x0 */
    int unknown10;   /* +0x10 */
    float unknown14; /* +0x14 */
    int unknown18;   /* +0x18 */
    Vec4 unknown20;  /* +0x20 */
    Vec4 unknown30;  /* +0x30 */
    u8 unknown40[0xc];
    int unknown4c; /* +0x4c */
    u8 unknown50[0x10];
    Vec4 unknown60;  /* +0x60 */
    Vec4 unknown70;  /* +0x70 */
    float unknown80; /* +0x80 */
};

/* derived names: the class whose vtable is at 0x16bff20
 * (config/vtables.derived.base.txt), the member at +0x1d0 of Object016ca568:
 * four slots (an empty destructor, slot 2 FUN_00faf970, an empty slot 3),
 * the model, two vectors built lane by lane from the w axis (each half read
 * right before its two stores: the lanes by value, 0x13e32ca), four zero floats
 * (one unaligned 16-byte clear) and 1.0f. The rest is not traced. */
class Object016bff20 /* derived name */
{
  public:
    Object016bff20(FadeModel013d4610 *model)
        : model(model), unknown10(lanes(VECTOR_W)), unknown20(lanes(VECTOR_W))
    {
        unknown30 = 0.0f;
        unknown34 = 0.0f;
        unknown38 = 0.0f;
        unknown3c = 0.0f;
        unknown40 = 1.0f;
    }

    virtual ~Object016bff20() {}

    virtual void slot2(); /* derived name: FUN_00faf970, not written */

    virtual void slot3() {} /* derived name */

    FadeModel013d4610 *model; /* +0x8 */
    Float4 unknown10;         /* +0x10: VECTOR_W's lanes (cookbook 18022) */
    Float4 unknown20;         /* +0x20: VECTOR_W's lanes */
    float unknown30;          /* +0x30 */
    float unknown34;          /* +0x34 */
    float unknown38;          /* +0x38 */
    float unknown3c;          /* +0x3c */
    float unknown40;          /* +0x40 */
    u8 unknown44
        [0xc]; /* +0x44: not stored by the constructor; the holder's next member is at +0x50 */
};

/* derived names: the same member at +0x1d0 of Object016caa48, its vtable
 * at 0x16c2460 (config/vtables.derived.base.txt; stored by FUN_0147ddb0):
 * Object016bff20's slots but slot 2, FUN_01242490. */
class Object016c2460 /* derived name */
{
  public:
    Object016c2460(FadeModel013d4610 *model)
        : model(model), unknown10(lanes(VECTOR_W)), unknown20(lanes(VECTOR_W))
    {
        unknown30 = 0.0f;
        unknown34 = 0.0f;
        unknown38 = 0.0f;
        unknown3c = 0.0f;
        unknown40 = 1.0f;
    }

    virtual ~Object016c2460() {}

    virtual void slot2(); /* derived name: FUN_01242490, not written */

    virtual void slot3() {} /* derived name */

    FadeModel013d4610 *model; /* +0x8 */
    Float4 unknown10;         /* +0x10: VECTOR_W's lanes (cookbook 18022) */
    Float4 unknown20;         /* +0x20: VECTOR_W's lanes */
    float unknown30;          /* +0x30 */
    float unknown34;          /* +0x34 */
    float unknown38;          /* +0x38 */
    float unknown3c;          /* +0x3c */
    float unknown40;          /* +0x40 */
    u8 unknown44
        [0xc]; /* +0x44: not stored by the constructor; the holder's next member is at +0x50 */
};

/* derived names: the class whose vtable is at 0x16c0040
 * (config/vtables.derived.base.txt), the member at +0x200 of Object016ca768:
 * four slots (an empty destructor, slot 2 FUN_00fb5e30, an empty slot 3),
 * the model, four ints of -1 (two 8-byte stores) and the int 4. The rest is
 * not traced. */
class Object016c0040 /* derived name */
{
  public:
    Object016c0040(FadeModel013d4610 *model) : model(model)
    {
        for (int i = 0; i < 4; ++i)
            unknown10[i] = -1;
        unknown20 = 4;
    }

    virtual ~Object016c0040() {}

    virtual void slot2(); /* derived name: FUN_00fb5e30, not written */

    virtual void slot3() {} /* derived name */

    FadeModel013d4610 *model; /* +0x8 */
    int unknown10[4];         /* +0x10 */
    int unknown20;            /* +0x20 */
};

/* derived names: the same member at +0x200 of Object016cab48, its vtable
 * at 0x16c24f0 (config/vtables.derived.base.txt; stored by FUN_0147e1f0):
 * Object016c0040's slots but slot 2, FUN_01247070. */
class Object016c24f0 /* derived name */
{
  public:
    Object016c24f0(FadeModel013d4610 *model) : model(model)
    {
        for (int i = 0; i < 4; ++i)
            unknown10[i] = -1;
        unknown20 = 4;
    }

    virtual ~Object016c24f0() {}

    virtual void slot2(); /* derived name: FUN_01247070, not written */

    virtual void slot3() {} /* derived name */

    FadeModel013d4610 *model; /* +0x8 */
    int unknown10[4];         /* +0x10 */
    int unknown20;            /* +0x20 */
};

/* derived names: the limits at +0xf0 of Object016ca768, as its constructor
 * builds them: a zero vector, a vector set lane by lane from the w axis, two
 * rows of -45, 45, 0, 1 (one 32-byte store of eight floats; the update
 * stores each row aligned, 0xfb8885) and 45.0f. The rest is not traced. */
struct FadeLimits016ca768 { /* derived name */

    FadeLimits016ca768() : unknown0(_mm_setzero_ps())
    {
        setLanes(unknown10, VECTOR_W);
        unknown20.set(-45.0f, 45.0f, 0.0f, 1.0f);
        unknown30.set(-45.0f, 45.0f, 0.0f, 1.0f);
        unknown40 = 45.0f;
    }

    Vec4 unknown0;     /* +0x0 */
    Vec4 unknown10;    /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    float unknown40;   /* +0x40 */
};

/* derived names: the class whose vtable is at 0x16ca768
 * (config/vtables.derived.base.txt; its constructor FUN_013e34f0 stores
 * it), derived from Object016d3ef8. Its destructor 0x13e2310 gives up the
 * pool its reference at +0x228 holds (PoolRef01343090::shutdown(); the
 * constructor creates it with FUN_002054d0), then the members go last
 * first: the block of the array at +0x230 (three 4-byte elements reserved by
 * the constructor), the reference, the blocks of the arrays at +0xa8, +0x90
 * and +0x78, and the base's part inlined. Slot 0 of the vtable is the tail
 * call to it shared with eight derived classes (0x13e4950,
 * leaf_013e4950.cpp). The arrays' elements are not traced (nothing to
 * destroy); the rest is not traced. */
class Object016ca768 : public Object016d3ef8 /* derived name */
{
  public:
    /* FUN_013e34f0 (func_00fba4b0.cpp, the unit whose VECTOR_W it reads):
     * the arguments are the base's */
    Object016ca768(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50);
    virtual ~Object016ca768();

  private:
    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78 */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x30];
    FadeLimits016ca768 limitsf0; /* +0xf0 */
    u8 unknown140[0x20];
    FadeBlend016ca568 blend160; /* +0x160 */
    u8 unknown1f0[0x10];
    Object016c0040 part200;             /* +0x200 */
    PoolRef01343090<Pool016ca768> pool; /* +0x228 */
    Array01343a80<u32> values230;       /* +0x230 */
};

/* derived names: the same form over Object016d6b08, its vtable at 0x16cab48
 * (config/vtables.derived.base.txt; stored by FUN_0147e1f0), its destructor
 * 0x147d810 the same bytes as 0x13e2310's but for the addresses, slot 0 the
 * tail call to it (0x147f020, leaf_0147f020.cpp) */
class Object016cab48 : public Object016d6b08 /* derived name */
{
  public:
    /* FUN_0147e1f0 (func_01249ca0.cpp, the unit whose VECTOR_W it reads):
     * FUN_013e34f0's bytes but for the addresses */
    Object016cab48(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50);
    virtual ~Object016cab48();

  private:
    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78 */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x30];
    FadeLimits016ca768 limitsf0; /* +0xf0 */
    u8 unknown140[0x20];
    FadeBlend016ca568 blend160; /* +0x160 */
    u8 unknown1f0[0x10];
    Object016c24f0 part200;             /* +0x200 */
    PoolRef01343090<Pool016cab48> pool; /* +0x228 */
    Array01343a80<u32> values230;       /* +0x230 */
};

/* derived names: the kinds of pool the classes below refer to; nothing of
 * them is traced but their base */
class Pool016ca330 : public Object016a76f8 /* derived name */
{
};

class Pool016ca568 : public Object016a76f8 /* derived name */
{
};

class Pool016ca8b0 : public Object016a76f8 /* derived name */
{
};

class Pool016caa48 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16ca330
 * (config/vtables.derived.base.txt; stored by FUN_00f9ab50), derived from
 * Object016d3ef8. Its destructor 0x13e1850 gives up the pool its reference
 * at +0x70 holds (PoolRef01343090::shutdown()), then the reference and the
 * base's part inlined. Slot 0 of the vtable is the tail call to it shared
 * with four derived classes (0x13e44b0, leaf_013e44b0.cpp). The rest is not
 * traced. */
class Object016ca330 : public Object016d3ef8 /* derived name */
{
  public:
    virtual ~Object016ca330();

  private:
    PoolRef01343090<Pool016ca330> pool; /* +0x70 */
};

/* derived names: the same form over Object016d6b08, its vtable at 0x16ca8b0
 * (config/vtables.derived.base.txt; stored by FUN_0122be10), its destructor
 * 0x147d190 the same bytes as 0x13e1850's but for the addresses, slot 0 the
 * tail call to it (0x147eee0, leaf_0147eee0.cpp) */
class Object016ca8b0 : public Object016d6b08 /* derived name */
{
  public:
    virtual ~Object016ca8b0();

  private:
    PoolRef01343090<Pool016ca8b0> pool; /* +0x70 */
};

/* derived names: the class whose vtable is at 0x16ca568
 * (config/vtables.derived.base.txt; its constructor FUN_013e30b0 stores
 * it), derived from Object016d3ef8. Its destructor 0x13e1b30 gives up the
 * pool its reference at +0x238 holds, then the members go last first: the
 * reference, the blocks of the arrays at +0x220, +0xa8, +0x90 and +0x78, and
 * the base's part inlined. Slot 0 of the vtable is the tail call to it
 * shared with eight derived classes (0x13e4980, leaf_013e4980.cpp). The
 * arrays' elements are not traced (nothing to destroy); the rest is not
 * traced. */
class Object016ca568 : public Object016d3ef8 /* derived name */
{
  public:
    /* FUN_013e30b0 (func_00fba4b0.cpp, the unit whose VECTOR_W it reads):
     * the arguments are the base's */
    Object016ca568(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50);
    virtual ~Object016ca568();
    /* derived name: FUN_013e1e70 (leaf_013e1e70.cpp): the base's slot 2, then the
     * vectors at +0x240 and +0x250 cleared and the int at +0x260 set to 1 */
    virtual void slot2();

  private:
    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78 */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x10];
    Vec4 unknownd0; /* +0xd0: zero from the constructor */
    Vec4 unknowne0; /* +0xe0: the w axis from the constructor */
    u8 unknownf0[0x20];
    FadeBlend016ca568 blend110; /* +0x110 */
    u8 unknown1a0[0x10];
    Vec4 unknown1b0; /* +0x1b0: zero from the constructor */
    u8 unknown1c0[0x10];
    Object016bff20 part1d0;             /* +0x1d0 */
    Array01343a80<u32> array220;        /* +0x220: room for four from the constructor */
    PoolRef01343090<Pool016ca568> pool; /* +0x238 */
    Vec4 unknown240;                    /* +0x240 */
    Vec4 unknown250;                    /* +0x250 */
    int unknown260;                     /* +0x260 */
};

/* derived names: the same form over Object016d6b08, its vtable at 0x16caa48
 * (config/vtables.derived.base.txt; its constructor FUN_0147ddb0 stores
 * it), its destructor 0x147d450 the same bytes as 0x13e1b30's but for the
 * addresses, slot 0 the tail call to it (0x147f050, leaf_0147f050.cpp) */
class Object016caa48 : public Object016d6b08 /* derived name */
{
  public:
    /* FUN_0147ddb0 (func_01249ca0.cpp, the unit whose VECTOR_W it reads):
     * FUN_013e30b0's bytes but for the addresses */
    Object016caa48(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50);
    virtual ~Object016caa48();
    /* derived name: FUN_0147d790 (leaf_0147d790.cpp): the base's slot 2, then the
     * vectors at +0x240 and +0x250 cleared and the int at +0x260 set to 1 */
    virtual void slot2();

  private:
    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78 */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x10];
    Vec4 unknownd0; /* +0xd0: zero from the constructor */
    Vec4 unknowne0; /* +0xe0: the w axis from the constructor */
    u8 unknownf0[0x20];
    FadeBlend016ca568 blend110; /* +0x110 */
    u8 unknown1a0[0x10];
    Vec4 unknown1b0; /* +0x1b0: zero from the constructor */
    u8 unknown1c0[0x10];
    Object016c2460 part1d0;             /* +0x1d0 */
    Array01343a80<u32> array220;        /* +0x220: room for four from the constructor */
    PoolRef01343090<Pool016caa48> pool; /* +0x238 */
    Vec4 unknown240;                    /* +0x240 */
    Vec4 unknown250;                    /* +0x250 */
    int unknown260;                     /* +0x260 */
};

#endif
