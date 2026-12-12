/* src/include/tlg_game_object01439e30.h: the two 0x150-byte members whose
 * destructors are 0x1439e30 and 0x1491e40, and the 0x500-byte members their
 * holders keep before them (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT01439E30_H
#define TLG_GAME_OBJECT01439E30_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_object016d7eb0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

struct FadeModel013d4610; /* tlg_game_fade013d2490.h */

/* derived names: 0x70 bytes, 16-byte aligned: three pairs of a vector set to
 * zero and one set to the including unit's VECTOR_W, then a pointer cleared, by the
 * default constructor (Element0140d5c0 of func_010ef520.cpp, over its
 * unit's VECTOR_W); the elements of Object016d5eb8's array at +0xc8, sized by
 * FUN_01439d50 (func_0114ccd0.cpp); not traced further. */
struct Element01439d50 { /* derived name */

    Element01439d50()
        : unknown0(_mm_setzero_ps()), unknown10(VECTOR_W.v), unknown20(_mm_setzero_ps()),
          unknown30(VECTOR_W.v), unknown40(_mm_setzero_ps()), unknown50(VECTOR_W.v), unknown60(0)
    {
    }

    Vec4 unknown0;   /* +0x0 */
    Vec4 unknown10;  /* +0x10 */
    Vec4 unknown20;  /* +0x20 */
    Vec4 unknown30;  /* +0x30 */
    Vec4 unknown40;  /* +0x40 */
    Vec4 unknown50;  /* +0x50 */
    void *unknown60; /* +0x60 */
};

/* derived names: the class whose vtable is at 0x16d5e90 (three slots; the
 * row of config/vtables.derived.base.txt names it), the part of
 * Object016d5eb8 that FUN_01439e30 destroys after storing this vtable
 * (0x01439e30 + 0x99): four arrays, at +0x10 and +0x80 of 4-byte values (the
 * constructor FUN_014397e0 sizes them 0x14 bytes for five, aligned 4), at
 * +0x28 of lists of pairs (List013e72e0: the constructor sizes it by
 * FUN_013e71b0) and at +0x40 of 32-byte pairs (0x1439a2c: `vmovaps
 * [rdx+rcx], xmm0; vmovaps [rdx+rcx+0x10], xmm1` over `shl rcx, 5`); the
 * fields of Object016d52c8 (tlg_game_object016d7a28.h).
 * No destructor of its own in the executable. The slots are not traced. */
class Object016d5e90 /* derived name */
{
  public:
    /* in line in FUN_014397e0 with five keys: Object016d52c8's constructor
     * (FUN_013ef390, tlg_game_object016d7a28.h) with the 4-byte arrays and
     * the frames reallocated through the owner their header names (`movzx
     * ecx, byte [rsi-0x10]; cmp ecx, 0xa`); each frame's first vector
     * cleared by a memset (the base's second induction variable for the
     * frames, `add rax, 0x20`, as Object016d7eb0's: cookbook 36020) */
    explicit Object016d5e90(unsigned count) : model(0), count(count)
    {
        values10.resizeOwned(count);
        sets28.resize(count);
        frames40.resizeOwned(count);
        values80.resizeOwned(count);
        for (u8 key = 0; key < count; ++key) {
            values10[key] = 0;
            values80[key] = 0;
            memset(&frames40[key].unknown0, 0, sizeof(Vec4));
            frames40[key].resetSecond();
        }
    }

    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */

  protected:
    FadeModel013d4610 *model; /* +0x8: null from the constructor */
    Array01343a80<u32>
        values10; /* +0x10: 4-byte values, made one for each key (the count at +0x98) */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: made one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60 */
    Array01343a80<u32> values80; /* +0x80: 4-byte values, made one for each key */
    unsigned count;              /* +0x98: the number of keys */
};

/* derived names: the class whose vtable is at 0x16d5eb8 (eight slots), over
 * Object016d5e90: 0x150 bytes (two of them 0x150 apart in the class whose
 * constructor is FUN_01142c80). Its destructor FUN_01439e30 is not virtual
 * (no slot holds it) and is called by the holders' destructors; it
 * releases the block of the array of ints at +0xf0 (FUN_014397e0 sizes it
 * 0x14 bytes for five and clears them) and the block at +0xc8 (an array
 * whose elements are not traced: its allocator's index at +0xd8). */
class Object016d5eb8 : public Object016d5e90 /* derived name */
{
  public:
    /* FUN_014397e0 (func_0114ccd0.cpp, the unit of the VECTOR_W it reads).
     * Not defined yet: it and FUN_01142c80 are the two callers of the
     * elements' resize (FUN_01439d50), so written alone it would be the
     * member's only caller and the link would inline the member into it
     * (cookbook 16982; measured in a module of four units, round 1766B: 1802
     * bytes for 1379 alone, 1378 with a second caller). The body as
     * Object016d6468's constructor (tlg_game_object0143e060.h): five keys,
     * the frame at +0x60 assigned anew, arrayf0 made five and cleared,
     * unknowne8 1, unknowne0 2, elementsc8 made two, unknown110 the floats
     * 0.98, 0.992, 0.25, 0.35, then slot 6 through the vtable. Left with a
     * second caller present: the base forms the addresses of both vectors
     * of the frame at +0x60 before the frames' loop (`lea rax, [rbx+0x70];
     * lea r13, [rbx+0x60]` at 0x1439a00) and stores through them, this
     * build only the second's. */
    Object016d5eb8();

    ~Object016d5eb8();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */

  private:
    int unknown9c;   /* +0x9c: in the base's tail padding; 0 from the constructor */
    int unknowna0;   /* +0xa0: 0 from the constructor */
    int unknowna4;   /* +0xa4: 0 from the constructor */
    int unknowna8;   /* +0xa8: 0 from the constructor */
    int unknownac;   /* +0xac: 0 from the constructor */
    Vec4 unknownb0;  /* +0xb0: VECTOR_W from the constructor */
    void *unknownc0; /* +0xc0: null from the constructor */
    Array01343a80<Element01439d50> elementsc8; /* +0xc8: two from the constructor */
    u64 unknowne0;                             /* +0xe0: 2 from the constructor */
    int unknowne8;                             /* +0xe8: 1 from the constructor */
    u8 unknownec[0x4];
    Array01343a80<int> arrayf0; /* +0xf0: five zeros from the constructor */
    void *unknown108;           /* +0x108: null from the constructor */
    Float4 unknown110;          /* +0x110 */
    u8 unknown120[0x30];
};

/* derived names: the class whose vtable is at 0x16d7dc0 (three slots; the
 * row of config/vtables.derived.base.txt names it), the part of
 * Object016d7de8 that FUN_01491e40 destroys after storing this vtable
 * (0x01491e40 + 0x99): four arrays, at +0x10 and +0x80 of 4-byte values (the
 * constructor FUN_014917f0 sizes them 0x14 bytes for five, aligned 4), at
 * +0x28 of lists of pairs (List013e72e0: the constructor sizes it by
 * FUN_013e71b0) and at +0x40 of 32-byte pairs (0x1439a2c: `vmovaps
 * [rdx+rcx], xmm0; vmovaps [rdx+rcx+0x10], xmm1` over `shl rcx, 5`); the
 * fields of Object016d52c8 (tlg_game_object016d7a28.h).
 * No destructor of its own in the executable. The slots are not traced. */
class Object016d7dc0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */

  private:
    u8 unknown8[0x8];
    Array05943280<u32>
        values10; /* +0x10: 4-byte values, made one for each key (the count at +0x98) */
    Array05943280<List013e72e0<Pair014715d0>> lists28; /* +0x28: tlg_game_object016d7eb0.h */
    Array05943280<Pair014715d0> pairs40;               /* +0x40: made one for each key */
    u8 unknown58[0x28];
    Array05943280<u32> values80; /* +0x80: 4-byte values, made one for each key */
    u8 unknown98[0x8];
};

/* derived names: the class whose vtable is at 0x16d7de8 (eight slots), over
 * Object016d7dc0: 0x150 bytes (two of them 0x150 apart in the class whose
 * constructor is FUN_012e12b0). Its destructor FUN_01491e40 is not virtual
 * (no slot holds it) and is called by the holders' destructors; it
 * releases the block of the array of ints at +0xf0 (FUN_014917f0 sizes it
 * 0x14 bytes for five and clears them) and the block at +0xc8 (an array
 * whose elements are not traced: its allocator's index at +0xd8). */
class Object016d7de8 : public Object016d7dc0 /* derived name */
{
  public:
    ~Object016d7de8();

    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */

  private:
    u8 unknowna0[0x28];
    OwnedBlock05943280 blockc8; /* +0xc8 */
    u8 unknownd0[0x20];
    Array05943280<int> arrayf0; /* +0xf0 */
    u8 unknown108[0x48];
};

/* derived names: the class whose vtable is at 0x16d5e60 (four slots; the
 * row of config/vtables.derived.base.txt names it), the member at +0x240 of
 * the class whose destructor is FUN_011436d0, which holds its destructor
 * inlined (0x011436d0 + 0x181: the vtable stored, the block at +0x170
 * released, then `lea rdi, [r14+0x370]; call 0x134f620` and `lea rdi,
 * [r14+0x358]; call 0x1347230`: the arrays at +0x130 and +0x118). No
 * destructor of its own in the executable. 0x500 bytes to the member after
 * it. Slot 1 (FUN_0143adc0, leaf_0143adc0.cpp) takes two joints' poses
 * from the model, the first as slot 1 of the tracks does (FUN_013e84b0,
 * leaf_013e84b0.cpp: its axes kept too), and clears the state after them;
 * the other slots are not traced. */
class Object016d5e60 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  private:
    FadeModel013d4610 *model; /* +0x8 */
    u8 unknown10[0x8];
    int joint;        /* +0x18 */
    Float4A position; /* +0x20 */
    Float4A rotation; /* +0x30 */
    Float4 axisX;     /* +0x40 */
    Float4 axisY;     /* +0x50 */
    u8 unknown60[0x10];
    int joint70;        /* +0x70: the second joint */
    Float4A position80; /* +0x80 */
    Float4A rotation90; /* +0x90 */
    u8 unknowna0[0x78];
    Object01347230 array118; /* +0x118 */
    Object0134f620 array130; /* +0x130 */
    u32 unknown148;          /* +0x148: cleared by slot 1 (the type not traced) */
    u32 unknown14c;          /* +0x14c: cleared by slot 1 */
    u8 unknown150[0x20];
    OwnedBlock05943280 block170; /* +0x170 */
    u32 unknown178;              /* +0x178: cleared by slot 1 */
    u8 unknown17c[0xc];
    u32 unknown188; /* +0x188: cleared by slot 1 */
    u8 unknown18c[0x114];
    int unknown2a0[4]; /* +0x2a0: -1, -1, 0, 0 after slot 1 */
    u8 unknown2b0[0x250];
};

/* derived names: the class whose vtable is at 0x16d7d90 (four slots; the
 * row of config/vtables.derived.base.txt names it), the member at +0x240 of
 * the class whose destructor is FUN_012e1d00, which holds its destructor
 * inlined (0x012e1d00 + 0x181: the vtable stored, the block at +0x170
 * released, then `lea rdi, [r14+0x370]; call 0x134f620` and `lea rdi,
 * [r14+0x358]; call 0x1347230`: the arrays at +0x130 and +0x118). No
 * destructor of its own in the executable. 0x500 bytes to the member after
 * it. Slot 1 (FUN_01492980, leaf_01492980.cpp) is Object016d5e60's,
 * byte for byte; the other slots are not traced. */
class Object016d7d90 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  private:
    FadeModel013d4610 *model; /* +0x8 */
    u8 unknown10[0x8];
    int joint;        /* +0x18 */
    Float4A position; /* +0x20 */
    Float4A rotation; /* +0x30 */
    Float4 axisX;     /* +0x40 */
    Float4 axisY;     /* +0x50 */
    u8 unknown60[0x10];
    int joint70;        /* +0x70: the second joint */
    Float4A position80; /* +0x80 */
    Float4A rotation90; /* +0x90 */
    u8 unknowna0[0x78];
    Object01347230 array118; /* +0x118 */
    Object0134f620 array130; /* +0x130 */
    u32 unknown148;          /* +0x148: cleared by slot 1 (the type not traced) */
    u32 unknown14c;          /* +0x14c: cleared by slot 1 */
    u8 unknown150[0x20];
    OwnedBlock05943280 block170; /* +0x170 */
    u32 unknown178;              /* +0x178: cleared by slot 1 */
    u8 unknown17c[0xc];
    u32 unknown188; /* +0x188: cleared by slot 1 */
    u8 unknown18c[0x114];
    int unknown2a0[4]; /* +0x2a0: -1, -1, 0, 0 after slot 1 */
    u8 unknown2b0[0x250];
};

#endif
