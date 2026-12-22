/* src/include/tlg_game_object016c0ce0.h: the class whose vtable is at
 * 0x016c0ce0 (game region; docs/TARGETS.md), registered as
 * "boyA_procPose_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C0CE0_H
#define TLG_GAME_OBJECT016C0CE0_H

#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object013cf780.h"
#include "tlg_game_object016d7a28.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the fading track whose vtable is at 0x16d5258
 * (config/vtables.derived.base.txt), below the track of the class below:
 * Object016d74b8's fields and constructor (tlg_game_object016c2520.h) */
class Object016d5258 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d5258()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade (leaf_013effa0.cpp) */
    virtual void FUN_013effa0();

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

/* derived names: the member FUN_01016390 builds at +0x230: a class over
 * Object016d5258 that adds no slot (its vtable 0x16d5258's constant, merged,
 * stored again after the part's fields, 0x101660a) and two ints, both read
 * from the owner's +0x19c at each step (0x101890c) */
class Track016d5258 : public Object016d5258 /* derived name */
{
  public:
    Track016d5258() : unknown70(-1), unknown74(-1) {}

    int unknown70; /* +0x70: -1 from the constructor */
    int unknown74; /* +0x74: -1 from the constructor */
};

/* derived names: the list FUN_013cf780 builds with its own two records at
 * +0x30 (Object013e8670's form, tlg_game_object0140ccc0.h, with two for
 * four): its constructor and its destructor are in line in FUN_01016390 and
 * FUN_01016ab0 */
class List016c0ce0 : public Object013cf780 /* derived name */
{
  public:
    List016c0ce0()
    {
        count = 2;
        capacity = 2;
        items = &member30;
        unknown10 = -1;
        unknown14 = -1;
        unknown20 = 0;
    }

  private:
    Member013455b0 member30; /* +0x30 */
    Member013455b0 membere0; /* +0xe0 */
};

/* derived name: the frame record of func_0101dcc0.cpp
 * (tlg_game_frames013fb310.h), its frames made with that file's VECTOR_W by
 * its constructor FUN_013ef6b0 */
struct FrameRecord0101dcc0 : FrameRecord013ef6b0 { /* derived name */
    FrameRecord0101dcc0();
};

/* derived names: the class whose vtable is at 0x016c0ce0
 * (config/vtables.derived.base.txt, stored by FUN_01016390), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01016ab0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01016230 takes the
 * first type of the pair at 0x5acfb28 (0x8a0 bytes). Its fields are traced
 * where its constructor, its destructor, FUN_01017500 and FUN_0101b4f0 use
 * them. */
class Object016c0ce0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01016390 (func_0101dcc0.cpp, the unit whose VECTOR_W it reads) */
    Object016c0ce0(const Name &name);
    virtual ~Object016c0ce0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int DebugDisp;                     /* +0x1c0 */
    float _raycast_upper_offset;       /* +0x1c4 */
    float _raycast_lower_offset;       /* +0x1c8 */
    float _leg_stance_offset;          /* +0x1cc */
    float _xz_velocity_clamp_min;      /* +0x1d0 */
    float _xz_velocity_clamp_max;      /* +0x1d4 */
    float _foot_height_diff_clamp_min; /* +0x1d8 */
    float _foot_height_diff_clamp_max; /* +0x1dc */
    Name name1e0;    /* +0x1e0: set by the constructor, released by the destructor */
    bool unknown1e4; /* +0x1e4: false from the constructor; not traced */
    int unknown1e8;  /* +0x1e8: -1 from the constructor; not traced */
    int unknown1ec;  /* +0x1ec: -1 from the constructor; not traced */
    int active1f0;   /* +0x1f0: cleared by the destructor where it is set */
    int unknown1f4;  /* +0x1f4: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x1f8: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x200: the object whose slot 5 made it (FUN_0101b150) */
    /* +0x208: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

  private:
    void *unknown210; /* +0x210: null from the constructor; not traced */
    void *unknown218; /* +0x218: null from the constructor; not traced */
    /* +0x220, +0x228: the owner's pointer, both set by FUN_01017500
     * (0x10177d9, 0x10177e0) */
    Object016b9108 *unknown220;
    Object016b9108 *unknown228;
    Track016d5258 track230;        /* +0x230 */
    Track016d52f0 track2b0;        /* +0x2b0 */
    Track016d5288 track380;        /* +0x380 */
    Track016d5288 track4c0;        /* +0x4c0 */
    Float4A unknown600;            /* +0x600: zero from the constructor */
    Float4A unknown610;            /* +0x610: zero from the constructor */
    List016c0ce0 list620;          /* +0x620 */
    FrameRecord0101dcc0 record7b0; /* +0x7b0 */
    FrameRecord0101dcc0 record820; /* +0x820 */
    u8 unknown890[0x10];

  public:
    /* called by its maker's slot 5 with the context (FUN_0101b150); not traced */
    void FUN_01017500(Context016b4560 *context); /* derived name */
};

static_assert(sizeof(Object016c0ce0) == 0x8a0, "Object016c0ce0: the registered 0x8a0 bytes");

#endif
