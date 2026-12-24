/* src/include/tlg_game_object016c1a48.h: the class whose vtable is at
 * 0x016c1a48 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1A48_H
#define TLG_GAME_OBJECT016C1A48_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0143e060.h"
#include "tlg_game_vector.h"

/* derived names: an entry of Member016d65a8: two pointers and an int
 * cleared, two ints -1 (FUN_011bd1d0 from 0x11be009) */
struct Entry016d65a8 { /* derived name */

    Entry016d65a8() : unknown0(0), unknown8(0), unknown10(0), unknown14(-1), unknown18(-1) {}

    void *unknown0; /* +0x0 */
    void *unknown8; /* +0x8 */
    int unknown10;  /* +0x10 */
    int unknown14;  /* +0x14: -1 */
    int unknown18;  /* +0x18: -1 */
};

/* derived names: the 0x210-byte members at +0xc40 and +0xe50 of
 * Object016c1a48: a class over Object016d65a8 that adds no slot, its vtable
 * that class's constant (FUN_011bd1d0 calls FUN_01467d60 on each, then
 * stores 0x16d65b8 again and sets the fields from +0x160 to +0x20c: zero and
 * -1; Track016d5668's form, tlg_game_object016c1280.h). Its own fields have
 * no destructor. */
class Member016d65a8 : public Object016d65a8 /* derived name */
{
  public:
    Member016d65a8()
        : unknown160(0), unknown1e8(0), unknown1f0(0), unknown1f8(0), unknown1fc(-1), unknown200(0),
          unknown208(0)
    {
    }

  private:
    void *unknown160;         /* +0x160 */
    Entry016d65a8 entries[4]; /* +0x168 */
    void *unknown1e8;         /* +0x1e8 */
    void *unknown1f0;         /* +0x1f0 */
    int unknown1f8;           /* +0x1f8 */
    int unknown1fc;           /* +0x1fc: -1 */
    int unknown200;           /* +0x200 */
    void *unknown208;         /* +0x208 */
};

/* derived names: the members at +0x640 and +0x7c0 of Object016c1a48: a
 * class over Object016d6618 that adds no slot (its vtable 0x16d6618's
 * constant, merged): every frame set three frames long (FUN_014677a0),
 * three records, the fields after its part cleared and a vector set
 * (Track016d5bf0's form, tlg_game_object016c15c0.h) */
class Track016d6618 : public Object016d6618 /* derived name */
{
  public:
    Track016d6618()
        : unknown128(), unknown138(0), unknown140(), unknown160(0), unknown170(_mm_setzero_ps())
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_014677a0(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        recordsc8.resize(3);
        unknown170 = Vector4(0.335f, 0.345f, 0.0f, 1.0f).v;
    }

  private:
    u8 unknown120[0x8];
    void *unknown128[2]; /* +0x128 */
    int unknown138;      /* +0x138 */
    void *unknown140[4]; /* +0x140 */
    int unknown160;      /* +0x160 */
    Vec4 unknown170;     /* +0x170: (0.335, 0.345, 0, 1) */
};

/* derived names: the members at +0x940 and +0xac0 of Object016c1a48: the
 * same over Object016d6668 (its vtable 0x16d6668's constant, merged), three
 * frame entries, the vector (0.4, 0.35, 0, 1) */
class Track016d6668 : public Object016d6668 /* derived name */
{
  public:
    Track016d6668()
        : unknown128(), unknown138(0), unknown140(), unknown160(0), unknown170(_mm_setzero_ps())
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_014677a0(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        entries.resize(3);
        unknown170 = Vector4(0.4f, 0.35f, 0.0f, 1.0f).v;
    }

  private:
    u8 unknown11c[0xc];
    void *unknown128[2]; /* +0x128 */
    int unknown138;      /* +0x138 */
    void *unknown140[4]; /* +0x140 */
    int unknown160;      /* +0x160 */
    Vec4 unknown170;     /* +0x170: (0.4, 0.35, 0, 1) */
};

/* derived names: the class whose vtable is at 0x16d6548 (four slots; stored
 * only by FUN_011bd1d0, at +0x300 of Object016c1a48, before the vtable of
 * Object016d6578 over it): Object016d5b30's fields and constructor
 * (tlg_game_object016c15c0.h). The slots and fields are not traced. */
class Object016d6548 /* derived name */
{
  public:
    Object016d6548()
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

/* derived names: the class whose vtable is at 0x16d6578 (four slots), over
 * Object016d6548: the member at +0x300 of Object016c1a48: two ints, four
 * pointers, two ints, then four ids made -1 with four frames reset (the
 * constructor's body, FUN_011bd1d0 from 0x11bd56a). The slots are not
 * traced. */
class Object016d6578 : public Object016d6548 /* derived name */
{
  public:
    Object016d6578() : unknown70(0), unknown74(0), unknown98(0), unknown9c(0)
    {
        for (int i = 0; i < 4; ++i)
            unknown78[i] = 0;
        for (int i = 0; i < 4; ++i) {
            ids[i] = -1;
            frames[i].unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
            frames[i].resetSecond();
        }
    }

    virtual void slot0(); /* derived name; not traced */

  private:
    int unknown70;           /* +0x70 */
    int unknown74;           /* +0x74 */
    void *unknown78[4];      /* +0x78 */
    int unknown98;           /* +0x98 */
    int unknown9c;           /* +0x9c */
    int ids[4];              /* +0xa0: -1 */
    Frame016c1128 frames[4]; /* +0xb0 */
};

/* derived names: the class whose vtable is at 0x016c1a48
 * (config/vtables.derived.base.txt, stored by FUN_011bd1d0), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_011be310 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_011b8bc0 takes the
 * first type of the pair at 0x5ad6398. The fields are traced where
 * FUN_011c9220 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, and seven
 * track members from +0x430 (tlg_game_object0143e060.h). */
class Object016c1a48 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1a48();

    /* FUN_011bd1d0 (func_011c9570.cpp): the two bases, the tuning values,
     * every member built in order, then the flags, the Name from a string
     * and the pointers after it (Object016c15c0's constructor's form) */
    Object016c1a48(const Name &name);

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; zero */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0[5]; /* +0x1c0: zero from the constructor */
    Vector4 point1e0;  /* +0x1e0: (0.1, -0.4, 0.375, 1) */
    float unknown1f0;  /* +0x1f0: 1.4 */
    u8 unknown1f4[0xc];
    float unknown200[13]; /* +0x200: tuning values, not traced */
    Vector4 point240;     /* +0x240: (-0.022, -0.45, 0.56, 1) */
    Vector4 unknown250;   /* +0x250: (1.5, 8, 30.5, 0.065) */
    float unknown260;     /* +0x260: 1.0 */
    Vector4 point270;     /* +0x270: (0, -0.5, 0, 1) */
    float unknown280;     /* +0x280: 1.15 */
    Vector4 point290;     /* +0x290: (0, -0.5, 0, 1) */
    float unknown2a0;     /* +0x2a0: 0.96 */
    float unknown2a4;     /* +0x2a4: 1.0 */
    float unknown2a8;     /* +0x2a8: 1.4 */
    Name name2ac;         /* +0x2ac: set by the constructor, released by the destructor */
    bool unknown2b0;      /* +0x2b0: false from the constructor */
    int unknown2b4;       /* +0x2b4: -1 from the constructor */
    int unknown2b8;       /* +0x2b8: -1 from the constructor */
    int active2bc;        /* +0x2bc: cleared by the destructor where it is set */
    int unknown2c0;       /* +0x2c0: zero from the constructor */

  public:
    Registry00f516f0 *registry; /* +0x2c8: the array this object is entered in, or null */

  private:
    void *unknown2d0;                       /* +0x2d0: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x2d8: a counted reference */
    void *unknown2e0;                       /* +0x2e0: null from the constructor */
    void *unknown2e8;                       /* +0x2e8: null from the constructor */
    /* +0x2f0: not traced; the constructor leaves it (the part's vtable is stored at +0x300: 0x11bd47c) */
    u8 unknown2f0[0x10];
    Object016d6578 part300;      /* +0x300 */
    Whole016d65f0 track430;      /* +0x430 */
    Track016d6618 track640;      /* +0x640: destroyed by FUN_01468170 */
    Track016d6618 track7c0;      /* +0x7c0: destroyed by FUN_01468170 */
    Track016d6668 track940;      /* +0x940: destroyed by FUN_01467f40 */
    Track016d6668 trackac0;      /* +0xac0: destroyed by FUN_01467f40 */
    Member016d65a8 tracksc40[2]; /* +0xc40 */
    /* +0x1060: the elements not traced; to the registered 0x10c0 bytes ("condorA_revisePose_Instance") */
    Array01343a80<u8> arrays1060[4];
};

#endif
