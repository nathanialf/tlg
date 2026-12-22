/* src/include/tlg_game_object016c3600.h: the class whose vtable is at
 * 0x016c3600 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3600_H
#define TLG_GAME_OBJECT016C3600_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_collection012ec7e0.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d7eb0.h"

/* derived names: the parts at +0x220 and +0x390 of the class below:
 * Object016d7e68 and an int. The constructor stores the vtable at 0x16d7e78
 * again after Object016d7e68's (0x12ec33a): this class adds no function, so
 * the link keeps one table for the two. */
class Object016c3600Part : public Object016d7e68 /* derived name */
{
  public:
    Object016c3600Part() : unknown160(0) {}

  private:
    int unknown160; /* +0x160: zero from the constructor; not traced */
};

/* derived names: an element of the array at +0x520 of the class below */
struct JointPair016c3600 { /* derived name */
    int unknown0;
    int joint; /* +0x4: a joint's index (0x12ed987) */
};

/* derived names: an element of the array at +0x13c0 of the class below, 0x50
 * bytes (0x12f06a4) */
struct Point016c3600 { /* derived name */
    Vec4 unknown0;     /* +0x0: the joint's position (0x12f068e) */
    Vec4 unknown10;    /* +0x10: the same (0x12f0680) */
    Vec4 unknown20;    /* +0x20: cleared (0x12f069f) */
    u8 unknown30[0x20];
};

/* derived names: the class whose vtable is at 0x016c3600
 * (config/vtables.derived.base.txt, stored by FUN_012ec160 FUN_012ec7e0),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_012ec7e0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_012ec000 takes the
 * first type of the pair at 0x5ada3e8. Its fields are traced where its
 * constructor FUN_012ec160, its destructor, its step FUN_012ed260 and
 * FUN_012f4a30 use them. */
class Object016c3600 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_012ec160 (func_012f51e0.cpp, the unit whose VECTOR_W it reads) */
    Object016c3600(const Name &name);
    virtual ~Object016c3600();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    Name name1c0;               /* +0x1c0: set by the constructor, released by the destructor */
    bool unknown1c4;            /* +0x1c4: false from the constructor; not traced */
    int unknown1c8;             /* +0x1c8: -1 from the constructor; not traced */
    int unknown1cc;             /* +0x1cc: -1 from the constructor; not traced */
    int active1d0;              /* +0x1d0: cleared by the destructor where it is set */
    int unknown1d4;             /* +0x1d4: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x1d8: the array this object is entered in, or null */
    void *unknown1e0;           /* +0x1e0: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x1e8: a counted reference */
    void *unknown1f0;                       /* +0x1f0: null from the constructor; not traced */
    void *unknown1f8;                       /* +0x1f8: null from the constructor; not traced */
    u8 unknown200[0x20];
    Object016c3600Part part220;                 /* +0x220 */
    Object016c3600Part part390;                 /* +0x390 */
    Frame016c1128 frame500;                     /* +0x500 */
    Array01343a80<JointPair016c3600> joints520; /* +0x520 */
    u8 unknown538[0xa8];
    /* +0x5e0 to +0x129f: four collections, each emptied by its destructor */
    Collection012ec7e0 collection5e0;
    Collection012ec7e0 collection910;
    Collection012ec7e0 collectionc40;
    Collection012ec7e0 collectionf70;
    Array01343a80<int> joints12a0; /* +0x12a0: joints' indices (0x12eec79) */
    Vec4 unknown12c0;              /* +0x12c0: zero from the constructor; not traced */
    Vec4 unknown12d0;              /* +0x12d0: zero from the constructor (0x12ef54f sets it) */
    Array01343a80<Frame016c1128> frames12e0; /* +0x12e0: the joints' frames (0x12efaa3) */
    Array01343a80<Frame016c1128> frames12f8; /* +0x12f8 */
    Array01343a80<Frame016c1128> frames1310; /* +0x1310 */
    float unknown1328;                       /* +0x1328: not set by the constructor */
    Name name132c;                           /* +0x132c: released by the destructor */
    u8 unknown1330[0x78];
    Array01343a80<int> joints13a8;           /* +0x13a8: joints' indices (0x12f0648) */
    Array01343a80<Point016c3600> points13c0; /* +0x13c0: one for each of joints13a8 */
    float unknown13d8;                       /* +0x13d8: not set by the constructor */
    float unknown13dc;                       /* +0x13dc: the same */
    float unknown13e0;                       /* +0x13e0: the same */
};

static_assert(sizeof(Object016c3600) == 0x13f0, "Object016c3600: the registered 0x13f0 bytes");

#endif
