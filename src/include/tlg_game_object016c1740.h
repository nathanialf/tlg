/* src/include/tlg_game_object016c1740.h: the class whose vtable is at
 * 0x016c1740 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1740_H
#define TLG_GAME_OBJECT016C1740_H

#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_vector.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object0143e060.h"

/* derived name: func_01165170.cpp's frame set (tlg_game_frames013fb310.h),
 * made four frames long by its constructor FUN_0143df80 (defined there) */
struct FrameSet01165170 : FrameSet013fa8d0 { /* derived name */
    FrameSet01165170();
};

/* derived names: the 0x60-byte pairs at +0x1030 and +0x1090 of
 * Object016c1740: a frame set of four (FUN_0143df80) and two frames */
struct Rig01165170 {         /* derived name */
    FrameSet01165170 set;    /* +0x0 */
    Frame016c1128 frames[2]; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16d5f38 (four slots; stored
 * only by FUN_0114db30, at +0x240 of Object016c1740, before the vtable of
 * Object016d5f68 over it): Object016d6548's fields and constructor
 * (tlg_game_object016c1a48.h). The slots and fields are not traced. */
class Object016d5f38 /* derived name */
{
  public:
    Object016d5f38()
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

/* derived names: the class whose vtable is at 0x16d5f68 (four slots), over
 * Object016d5f38: the member at +0x240 of Object016c1740 (0x2e0 bytes):
 * pointers and ints cleared, frames and zero vectors, eight tuning values
 * (75, 80, 60, 60, 5.45, 4, 5.2, 3.4), three Object016d5f98 (2.0, 1 and the
 * rate 0.4 each), then four pointers, an int and 2.0 (FUN_0114db30 from
 * 0x114dd51). The slots and fields are not traced. */
class Object016d5f68 : public Object016d5f38 /* derived name */
{
  public:
    Object016d5f68()
        : unknown78(), unknown88(0), unknown90(), unknowna0(0), unknownb0(), unknown120(),
          unknown140(), unknown170(), unknown180(0), unknown1c0(), unknown200(0), unknown2b0(),
          unknown2d0(0), unknown2d4(2.0f)
    {
        tuning1d8[0] = 75.0f;
        tuning1d8[1] = 80.0f;
        tuning1d8[2] = 60.0f;
        tuning1d8[3] = 60.0f;
        tuning1d8[4] = 5.45f;
        tuning1d8[5] = 4.0f;
        tuning1d8[6] = 5.2f;
        tuning1d8[7] = 3.4f;
        for (int i = 0; i < 3; ++i) {
            rates[i].unknown28 = 1;
            rates[i].unknown24 = 2.0f;
        }
        unknown70 = 0;
        for (int i = 0; i < 3; ++i)
            rates[i].setRate(0.4f);
    }

    virtual void slot0(); /* derived name; not traced */

  private:
    int unknown70;      /* +0x70 */
    int unknown74;      /* +0x74 */
    void *unknown78[2]; /* +0x78 */
    int unknown88;      /* +0x88 */
    void *unknown90[2]; /* +0x90 */
    int unknowna0;      /* +0xa0 */
    u8 unknowna4[0xc];
    void *unknownb0[2];            /* +0xb0 */
    Frame016c1128 framesc0[3];     /* +0xc0 */
    ZeroVector013ef6b0 unknown120; /* +0x120 */
    Vec4 unknown130;               /* +0x130: not set by the constructor */
    ZeroVector013ef6b0 unknown140; /* +0x140 */
    Frame016c1128 frame150;        /* +0x150 */
    ZeroVector013ef6b0 unknown170; /* +0x170 */
    int unknown180;                /* +0x180 */
    Frame016c1128 frame190;        /* +0x190 */
    Vec4 unknown1b0;               /* +0x1b0: not set by the constructor */
    ZeroVector013ef6b0 unknown1c0; /* +0x1c0 */
    u8 unknown1d0[0x8];
    float tuning1d8[8]; /* +0x1d8 */
    u8 unknown1f8[0x8];
    int unknown200;          /* +0x200 */
    Object016d5f98 rates[3]; /* +0x208 */
    void *unknown2b0[4];     /* +0x2b0 */
    int unknown2d0;          /* +0x2d0 */
    float unknown2d4;        /* +0x2d4: 2.0 */
};

/* derived names: the member at +0x520 of Object016c1740: a class over
 * Object016d5fd8 that adds no slot, its vtable the same constant, merged by
 * the link stage (FUN_0114db30 stores 0x16d5fe8 twice, 0x114df98 and
 * 0x114e286): two pointers, a frame and three ints cleared, then the two
 * ints made 0 and 2 (one 64-bit store; Track016d56b0's form,
 * tlg_game_object016c1280.h) */
class Track016d5fd8 : public Object016d5fd8 /* derived name */
{
  public:
    Track016d5fd8() : unknown128(), unknown160(0), unknown164(0), unknown168(0)
    {
        unknown9c = 0;
        unknowna0 = 2;
    }

  private:
    void *unknown128[2];    /* +0x128: null from the constructor */
    Frame016c1128 frame140; /* +0x140 */
    int unknown160;         /* +0x160 */
    int unknown164;         /* +0x164 */
    int unknown168;         /* +0x168 */
};

/* derived names: the members at +0xb70 and +0xca0 of Object016c1740: a
 * class over Object016d6010 that adds no slot (its vtable 0x16d6010's
 * constant, merged): every frame set three frames long (FUN_0143d9c0), three
 * records, a pointer cleared (Track016d6618's form,
 * tlg_game_object016c1a48.h) */
class Track016d6010 : public Object016d6010 /* derived name */
{
  public:
    Track016d6010() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_0143d9c0(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        recordsc8.resize(3);
    }

  private:
    u8 unknown120[0x8];
    void *unknown128; /* +0x128 */
};

/* derived names: the members at +0xdd0 and +0xf00 of Object016c1740: the
 * same over Object016d6060 (its vtable 0x16d6060's constant, merged), three
 * frame entries */
class Track016d6060 : public Object016d6060 /* derived name */
{
  public:
    Track016d6060() : unknown128(0)
    {
        unknownc0 = 0;
        unknownc4 = 2;
        FUN_0143d9c0(reinterpret_cast<FramePoser013fccf0 *>(this), 3);
        unknowne8 = 2;
        unknowne0 = 3;
        entries.resize(3);
    }

  private:
    u8 unknown11c[0xc];
    void *unknown128; /* +0x128 */
};

/* derived names: the class whose vtable is at 0x016c1740
 * (config/vtables.derived.base.txt, stored by FUN_0114db30), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0114f080 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0114d9d0 takes the
 * first type of the pair at 0x5ad40d8. The fields are traced where
 * FUN_01161b90 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, and six
 * track members from +0x520 (tlg_game_object0143e060.h). */
class Object016c1740 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    virtual ~Object016c1740();

    /* FUN_0114db30 (func_01165170.cpp): the two bases, the tuning values,
     * every member built in order, then the flags, the Name from a string
     * and the pointers after it (Object016c1a48's constructor's form) */
    Object016c1740(const Name &name);

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; zero */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0[5];   /* +0x1c0: zero from the constructor */
    float unknown1d4[4]; /* +0x1d4: 5.45, 4, 5.2, 3.4 */
    Name name1e4;        /* +0x1e4: set by the constructor, released by the destructor */
    bool unknown1e8;     /* +0x1e8: false from the constructor */
    int unknown1ec;      /* +0x1ec: -1 from the constructor */
    int unknown1f0;      /* +0x1f0: -1 from the constructor */
    int active1f4;       /* +0x1f4: cleared by the destructor where it is set */
    int unknown1f8;      /* +0x1f8: zero from the constructor */

  public:
    Registry00f516f0 *registry; /* +0x200: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x208: the object whose slot 5 made it (FUN_011617f0) */
    /* +0x210: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_011617f0); not traced */
    void FUN_0114f910(Context016b4560 *context); /* derived name */

  private:
    void *unknown218; /* +0x218: null from the constructor */
    void *unknown220; /* +0x220: null from the constructor */
    u8 unknown228[0x18];
    Object016d5f68 part240;  /* +0x240 */
    Track016d5fd8 track520;  /* +0x520 */
    Whole016d5fb0 track690;  /* +0x690 */
    Track016d6010 trackb70;  /* +0xb70: destroyed by FUN_0143e290 */
    Track016d6010 trackca0;  /* +0xca0: destroyed by FUN_0143e290 */
    Track016d6060 trackdd0;  /* +0xdd0: destroyed by FUN_0143e060 */
    Track016d6060 trackf00;  /* +0xf00: destroyed by FUN_0143e060 */
    Rig01165170 rigs1030[2]; /* +0x1030 */
};

#endif
