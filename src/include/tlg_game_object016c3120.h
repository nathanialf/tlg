/* src/include/tlg_game_object016c3120.h: the class whose vtable is at
 * 0x016c3120 (game region; docs/TARGETS.md), registered as
 * "condorATail_tailControl_Instance". The names of its registered fields are
 * the registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C3120_H
#define TLG_GAME_OBJECT016C3120_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_object016d6730.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the fading track whose vtable is at 0x16d7b50
 * (config/vtables.derived.base.txt; slots FUN_013e8390, FUN_013e84b0,
 * FUN_001af750, FUN_0148a6d0): Object016d7a88's fields and constructor
 * (tlg_game_object016d7a28.h) */
class Object016d7b50 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d7b50()
        : owner(0), control(0), joint(0), position(_mm_setzero_ps()), rotation(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade (leaf_0148a6d0.cpp) */
    virtual void FUN_0148a6d0();

  protected:
    Owner013fca70 *owner;         /* +0x8: null from the constructor */
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int joint;          /* +0x18: "jt_RotAxis"'s index, set by slot 0 (leaf_0148a5e0.cpp) */
    Vec4 position;      /* +0x20: zero from the constructor */
    Vec4 rotation;      /* +0x30: VECTOR_W from the constructor */
    u8 unknown40[0x20]; /* +0x40: zero from the constructor */
    float value;        /* +0x60 */
    float time;         /* +0x64 */
    float duration;     /* +0x68: 0.75 from the constructor */
    int restarted;      /* +0x6c */
};

/* derived names: the member FUN_0129ea30 builds at +0x220: the class over
 * Object016d7b50 whose vtable is at 0x16d7b80, with a slot 0 of its own */
class Object016d7b80 : public Object016d7b50 /* derived name */
{
  public:
    Object016d7b80()
        : unknown70(0.0f, 0.0f, 0.0f, 0.0f), unknown80(0.0f, 0.0f, 0.0f, 0.0f),
          unknown90(0.0f, 0.0f, 0.0f, 0.0f), unknowna0(0)
    {
    }

    virtual void FUN_013e8390(); /* slot 0, FUN_0148a5e0 here (leaf_0148a5e0.cpp) */

  private:
    Float4A unknown70; /* +0x70: the three vectors zero from the constructor */
    Float4A unknown80; /* +0x80 */
    Float4A unknown90; /* +0x90 */
    int unknowna0;     /* +0xa0: zero from the constructor, 0 or 1 (0x12a18a0) */
};

static_assert(sizeof(Object016d7b80) == 0xb0, "Object016d7b80: 0xb0 bytes");

/* derived names: the class whose vtable is at 0x016c3120
 * (config/vtables.derived.base.txt, stored by FUN_0129ea30), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_0129f5b0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_0129e8d0 takes the
 * first type of the pair at 0x5ad88a8. Its fields are traced where its
 * constructor, its destructor, FUN_0129faf0 and FUN_012a4ea0 use them. */
class Object016c3120 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_0129ea30 (func_012a73d0.cpp, the unit whose VECTOR_W it reads) */
    Object016c3120(const Name &name);
    virtual ~Object016c3120();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int Disp2D;                     /* +0x1c0 */
    int Disp3D;                     /* +0x1c4 */
    int DispPose;                   /* +0x1c8 */
    float _pulse_sight_chase_level; /* +0x1cc */
    Name name1d0;                   /* +0x1d0: set by the constructor, released by the destructor */
    bool unknown1d4;                /* +0x1d4: false from the constructor; not traced */
    int unknown1d8;                 /* +0x1d8: -1 from the constructor; not traced */
    int unknown1dc;                 /* +0x1dc: -1 from the constructor; not traced */
    int active1e0;                  /* +0x1e0: cleared by the destructor where it is set */
    int unknown1e4;                 /* +0x1e4: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x1e8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x1f0: the object whose slot 5 made it (FUN_012a4b00) */
    /* +0x1f8: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

  private:
    void *unknown200;        /* +0x200: null from the constructor, set by FUN_0129faf0 */
    void *unknown208;        /* +0x208: null from the constructor, set by FUN_0129faf0 */
    void *unknown210;        /* +0x210: not set by the constructor; both set by FUN_0129faf0 */
    void *unknown218;        /* +0x218 */
    Object016d7b80 track220; /* +0x220 */
    Member0129f5b0 part2d0;  /* +0x2d0: a member whose destructor is inlined */

  public:
    /* called by its maker's slot 5 with the context (FUN_012a4b00); not traced */
    void FUN_0129faf0(Context016b4560 *context); /* derived name */
};

static_assert(sizeof(Object016c3120) == 0x6c0, "Object016c3120: the registered 0x6c0 bytes");

#endif
