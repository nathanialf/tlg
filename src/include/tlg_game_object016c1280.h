/* src/include/tlg_game_object016c1280.h: the class whose vtable is at
 * 0x016c1280 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1280_H
#define TLG_GAME_OBJECT016C1280_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object016d4d28.h"

/* derived names: four floats its constructor makes the unit's VECTOR_W, one
 * aligned store (the elements of Pose013fa9b0's first array, whose lanes
 * FUN_013fa9b0 then sets to zero) */
struct UnitVector013fa9b0 { /* derived name */

    UnitVector013fa9b0()
    {
        _mm_store_ps(&v.x, VECTOR_W.v);
    }

    Float4A v;
};

/* derived names: the 0xc0-byte record Object016d5638 holds seven of, built
 * by FUN_013fa9b0 (func_0108cf60.cpp, whose VECTOR_W it reads and whose
 * Object016c1280 constructor calls it seven times): seven vectors the unit's
 * VECTOR_W, the fourth a rotation built from a copy (two 64-bit loads, four 32-bit
 * stores), then 25 vectors made zero and 25 weights of 1/30; the blocks at
 * +0x78 and +0x90 released by the holder's destructor */
struct Pose013fa9b0 { /* derived name */

    Pose013fa9b0(); /* FUN_013fa9b0 (func_0108cf60.cpp) */

    /* the vectors made zero and the weights 1/30, from the first: a member
     * of its own (its reads address the arrays from the pose, `mov rdx,
     * [rbx+0x78]` at 0x13fabf0, where the constructor's resizes hold their
     * address in a register, 0x13faace), in line for each of the seven
     * poses at 0x107dfbd..0x107e18c in FUN_0107b510 */
    void clear() /* derived name */
    {
        unknowna8 = 0;
        for (int i = 0; i < 25; ++i) {
            vectors[i].v.set(0.0f, 0.0f, 0.0f, 0.0f);
            weights[i] = 1.0f / 30.0f;
        }
    }

    Vec4 unknown0;                             /* +0x0 */
    Vec4 unknown10;                            /* +0x10 */
    Vec4 unknown20;                            /* +0x20 */
    Quaternion unknown30;                      /* +0x30 */
    Vec4 unknown40;                            /* +0x40 */
    Vec4 unknown50;                            /* +0x50 */
    Vec4 unknown60;                            /* +0x60 */
    int unknown70;                             /* +0x70 */
    Array01343a80<UnitVector013fa9b0> vectors; /* +0x78: 25, zero */
    Array01343a80<float> weights;              /* +0x90: 25, 1/30 */
    int unknowna8;                             /* +0xa8 */
    int unknownac;                             /* +0xac */
    void *unknownb0;                           /* +0xb0 */
    int unknownb8;                             /* +0xb8 */
};

/* derived names: the class whose vtable is at 0x16d5608 (four slots; stored
 * only by FUN_01078df0, at +0x230 of Object016c1280, before the vtable of
 * Object016d5638 over it). The slots and fields are not traced. */
class Object016d5608 /* derived name */
{
  public:
    Object016d5608()
        : unknown8(0), unknown10(0), unknown18(0), unknown40(), unknown60(0), unknown68(0.75f),
          unknown6c(0)
    {
    }

    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */

  protected:
    void *unknown8;        /* +0x8 */
    void *unknown10;       /* +0x10 */
    int unknown18;         /* +0x18 */
    Frame016c1128 frame20; /* +0x20 */
    void *unknown40[4];    /* +0x40 */
    void *unknown60;       /* +0x60 */
    float unknown68;       /* +0x68: 0.75 */
    int unknown6c;         /* +0x6c */
};

/* derived names: the class whose vtable is at 0x16d5638 (four slots), over
 * Object016d5608: the member at +0x230 of Object016c1280. The slots are not
 * traced. */
class Object016d5638 : public Object016d5608 /* derived name */
{
  public:
    Object016d5638() : unknown70(0), unknown78(0), unknown80(0), unknown8c(0) {}

    virtual void slot0(); /* derived name; not traced */

  private:
    void *unknown70; /* +0x70 */
    void *unknown78; /* +0x78 */
    void *unknown80; /* +0x80 */
    int unknown88;   /* +0x88: not set by the constructor */
    int unknown8c;   /* +0x8c */
};

/* derived names: the member at +0x2c0 of Object016c1280: two frame sets of
 * func_0108cf60.cpp, each with two frames (as Rig010f2e40,
 * tlg_game_object016c15c0.h), each set made by a call of its constructor
 * FUN_013fa8d0 (0x1079067, 0x10790a7) and its block released by the holder's
 * destructor. Inferred: that the four stand in one class; what follows them is
 * the holder's own, addressed from the holder at every use (0x107d6ce,
 * 0x107df9b, 0x107dfad) */
struct Rig01078df0 {           /* derived name */
    FrameSet0108cf60 set0;     /* +0x0 */
    Frame016c1128 frames20[2]; /* +0x20 */
    FrameSet0108cf60 set60;    /* +0x60 */
    Frame016c1128 frames80[2]; /* +0x80 */
};

/* derived names: the member at +0x8d0 of Object016c1280: a value and the one
 * before it, stepped by FUN_0108d770 through the addresses of both (0x107f23b,
 * 0x107f243, 0x107f2f5) and cleared together ahead of a new run (0x107dfc5,
 * 0x107dfd1), as FUN_0109ddf0 steps the pair at +0x3a0 of another holder
 * (0x108fc4a, 0x108fc51). Inferred: that the two are one class; the holder
 * clears them by two dword stores (0x107914b, 0x1079155), where two floats of
 * its own beside +0x8d8 give one qword store */
struct SteppedValue01078df0 { /* derived name */

    SteppedValue01078df0() : value(0.0f), previous(0.0f) {}

    float value;    /* +0x0 */
    float previous; /* +0x4 */
};

/* derived names: the member at +0x8e0 of Object016c1280: a class over
 * Object016d56b0 that adds no slot, its vtable the same constant, merged by
 * the link stage (FUN_01078df0 stores 0x16d56c0 twice, 0x1079179 and
 * 0x1079466): three pointers cleared (one memset of the array, before the
 * body), then the two ints made 0 and 2 (one 64-bit store) */
class Track016d56b0 : public Object016d56b0 /* derived name */
{
  public:
    Track016d56b0() : unknown128()
    {
        unknown9c = 0;
        unknowna0 = 2;
    }

  private:
    void *unknown128[3]; /* +0x128: null from the constructor */
};

/* derived names: the member at +0xa20 of Object016c1280: a class over
 * Part016d56e8 with a pointer cleared (FUN_01078df0 stores 0x16d56f8 a third
 * time at 0x1079a7d) */
class Track016d56e8 : public Part016d56e8 /* derived name */
{
  public:
    Track016d56e8() : unknown198(0) {}

  private:
    void *unknown198; /* +0x198 */
};

/* derived names: the members at +0xbc0 and +0xd20 of Object016c1280: a class
 * over Object016d5710 that adds no slot (its vtable 0x16d5710's constant,
 * merged): every frame set four frames long (FUN_013fae50), three records,
 * five angles of 90 and five of 180 */
class Track016d5710 : public Object016d5710 /* derived name */
{
  public:
    Track016d5710() : unknown128(0), unknown130(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_013fae50(reinterpret_cast<FramePoser013fccf0 *>(this), 4);
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x1079aeb, 0x1079b74) */
        recordsc8.resize(3);
        /* one loop: the fourth 180 is stored ahead of the eight lanes and
         * the fifth behind them (0x1079b0a to 0x1079b1f, 0x1079b93 to
         * 0x1079ba8) */
        for (int i = 0; i < 5; ++i) {
            unknown134[i] = 90.0f;
            unknown148[i] = 180.0f;
        }
    }

  private:
    u8 unknown120[0x8];
    void *unknown128;    /* +0x128 */
    int unknown130;      /* +0x130 */
    float unknown134[5]; /* +0x134: 90 */
    float unknown148[5]; /* +0x148: 180 */
};

/* derived names: the members at +0xe80 and +0xfe0 of Object016c1280: the
 * same over Object016d5760 (its vtable 0x16d5760's constant, merged), three
 * frame entries */
class Track016d5760 : public Object016d5760 /* derived name */
{
  public:
    Track016d5760() : unknown128(0), unknown130(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_013fae50(reinterpret_cast<FramePoser013fccf0 *>(this), 4);
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x1079c04, 0x1079c9d) */
        entries.resize(3);
        for (int i = 0; i < 5; ++i) {
            unknown134[i] = 90.0f;
            unknown148[i] = 180.0f;
        }
    }

  private:
    /* +0x11c, +0x120: the part's twist limits (Object016d5760) */
    void *unknown128;    /* +0x128 */
    int unknown130;      /* +0x130 */
    float unknown134[5]; /* +0x134: 90 */
    float unknown148[5]; /* +0x148: 180 */
};

/* derived names: the member at +0x1420 of Object016c1280: a class over
 * Object016d57d0 that adds no slot (its vtable 0x16d57d0's constant, merged;
 * FUN_01078df0 stores 0x16d57e0 twice): two pointers cleared and an index
 * made -1 */
class Track016d57d0 : public Object016d57d0 /* derived name */
{
  public:
    Track016d57d0() : unknown190(0), unknown1a0(0), unknown1a8(-1) {}

  private:
    void *unknown190; /* +0x190 */
    u8 unknown198[0x8];
    void *unknown1a0; /* +0x1a0 */
    int unknown1a8;   /* +0x1a8: -1 */
};

/* derived names: the frame set at +0x15d0 of Object016c1280: func_00fda5c0.cpp's
 * (its constructor FUN_013e72e0 called), then made one frame long */
struct FrameSet01078df0 : FrameSet00fda5c0 { /* derived name */

    FrameSet01078df0()
    {
        /* the test of the block's tag kept (ownerOfBlock(), tlg_game_block.h): 0x107a01e */
        frames.resize(1);
    }
};

/* derived names: the member at +0x1140 and +0x12b0 of Object016c1280: a
 * class over Object016d5668 that adds no slot, only a pointer at +0x160 that
 * FUN_01078df0 clears after storing the vtable again (0x1079d2b, 0x1079d32;
 * the same constant, merged by the link stage). In the destructor its store
 * is dead before the part's. */
class Track016d5668 : public Object016d5668 /* derived name */
{
  public:
    Track016d5668() : unknown160(0) {}

  private:
    void *unknown160; /* +0x160: null from the constructor */
};

/* derived names: the last members of Object016c1280 as a class of their own, INFERRED: FUN_0107a1c0
 * holds the destructor of Track016d5668 in line twice, straight-line (0x107a5c5 and 0x107a845), as
 * FUN_011be310 holds the pair of Tail016c1a48 (tlg_game_object016c1a48.h). Measured: with
 * the four members in the holder, or only the first two of them here, the pair is one loop; with
 * the four here the function is the base's. That no member ahead of the pair belongs here is not
 * proved. The members are other types than that class's: the two are two classes. */
struct Tail016c1280 {           /* derived name */
    Track016d5668 tracks[2];    /* +0x0 */
    Track016d57d0 track2e0;     /* +0x2e0 */
    FrameSet01078df0 set490;    /* +0x490 */
    Array01343a80<u8> array4a8; /* +0x4a8: the elements not traced */
};

/* derived names: the class whose vtable is at 0x016c1280
 * (config/vtables.derived.base.txt, stored by FUN_01078df0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0107a1c0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01078c90 takes the
 * first type of the pair at 0x5ad0be8. The fields are traced where
 * FUN_01085350 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, then the
 * track members of tlg_game_object016d4d28.h from +0x8e0. */
class Object016c1280 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1280();

    /* FUN_01078df0 (func_0108cf60.cpp): the two bases, the fields after
     * the part cleared and four factors, every member built in order, then
     * the flags, the Name from a string and the pointers after it (the form
     * of FUN_01047db0) */
    Object016c1280(const Name &name);

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; zero */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;   /* +0x1c0: zero from the constructor */
    int unknown1c4;   /* +0x1c4: zero from the constructor */
    int unknown1c8;   /* +0x1c8: zero from the constructor */
    float unknown1cc; /* +0x1cc: 8 */
    float unknown1d0; /* +0x1d0: 24 */
    float unknown1d4; /* +0x1d4: 0.25 */
    float unknown1d8; /* +0x1d8: 0.35 */
    Name name1dc;     /* +0x1dc: set by the constructor, released by the destructor */
    bool unknown1e0;  /* +0x1e0: false from the constructor */
    int unknown1e4;   /* +0x1e4: -1 from the constructor */
    int unknown1e8;   /* +0x1e8: -1 from the constructor */
    int active1ec;    /* +0x1ec: cleared by the destructor where it is set */
    int unknown1f0;   /* +0x1f0: zero from the constructor */

  public:
    Registry00f516f0 *registry; /* +0x1f8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x200: the object whose slot 5 made it (FUN_01084fb0) */
    /* +0x208: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_01084fb0); not traced */
    void FUN_0107b510(Context016b4560 *context); /* derived name */

  private:
    void *unknown210; /* +0x210: null from the constructor */
    void *unknown218; /* +0x218: null from the constructor */
    u8 unknown220[0x10];
    Object016d5638 part230;          /* +0x230 */
    Rig01078df0 rig2c0;              /* +0x2c0 */
    void *unknown380;                /* +0x380: null from the constructor (0x10790e7) */
    Pose013fa9b0 poses390[7];        /* +0x390 */
    SteppedValue01078df0 stepped8d0; /* +0x8d0 */
    float unknown8d8;                /* +0x8d8: a float (0x107f327, 0x107f4be) */
    Track016d56b0 track8e0;          /* +0x8e0 */
    Track016d56e8 tracka20;          /* +0xa20 */
    Track016d5710 trackbc0;          /* +0xbc0: destroyed by FUN_013fb820 */
    Track016d5710 trackd20;          /* +0xd20: destroyed by FUN_013fb820 */
    Track016d5760 tracke80;          /* +0xe80: destroyed by FUN_013fb5f0 */
    Track016d5760 trackfe0;          /* +0xfe0: destroyed by FUN_013fb5f0 */
    Tail016c1280 tail1140;           /* +0x1140 */
};

#endif
