/* src/include/tlg_game_object016c2520.h: the class whose vtable is at
 * 0x016c2520 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C2520_H
#define TLG_GAME_OBJECT016C2520_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the track at +0x220 of the class below, its vtable at
 * 0x16d74b8 (config/vtables.derived.base.txt; slots FUN_013e8390,
 * FUN_013e84b0, FUN_001af750, FUN_0147f480): it adds slot 3, the sine fade's
 * step, its key function (leaf_0147f480.cpp emits the vtable) */
class Object016d74b8 : public FadeTrack013e8390 /* derived name */
{
  public:
    /* the owner and the control null, a vector cleared and one set to
     * VECTOR_W, the value and the time zero, the length 0.75 and the
     * restart flag clear (tlg_game_fade013e7030.h reads the same fields
     * through Object013e7030) */
    Object016d74b8()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    virtual void FUN_0147f480(); /* slot 3 */

  private:
    Owner013fca70 *owner;         /* +0x8: null from the constructor */
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int unknown18;                /* +0x18: zero from the constructor */
    Vec4 unknown20;               /* +0x20: zero from the constructor */
    Vec4 unknown30;               /* +0x30: VECTOR_W from the constructor */
    u8 unknown40[0x20];           /* +0x40: zero from the constructor */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 from the constructor */
    int restarted;                /* +0x6c */
};

/* derived names: two records at +0x290 and +0x2c0 of the class below, 0x30
 * bytes: a pointer null, a byte 0xff and an int -1, a Name released by the
 * destructor and a vector, all from the constructor; not traced */
struct Slot016c2520 { /* derived name */

    Slot016c2520() : unknown0(0), unknown8(0xff), unknownc(-1), unknown20(_mm_setzero_ps()) {}

    void *unknown0; /* +0x0 */
    u8 unknown8;    /* +0x8 */
    int unknownc;   /* +0xc */
    Name name;      /* +0x10 */
    Vec4 unknown20; /* +0x20 */
};

/* derived names: two groups at +0x2f0 and +0x370 of the class below, 0x80
 * bytes: three ints zero and one -1, three pointers null, three vectors (the
 * w axis, zero, the w axis) and three pointers null, all from the
 * constructor; not traced */
struct Group016c2520 { /* derived name */

    Group016c2520()
        : unknown8(0), unknownc(0), unknown10(0), unknown14(-1), unknown18(0), unknown20(0),
          unknown28(0), unknown30(VECTOR_W.v), unknown40(_mm_setzero_ps()), unknown50(VECTOR_W.v),
          unknown60(0), unknown68(0), unknown70(0)
    {
    }

    u8 unknown0[0x8];
    int unknown8;    /* +0x8 */
    int unknownc;    /* +0xc */
    int unknown10;   /* +0x10 */
    int unknown14;   /* +0x14 */
    void *unknown18; /* +0x18 */
    void *unknown20; /* +0x20 */
    void *unknown28; /* +0x28 */
    Vec4 unknown30;  /* +0x30 */
    Vec4 unknown40;  /* +0x40 */
    Vec4 unknown50;  /* +0x50 */
    void *unknown60; /* +0x60 */
    void *unknown68; /* +0x68 */
    void *unknown70; /* +0x70 */
    u8 unknown78[0x8];
};

/* derived names: the class whose vtable is at 0x016c2520
 * (config/vtables.derived.base.txt, stored by FUN_0124bff0 FUN_0124c400),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_0124c400 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0124be90 takes the
 * first type of the pair at 0x5ad7af0. Its fields are traced where its
 * constructor FUN_0124bff0, its destructor and FUN_0124e170 use them: the
 * shape of FUN_00f1a950 (leaf_00f1a950.cpp) with the members at this class's
 * offsets; the Names of the two records go first of the members. */
class Object016c2520 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_0124bff0 (func_0124e4c0.cpp, the unit whose VECTOR_W it reads) */
    Object016c2520(const Name &name);

    virtual ~Object016c2520();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int unknown1c0;             /* +0x1c0: 1 from the constructor; not traced */
    Name name1c4;               /* +0x1c4: set by the constructor, released by the destructor */
    bool unknown1c8;            /* +0x1c8: false from the constructor; not traced */
    int unknown1cc;             /* +0x1cc: -1 from the constructor; not traced */
    int unknown1d0;             /* +0x1d0: -1 from the constructor; not traced */
    int active1d4;              /* +0x1d4: cleared by the destructor where it is set */
    int unknown1d8;             /* +0x1d8: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x1e0: the array this object is entered in, or null */
    void *unknown1e8;           /* +0x1e8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x1f0: a counted reference */
    void *unknown1f8;                       /* +0x1f8: null from the constructor; not traced */
    void *unknown200;                       /* +0x200: null from the constructor; not traced */
    u8 unknown208[0x18];
    Object016d74b8 track220; /* +0x220 */
    Slot016c2520 slot290;    /* +0x290 */
    Slot016c2520 slot2c0;    /* +0x2c0 */
    Group016c2520 group2f0;  /* +0x2f0 */
    Group016c2520 group370;  /* +0x370 */
};

#endif
