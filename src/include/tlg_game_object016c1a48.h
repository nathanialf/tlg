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
 * cleared, an int -1 and one cleared (one qword 0xffffffff in FUN_011bd1d0:
 * 0x11bdff5, 0x11be019) */
struct Entry016d65a8 { /* derived name */

    Entry016d65a8() : unknown0(0), unknown8(0), unknown10(0), unknown14(-1), unknown18(0) {}

    void *unknown0; /* +0x0 */
    void *unknown8; /* +0x8 */
    int unknown10;  /* +0x10 */
    int unknown14;  /* +0x14: -1 */
    int unknown18;  /* +0x18: 0 */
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
    Member016d65a8() : unknown160(0), unknown208(0.0f) {}

  private:
    void *unknown160;         /* +0x160 */
    Entry016d65a8 entries[5]; /* +0x168: +0x204 is the last one's tail padding, not stored */
    /* +0x208: one dword behind two that are not joined (0x11be081 to 0x11be095, 0x11be127 to
     * 0x11be13b): a float, inferred from the stores, no reader found */
    float unknown208;
};

/* derived names: the four fields at +0x128 of Track016d6618 and Track016d6668, a record with a
 * constructor of its own: its 20 bytes are one clear that keeps its place ahead of the vector at
 * +0x170, where the fields behind it are cleared last (0x11bdda9, 0x11bddbb, 0x11bddc7; the same at
 * 0x11bde3d, 0x11bded8, 0x11bdf6c). The record is inferred from that order, its fields read in
 * FUN_01469880 and FUN_0146b990. */
struct Drive016d6618 { /* derived name */

    Drive016d6618() : table(0), scaled(0.0f), unknownc(0.0f), unknown10(0.0f) {}

    void *table;     /* +0x0: floats, and a factor at its +0x60 (0x14698ad, 0x146b9be) */
    float scaled;    /* +0x8: an entry of the table times the factor (0x14698c9, 0x146b9da) */
    float unknownc;  /* +0xc (0x1469902, 0x146ba13) */
    float unknown10; /* +0x10 (0x146990d, 0x146ba1e) */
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
        : unknown140(0.0f, 0.0f, 0.0f, 0.0f), unknown150(0.0f, 0.0f, 0.0f, 0.0f), unknown160(0.0f),
          unknown170(_mm_setzero_ps())
    {
        /* one qword store behind the clears (0x11bddd9): the 2 first, else the clears stand between
         * the two; inferred from the bytes */
        unknownc4 = 2;
        unknownc0 = 0;
        FUN_014677a0(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x11bddfb) */
        recordsc8.resize(3);
        unknown170 = Vector4(0.335f, 0.345f, 0.0f, 1.0f).v;
    }

  private:
    u8 unknown120[0x8];
    Drive016d6618 drive128; /* +0x128 */
    Float4A
        unknown140; /* +0x140: written lane by lane or by one aligned store (0x146a7b9, 0x146a7e1) */
    Vector4Loop unknown150; /* +0x150: a point of Object016c1a48, copied whole (0x11c5fc9) */
    float unknown160;       /* +0x160: the float behind that point (0x11c5fd2) */
    Vec4 unknown170;        /* +0x170: (0.335, 0.345, 0, 1) */
};

/* derived names: the members at +0x940 and +0xac0 of Object016c1a48: the
 * same over Object016d6668 (its vtable 0x16d6668's constant, merged), three
 * frame entries, the vector (0.4, 0.35, 0, 1) */
class Track016d6668 : public Object016d6668 /* derived name */
{
  public:
    Track016d6668()
        : unknown140(0.0f, 0.0f, 0.0f, 0.0f), unknown150(0.0f, 0.0f, 0.0f, 0.0f), unknown160(0.0f),
          unknown170(_mm_setzero_ps())
    {
        /* one qword store behind the clears (0x11bdf08): the 2 first, else the clears stand between
         * the two; inferred from the bytes */
        unknownc4 = 2;
        unknownc0 = 0;
        FUN_014677a0(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x11bdf2a) */
        entries.resize(3);
        unknown170 = Vector4(0.4f, 0.35f, 0.0f, 1.0f).v;
    }

  private:
    u8 unknown11c[0xc];
    Drive016d6618 drive128; /* +0x128 */
    Float4A
        unknown140; /* +0x140: written lane by lane or by one aligned store (0x146c6ad, 0x146c6d1) */
    Vector4Loop unknown150; /* +0x150: a point of Object016c1a48, copied whole (0x11c607b) */
    float unknown160;       /* +0x160: the float behind that point (0x11c6084) */
    Vec4 unknown170;        /* +0x170: (0.4, 0.35, 0, 1) */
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

/* derived names: the last members of Object016c1a48 as a class of their own, INFERRED: FUN_011be310
 * holds the destructor of Member016d65a8 in line twice, straight-line (0x11be591 and 0x11be805). The
 * inliner gives two copies only where the array's loop has one call of it and is unrolled before the
 * holder takes it in: a destructor between the two, this class's. Object016c1280's pair at +0x1140
 * has the same two copies (0x107a5c5, 0x107a845). */
struct Tail016c1a48 {          /* derived name */
    Member016d65a8 members[2]; /* +0x0 */
    /* +0x420: four arrays released last first, the elements not traced */
    Array01343a80<u8> array420;
    Array01343a80<u8> array438;
    Array01343a80<u8> array450;
    Array01343a80<u8> array468;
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
    /* the points: 16-byte aligned (FUN_011c30b0 copies the first four whole by `vmovaps`: 0x11c5f65,
     * 0x11c5f89, 0x11c6018, 0x11c603b), their stores with a float's alignment (`vmovups` at 0x11bd3a5,
     * 0x11bd401, 0x11bd42b, 0x11bd43d): Vector4Loop. +0x200 mirrors +0x1e0 in z and +0x220 mirrors +0x240,
     * a float behind each (0x11c5fa2, 0x11c5fb2, 0x11c6054, 0x11c6064); no reader of +0x270 and +0x290 was
     * found: their type is inferred from the stores */
    Vector4Loop point1e0; /* +0x1e0: (0.1, -0.4, 0.375, 1) */
    float unknown1f0;     /* +0x1f0: 1.4 */
    Vector4Loop point200; /* +0x200: (0.1, -0.4, -0.375, 1) */
    float unknown210[4];  /* +0x210: 1.4, 6, 24, 0.085 */
    Vector4Loop point220; /* +0x220: (-0.022, -0.45, -0.56, 1) */
    float unknown230;     /* +0x230: 1.5 */
    Vector4Loop point240; /* +0x240: (-0.022, -0.45, 0.56, 1) */
    float unknown250[4];  /* +0x250: 1.5, 8, 30.5, 0.065 */
    float unknown260;     /* +0x260: 1.0 */
    Vector4Loop point270; /* +0x270: (0, -0.5, 0, 1) */
    float unknown280;     /* +0x280: 1.15 */
    Vector4Loop point290; /* +0x290: (0, -0.5, 0, 1) */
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
    Object016d6578 part300; /* +0x300 */
    Whole016d65f0 track430; /* +0x430 */
    /* two arrays of two: the destructor forms the array's address ahead of the call on the last element
     * and keeps it for the first (0x11bea75 to 0x11bea88, 0x11bea90 to 0x11beaa3) */
    Track016d6618 tracks640[2]; /* +0x640: destroyed by FUN_01468170 */
    Track016d6668 tracks940[2]; /* +0x940: destroyed by FUN_01467f40 */
    /* +0xc40: to the registered 0x10c0 bytes ("condorA_revisePose_Instance") */
    Tail016c1a48 tailc40;
};

#endif
