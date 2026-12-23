/* src/include/tlg_game_object016c15c0.h: the class whose vtable is at
 * 0x016c15c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C15C0_H
#define TLG_GAME_OBJECT016C15C0_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object0140dc00.h"

/* derived names: the class whose vtable is at 0x16d5b30 (four slots; stored
 * only by FUN_010f2e40, at +0x220 of Object016c15c0, before the vtable of
 * Object016d5b60 over it): Object016d5608's fields and constructor
 * (tlg_game_object016c1280.h). The slots and fields are not traced. */
class Object016d5b30 /* derived name */
{
  public:
    Object016d5b30()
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

/* derived names: the class whose vtable is at 0x16d5b60 (four slots), over
 * Object016d5b30: the member at +0x220 of Object016c15c0, one int after its
 * part's fields. The slots are not traced. */
class Object016d5b60 : public Object016d5b30 /* derived name */
{
  public:
    Object016d5b60() : unknown70(0) {}

    virtual void slot0(); /* derived name; not traced */

  private:
    int unknown70; /* +0x70 */
};

/* derived names: the member at +0x2a0 of Object016c15c0: a class over
 * Object016d5b90 that adds no slot (its vtable the same constant, merged by
 * the link stage: FUN_010f2e40 stores 0x16d5ba0 twice, 0x10f3097 and
 * 0x10f3376): three pointers cleared (one memset of the array, before the
 * body), then the two ints made 0 and 2 (one 64-bit store), Track016d56b0's
 * form (tlg_game_object016c1280.h) */
class Track016d5b90 : public Object016d5b90 /* derived name */
{
  public:
    Track016d5b90() : unknown128()
    {
        unknown9c = 0;
        unknowna0 = 2;
    }

  private:
    void *unknown128[3]; /* +0x128: null from the constructor */
};

/* derived names: the member at +0x3e0 of Object016c15c0: a class over
 * Part016d5bc8 (FUN_010f2e40 stores 0x16d5bd8 a third time at 0x10f3991)
 * with a pointer cleared, two frames and a vector made zero */
class Track016d5bc8 : public Part016d5bc8 /* derived name */
{
  public:
    Track016d5bc8() : unknown198(0), unknown1e0(0.0f, 0.0f, 0.0f, 0.0f) {}

  private:
    void *unknown198;       /* +0x198: null from the constructor; set at 0x10f5af4 */
    Frame016c1128 frame1a0; /* +0x1a0: assigned whole (0x10fb4cb, 0x10fb4d8) */
    Frame016c1128 frame1c0; /* +0x1c0: a copy of the first (0x10fb66a, 0x10fb680) */
    Float4A unknown1e0;     /* +0x1e0: zero from the constructor; set lane by lane (0x10fb882) */
};

/* derived names: the members at +0x5d0 and +0x710 of Object016c15c0: a class
 * over Object016d5bf0 that adds no slot (its vtable 0x16d5bf0's constant,
 * merged): every frame set four frames long (FUN_010fefc0), three records,
 * a pointer cleared and a factor of one */
class Track016d5bf0 : public Object016d5bf0 /* derived name */
{
  public:
    Track016d5bf0() : unknown128(0), unknown130(1.0f)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_010fefc0(reinterpret_cast<FramePoser013fccf0 *>(this));
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x10f3a32, 0x10f3a92) */
        recordsc8.resize(3);
    }

  private:
    u8 unknown120[0x8];
    void *unknown128; /* +0x128 */
    float unknown130; /* +0x130: 1.0 */
};

/* derived names: the members at +0x850 and +0x990 of Object016c15c0: the
 * same over Object016d5c40 (its vtable 0x16d5c40's constant, merged), three
 * frame entries */
class Track016d5c40 : public Object016d5c40 /* derived name */
{
  public:
    Track016d5c40() : unknown128(0), unknown130(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_010fefc0(reinterpret_cast<FramePoser013fccf0 *>(this));
        unknowne8 = 2;
        unknowne0 = 3;
        unknowne4 = 0; /* one qword store with the count (0x10f3af9, 0x10f3b59) */
        entries.resize(3);
    }

  private:
    u8 unknown11c[0xc];
    void *unknown128; /* +0x128 */
    int unknown130;   /* +0x130 */
};

/* derived names: the member at +0xaf0 of Object016c15c0: two frame sets of
 * func_010fee00.cpp, each with two frames (Rig01078df0's first fields,
 * tlg_game_object016c1280.h), each set made by a call of its constructor
 * FUN_014162f0 (0x10f3ba9, 0x10f3be9; func_010fee00.cpp) */
struct Rig010f2e40 {           /* derived name */
    FrameSet010fee00 set0;     /* +0x0 */
    Frame016c1128 frames20[2]; /* +0x20 */
    FrameSet010fee00 set60;    /* +0x60 */
    Frame016c1128 frames80[2]; /* +0x80 */
};

/* derived names: the class whose vtable is at 0x016c15c0
 * (config/vtables.derived.base.txt, stored by FUN_010f2e40), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010f3d10 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010f2ce0 takes the
 * first type of the pair at 0x5ad2858. The fields are traced where
 * FUN_010feab0 reads them, where the destructor releases them and where the
 * constructor sets them: the shape of FUN_00fbe380 (leaf_00fbe380.cpp) with
 * this class's offsets, and six track members from +0x2a0
 * (tlg_game_object0140dc00.h). */
class Object016c15c0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c15c0();

    /* FUN_010f2e40 (func_010fee00.cpp): the two bases, every member built in
     * order, then the flags, the Name from a string and the pointers after
     * it (Object016c1280's constructor's form) */
    Object016c15c0(const Name &name);

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; zero */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;  /* +0x1c0: zero from the constructor */
    Name name1c4;    /* +0x1c4: set by the constructor, released by the destructor */
    bool unknown1c8; /* +0x1c8: false from the constructor */
    int unknown1cc;  /* +0x1cc: -1 from the constructor */
    int unknown1d0;  /* +0x1d0: -1 from the constructor */
    int active1d4;   /* +0x1d4: cleared by the destructor where it is set */
    int unknown1d8;  /* +0x1d8: zero from the constructor */
    u8 unknown1dc[0x4];

  public:
    Registry00f516f0 *registry; /* +0x1e0: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x1e8: the object whose slot 5 made it (FUN_010fe710) */
    /* +0x1f0: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_010fe710); not traced */
    void FUN_010f45a0(Context016b4560 *context); /* derived name */

    /* derived names: FUN_010ff2a0 (func_010fee00.cpp; five calls from
     * FUN_010f45a0): the fourth frame of a set taken from joint `index` of
     * the owner's sixth pose, the rotation held where w is not below the
     * unit's VECTOR_ZERO and made unit length (VECTOR_W when shorter than
     * VECTOR_EPSILON) */
    void takeJoint(FrameSet010fee00 *set, int index); /* derived name */

  private:
    void *unknown1f8; /* +0x1f8: null from the constructor */
    void *unknown200; /* +0x200: null from the constructor */
    u8 unknown208[0x18];
    Object016d5b60 part220;     /* +0x220 */
    Track016d5b90 track2a0;     /* +0x2a0 */
    Track016d5bc8 track3e0;     /* +0x3e0 */
    Track016d5bf0 track5d0;     /* +0x5d0: destroyed by FUN_01416600 */
    Track016d5bf0 track710;     /* +0x710: destroyed by FUN_01416600 */
    Track016d5c40 track850;     /* +0x850: destroyed by FUN_014163d0 */
    Track016d5c40 track990;     /* +0x990: destroyed by FUN_014163d0 */
    Array01343a80<u8> arrayad0; /* +0xad0: the elements not traced */
    Rig010f2e40 rigaf0;         /* +0xaf0 */
};

#endif
