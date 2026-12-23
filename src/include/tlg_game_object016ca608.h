/* src/include/tlg_game_object016ca608.h: two classes of one form, over
 * Object016d3ef8 and Object016d6b08, each the base of three classes that own
 * an object at +0x460 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016CA608_H
#define TLG_GAME_OBJECT016CA608_H

#include "tlg_game_object016d3ef8.h"
#include "tlg_game_object016d6b08.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived name: the object at +0x460 of the classes below, deleted by the
 * destructors of the classes derived from them through its virtual deleting
 * destructor (slot 1 of its vtable, skipped for null); not traced beyond it */
class Owned013e4200 /* derived name */
{
  public:
    virtual ~Owned013e4200();
};

/* derived names: one of the four elements at +0xd0 of the class below,
 * 0xd0 bytes, as its constructor leaves them (FUN_013e2990): the int at
 * +0x8c is stored before the 32 bytes at +0x60 are cleared, then the
 * vectors from +0xa0 (each reads the unit's VECTOR_W again); not traced */
struct Element016ca608 { /* derived name */

    Element016ca608()
        : unknown0(_mm_setzero_ps()), unknown10(VECTOR_W.v), unknown40(_mm_setzero_ps()),
          unknown50(0), unknown54(1.0f), unknown58(1), unknown8c(0)
    {
        memset(unknown60, 0, sizeof(unknown60));
        unknowna0 = VECTOR_W.v;
        unknownb0 = VECTOR_W.v;
        unknownc0 = 1.0f;
    }

    Vec4 unknown0;  /* +0x0 */
    Vec4 unknown10; /* +0x10 */
    u8 unknown20[0x20];
    Vec4 unknown40;  /* +0x40 */
    int unknown50;   /* +0x50 */
    float unknown54; /* +0x54 */
    int unknown58;   /* +0x58 */
    u8 unknown5c[0x4];
    u8 unknown60[0x20]; /* +0x60: zero from the constructor */
    u8 unknown80[0xc];
    int unknown8c; /* +0x8c */
    u8 unknown90[0x10];
    Vec4 unknowna0;  /* +0xa0 */
    Vec4 unknownb0;  /* +0xb0 */
    float unknownc0; /* +0xc0 */
};

/* derived names: the object at +0x4f8 of the class below, its vtable at
 * 0x16c0010 (config/vtables.derived.base.txt; slots FUN_001af750,
 * FUN_00021a00, FUN_00fb3fb0, FUN_001af750), the model at +0x8; not traced */
class Object016c0010 /* derived name */
{
  public:
    explicit Object016c0010(Object016bfea0 *model) : model(model) {}

    virtual void FUN_001af750(); /* slot 0; not traced */
    virtual void FUN_00021a00(); /* slot 1; not traced */
    virtual void FUN_00fb3fb0(); /* slot 2; not traced */

  private:
    Object016bfea0 *model; /* +0x8 */
};

/* derived names: the class whose destructor is FUN_013e4200 (its row named
 * for it, D15), the one that stores the vtable at 0x16ca608
 * (config/vtables.derived.base.txt), derived from Object016d3ef8: the
 * destructor gives back the blocks of the arrays at +0x538, +0x520, +0x4a0,
 * +0x488, +0x470, +0xa8, +0x90 and +0x78 and runs the base's. Slot 2
 * (FUN_013e2050, leaf_013e2050.cpp) is the base's slot 2, then the vector at
 * +0x510 cleared; the classes of 0x16ca660, 0x16ca6b8 and 0x16ca710 derived
 * from it keep it, and each of their destructors deletes the object at
 * +0x460. The rest is not traced. */
class Object016ca608 : public Object016d3ef8 /* derived name */
{
  public:
    /* FUN_013e2990 (func_00fba4b0.cpp, the unit whose VECTOR_W it reads and
     * whose entries' resize the base's part calls) */
    Object016ca608(Object016bfea0 *model, FadeOwner00fba4b0 *owner, const Name &name,
                   void *unknown50);

    virtual ~Object016ca608();
    virtual void slot2(); /* derived name */

    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78: the elements not traced */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x10];
    Element016ca608 elements[4]; /* +0xd0 */
    int count410;                /* +0x410: 4 from the constructor */
    u8 unknown414[0x1c];
    u8 unknown430[0x20]; /* +0x430: zero from the constructor */
    u8 unknown450[0x10];
    Owned013e4200 *unknown460; /* +0x460: deleted by the derived classes' destructors */
    u8 unknown468[0x8];
    Array01343a80<u8> array470; /* +0x470 */
    Array01343a80<u8> array488; /* +0x488 */
    Array01343a80<u8> array4a0; /* +0x4a0 */
    u8 unknown4b8[0x20];
    int triangles[2][3]; /* +0x4d8: the corners of its two triangles (FUN_01246b00) */
    int count4f0;        /* +0x4f0: 4 from the constructor */
    u8 unknown4f4[0x4];
    Object016c0010 member4f8; /* +0x4f8 */
    u8 unknown508[0x8];
    Vec4 unknown510;            /* +0x510: cleared by slot 2 */
    Array01343a80<u8> array520; /* +0x520 */
    Array01343a80<u32> corners; /* +0x538: the triangles' again (FUN_01246b00) */
};

/* derived names: the same form over Object016d6b08: the class that stores
 * the vtable at 0x16caa98 (config/vtables.derived.base.txt: FUN_0122be10
 * and its destructor FUN_0147ec30, whose row is named for it, D15), the
 * same bytes as FUN_013e4200's but for the addresses: the blocks of the
 * same eight arrays given back, then the base's destructor; slot 2
 * FUN_0147d7c0 (leaf_0147d7c0.cpp) */
class Object016caa98 : public Object016d6b08 /* derived name */
{
  public:
    virtual ~Object016caa98();
    virtual void slot2(); /* derived name */

    u8 unknown70[0x8];
    Array01343a80<u8> array78; /* +0x78: the elements not traced */
    Array01343a80<u8> array90; /* +0x90 */
    Array01343a80<u8> arraya8; /* +0xa8 */
    u8 unknownc0[0x10];
    Element016ca608 elements[4]; /* +0xd0 */
    int count410;                /* +0x410 */
    u8 unknown414[0x1c];
    u8 unknown430[0x30];
    Owned013e4200 *unknown460; /* +0x460: deleted by the derived classes' destructors */
    u8 unknown468[0x8];
    Array01343a80<u8> array470; /* +0x470 */
    Array01343a80<u8> array488; /* +0x488 */
    Array01343a80<u8> array4a0; /* +0x4a0 */
    u8 unknown4b8[0x20];
    int triangles[2][3]; /* +0x4d8: the corners of its two triangles (FUN_01246b00) */
    int count4f0;        /* +0x4f0 */
    u8 unknown4f4[0x4];
    Object016c0010 member4f8; /* +0x4f8 */
    u8 unknown508[0x8];
    Vec4 unknown510;            /* +0x510: cleared by slot 2 */
    Array01343a80<u8> array520; /* +0x520 */
    Array01343a80<u32> corners; /* +0x538: the triangles' again (FUN_01246b00) */
};

#endif
